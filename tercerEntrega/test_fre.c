#include "prototipos.h"
#include <assert.h>

/* Prueba de FRE (sin curses): liberacion atomica y desbloqueo de procesos. */

Registros *reg = NULL;
int Q = 4;
int recursos[NUM_RECURSOS];

static void crearPrueba(const char *nombre, const char *contenido)
{
    FILE *f = fopen(nombre, "w");
    assert(f != NULL);
    fputs(contenido, f);
    fclose(f);
}

/* Ejecuta una instruccion como lo hace main.c: ejecutar y avanzar IR. */
static int paso(PCB *p)
{
    int res = ejecutarPrograma(p);
    if (res == BIEN && p->estado != BLOQUEADO && p->IR) { p->IR = p->IR->sig; }
    return res;
}

static void verRecursos(int a, int b, int c)
{
    assert(recursos[0] == a && recursos[1] == b && recursos[2] == c);
}

int main(void)
{
    reg = crearRegistro();
    recursosIniciar();
    Cola *nuevos = crearCola(), *listos = crearCola();
    Cola *bloqueados = crearCola(), *terminados = crearCola();

    crearPrueba("t_fre1.asm", "MAX 5,5,5\nGET 3,2,1\nFRE 1,1,1\nFRE 1,0,9\nFRE 3,0,0\nEND\n");
    crearPrueba("t_fre2.asm", "MAX 2,0,0\nGET 2,0,0\nEND\n");
    crearPrueba("t_fre3.asm", "MAX 1,1,1\nFRE 1,x,1\n");

    /* --- Prueba 1: FRE valido, atomicidad y error general --- */
    assert(cargarArchivo("t_fre1.asm", nuevos, terminados) == BIEN);
    PCB *p = extraer(nuevos);
    assert(paso(p) == BIEN);                    /* MAX */
    assert(paso(p) == BIEN);                    /* GET 3,2,1 */
    verRecursos(5, 6, 7);
    assert(p->usado[0] == 3 && p->usado[1] == 2 && p->usado[2] == 1);

    assert(paso(p) == BIEN);                    /* FRE 1,1,1 */
    verRecursos(6, 7, 8);
    assert(p->usado[0] == 2 && p->usado[1] == 1 && p->usado[2] == 0);

    puts("Prueba 1 correcta");

    /* Reinicio limpio para la parte atomica */
    liberarPCB(p);
    recursosIniciar();

    crearPrueba("t_fre4.asm", "MAX 5,5,5\nGET 3,2,1\nFRE 1,0,9\nFRE 4,0,0\nFRE 3,2,1\nEND\n");
    assert(cargarArchivo("t_fre4.asm", nuevos, terminados) == BIEN);
    p = extraer(nuevos);
    paso(p); paso(p);                           /* MAX, GET 3,2,1 */
    verRecursos(5, 6, 7);

    assert(paso(p) == FRE_INVALIDO);            /* FRE 1,0,9 */
    verRecursos(5, 6, 7);                       /* atomico: nada cambio */
    assert(p->usado[0] == 3 && p->usado[1] == 2 && p->usado[2] == 1);
    p->IR = p->IR->sig;

    assert(paso(p) == FRE_INVALIDO);            /* FRE 4,0,0 con usado 3 */
    verRecursos(5, 6, 7);
    assert(p->usado[0] == 3);
    p->IR = p->IR->sig;

    assert(paso(p) == BIEN);                    /* FRE 3,2,1: libera todo */
    verRecursos(8, 8, 8);
    assert(p->usado[0] == 0 && p->usado[1] == 0 && p->usado[2] == 0);
    liberarPCB(p);
    puts("Prueba 2 (atomicidad y error general) correcta");

    /* --- Prueba 3: FRE despierta a un proceso bloqueado --- */
    recursosIniciar();
    crearPrueba("t_fre5.asm", "MAX 8,8,8\nGET 8,8,8\nFRE 2,0,0\nEND\n");
    assert(cargarArchivo("t_fre5.asm", nuevos, terminados) == BIEN);
    assert(cargarArchivo("t_fre2.asm", nuevos, terminados) == BIEN);
    largoPlazo(nuevos, listos);
    assert(listos->tamanio == 2);

    PCB *p1 = extraer(listos), *p2 = extraer(listos);
    paso(p1); paso(p1);                         /* MAX, GET 8,8,8 */
    verRecursos(0, 0, 0);

    paso(p2);                                   /* MAX */
    assert(paso(p2) == BIEN);                   /* GET 2,0,0: no alcanza */
    assert(p2->estado == BLOQUEADO);
    encolar(bloqueados, p2);

    revisarBloqueados(bloqueados, listos);      /* aun no hay recursos */
    assert(bloqueados->tamanio == 1 && colaVacia(listos));

    assert(paso(p1) == BIEN);          
    verRecursos(2, 0, 0);
    revisarBloqueados(bloqueados, listos);  
    assert(colaVacia(bloqueados));
    assert(listos->frente == p2);
    assert(p2->usado[0] == 2);
    verRecursos(0, 0, 0);
    puts("Prueba 3 (FRE desbloquea) correcta");

    assert(cargarArchivo("t_fre3.asm", nuevos, terminados) == BIEN);
    PCB *p3 = extraer(nuevos);
    paso(p3);
    assert(paso(p3) != BIEN);                 
    verRecursos(0, 0, 0);
    liberarPCB(p3);
    puts("Prueba 4 (FRE invalido) correcta");

    liberarPCB(p1);
    liberarCola(nuevos); liberarCola(listos);
    liberarCola(bloqueados); liberarCola(terminados);
    free(reg);
    remove("t_fre1.asm"); remove("t_fre2.asm"); remove("t_fre3.asm");
    remove("t_fre4.asm"); remove("t_fre5.asm");
    puts("test_fre: OK");
    return 0;
}