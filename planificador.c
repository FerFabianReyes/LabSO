#include "prototipos.h"

/* Revisa los MAX de Nuevos y admite los procesos cuyo requerimiento cabe. */
void largoPlazo(Cola *nuevos, Cola *listos)
{
    if (!nuevos || !listos) return;

    PCB *p = nuevos->frente;
    PCB *anterior = NULL;
    while (p)
    {
        PCB *siguiente = p->siguiente;
        int pedido[NUM_RECURSOS] = {0, 0, 0};
        int tieneMAX = (p->IR && p->IR->primerToken &&
                       !strcmp(p->IR->primerToken->textoToken, "MAX"));
        int admite = 0;

        if (tieneMAX && extraerNumeros(p->IR, pedido) == BIEN)
            admite = recursosAlcanzan(pedido);

        if (admite)
        {
            if (anterior) anterior->siguiente = siguiente;
            else nuevos->frente = siguiente;
            if (nuevos->final == p) nuevos->final = anterior;
            if (nuevos->tamanio > 0) nuevos->tamanio--;

            for (int i = 0; i < NUM_RECURSOS; i++) p->max[i] = pedido[i];
            p->siguiente = NULL;
            p->estado = ESPERA;
            encolar(listos, p);
        }
        else
        {
            anterior = p;
        }
        p = siguiente;
    }
}

/* Reintenta los GET de Bloqueados en orden de llegada. */
void revisarBloqueados(Cola *bloqueados, Cola *listos)
{
    if (!bloqueados || !listos) return;

    PCB *p = bloqueados->frente;
    PCB *anterior = NULL;
    while (p)
    {
        PCB *siguiente = p->siguiente;
        int pedido[NUM_RECURSOS];
        int listo = (p->IR && extraerNumeros(p->IR, pedido) == BIEN &&
                     recursosAlcanzan(pedido));

        if (listo)
        {
            if (anterior) anterior->siguiente = siguiente;
            else bloqueados->frente = siguiente;
            if (bloqueados->final == p) bloqueados->final = anterior;
            if (bloqueados->tamanio > 0) bloqueados->tamanio--;

            recursosOtorgar(p, pedido);
            /* GET ya atendido; si era el ultimo renglon, IR queda NULL.
               main.c debe finalizar el proceso sin volver a ejecutar GET. */
            p->IR = p->IR->sig;
            p->siguiente = NULL;
            p->estado = ESPERA;
            encolar(listos, p);
        }
        else
        {
            anterior = p;
        }
        p = siguiente;
    }
}

/*
 * kill: busca el proceso en Ejecucion y en Listos. Si lo encuentra lo manda a
 * Terminados con estatusFinal = KILLED y los registros calculados hasta ahora.
 * Regresa BIEN o PROCESO_NO_EXISTE.
 * TODO Entrega 3: liberar sus recursos (recursosLiberarProceso).
 */
int matarProceso(int id, PCB **ejecucion, Cola *listos, Cola *terminados)
{
    PCB *objetivo = NULL;

    if (ejecucion && *ejecucion && (*ejecucion)->id == id) {
        objetivo = *ejecucion;
        *ejecucion = NULL;
        guardarContexto(objetivo);          /* reg tiene los valores actuales */
    } else {
        objetivo = extraerPorId(listos, id);
    }

    if (!objetivo) {
        return PROCESO_NO_EXISTE;
    }

    objetivo->estado = TERMINADO;
    objetivo->estatusFinal = KILLED;
    objetivo->ejecutadas = 0;
    encolar(terminados, objetivo);
    return BIEN;
}
