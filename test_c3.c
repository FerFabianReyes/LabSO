#include "prototipos.h"
#include <assert.h>
#include <stdio.h>

Registros *reg = NULL;
int recursos[NUM_RECURSOS];

/* La prueba usa un GET simulado con los valores indicados en el PCB. */
int extraerNumeros(Renglon *ren, int out[NUM_RECURSOS])
{
    (void)ren;
    out[0] = 1;
    out[1] = 1;
    out[2] = 1;
    return BIEN;
}

void liberarPCB(PCB *p)
{
    if (!p) return;
    if (p->programa) {
        Renglon *r = p->programa->inicio;
        while (r) {
            Renglon *sig = r->sig;
            free(r->texto);
            free(r);
            r = sig;
        }
        free(p->programa);
    }
    free(p->nombre);
    free(p->registro);
    free(p);
}

static PCB *crearProceso(int conIR)
{
    PCB *p = calloc(1, sizeof(*p));
    assert(p);
    p->registro = calloc(1, sizeof(*p->registro));
    p->programa = calloc(1, sizeof(*p->programa));
    p->nombre = strdup("prueba.asm");
    assert(p->registro && p->programa && p->nombre);
    p->estado = BLOQUEADO;
    if (conIR) {
        p->IR = calloc(1, sizeof(*p->IR));
        assert(p->IR);
        p->IR->texto = strdup("GET 1,1,1");
        assert(p->IR->texto);
        p->programa->inicio = p->programa->final = p->IR;
        p->programa->tamanio = 1;
    }
    return p;
}

int main(void)
{
    recursosIniciar();
    Cola *nuevos = crearCola();
    Cola *bloqueados = crearCola();
    Cola *listos = crearCola();
    assert(nuevos && bloqueados && listos);

    /* Un GET que es el ultimo renglon se desbloquea con IR == NULL. */
    PCB *ultimoGET = crearProceso(1);
    recursos[0] = recursos[1] = recursos[2] = 0;
    encolar(bloqueados, ultimoGET);
    recursos[0] = recursos[1] = recursos[2] = 1;
    revisarBloqueados(bloqueados, listos);
    assert(colaVacia(bloqueados));
    assert(listos->frente == ultimoGET);
    assert(ultimoGET->IR == NULL);

    /* El cierre debe liberar también procesos que sigan en Nuevos y Bloqueados. */
    encolar(nuevos, crearProceso(0));
    encolar(bloqueados, crearProceso(1));
    liberarCola(nuevos);
    liberarCola(bloqueados);
    liberarCola(listos);

    puts("test_c3: IR nulo y cierre de Nuevos/Bloqueados OK");
    return 0;
}
