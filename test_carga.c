#include "prototipos.h"
#include <assert.h>
#include <stdio.h>

Registros *reg = NULL;
int recursos[NUM_RECURSOS] = {LIMITE_RECURSOS, LIMITE_RECURSOS, LIMITE_RECURSOS};

static void crearPrueba(const char *nombre, const char *contenido)
{
    FILE *f = fopen(nombre, "w");
    assert(f != NULL);
    fputs(contenido, f);
    fclose(f);
}

int main(void)
{
    Cola nuevos = {0}, terminados = {0};
    crearPrueba("test_carga_valido.asm", "MAX 1,2,3\nMOV AX,5\nEND\n");
    crearPrueba("test_carga_sin_max.asm", "MOV AX,5\nEND\n");
    crearPrueba("test_carga_max9.asm", "MAX 9,1,1\nMOV AX,5\nEND\n");

    assert(cargarArchivo("test_carga_valido.asm", &nuevos, &terminados) == BIEN);
    assert(nuevos.tamanio == 1 && terminados.tamanio == 0);
    PCB *valido = nuevos.frente;
    assert(valido->estado == NUEVO);
    assert(valido->max[0] == 1 && valido->max[1] == 2 && valido->max[2] == 3);
    assert(valido->IR && strcmp(valido->IR->primerToken->textoToken, "MAX") == 0);

    assert(cargarArchivo("test_carga_sin_max.asm", &nuevos, &terminados) == FALTA_MAX);
    assert(terminados.tamanio == 1);
    assert(terminados.frente->estado == TERMINADO);
    assert(terminados.frente->estatusFinal == FALTA_MAX);

    assert(cargarArchivo("test_carga_max9.asm", &nuevos, &terminados) == MAX_EXCEDE_LIMITE);
    assert(terminados.tamanio == 2);
    assert(terminados.final->estado == TERMINADO);
    assert(terminados.final->estatusFinal == MAX_EXCEDE_LIMITE);

    while (nuevos.frente) liberarPCB(extraer(&nuevos));
    while (terminados.frente) liberarPCB(extraer(&terminados));
    remove("test_carga_valido.asm");
    remove("test_carga_sin_max.asm");
    remove("test_carga_max9.asm");
    puts("test_carga: OK");
    return 0;
}
