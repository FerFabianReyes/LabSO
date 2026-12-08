#include "prototipos.h"
#include <errno.h>

PCB* crearPCB(Archivo *prog, char *nombre)
{
    if (!prog) { return NULL; }

    PCB *nueva = calloc(1, sizeof(PCB));
    if (!nueva) { return NULL; }

    char *base = nombre ? strrchr(nombre, '/') : NULL;
    nueva->nombre = strdup(base ? base + 1 : (nombre ? nombre : ""));
    nueva->registro = crearRegistro();

    if (!nueva->nombre || !nueva->registro) {
        free(nueva->nombre);
        free(nueva->registro);
        free(nueva);
        return NULL;
    }

    nueva->programa = prog;
    nueva->PC = 0;
    nueva->IR = prog->inicio;
    nueva->estado = ESPERA;
    nueva->espera = 0;
    static int siguienteId = 0;
    nueva->id = siguienteId++;
    nueva->siguiente = NULL;
    return nueva;
}
 
Archivo* crearArchivo()
{
    Archivo *nuevo = malloc(sizeof(Archivo));
    if (!nuevo) { return NULL; }
    nuevo->final = NULL;
    nuevo->inicio = NULL;
    nuevo->tamanio = 0;
    return nuevo;
}

Renglon* crearRenglon(char *texto)
{
    Renglon *nuevo = malloc(sizeof(Renglon));
    if (!nuevo) { return NULL; }
    nuevo->texto = strdup(texto);
    if (!nuevo->texto) { free(nuevo); return NULL; }
    /* Quita \n y \r  */
    nuevo->texto[strcspn(nuevo->texto, "\r\n")] = '\0';
    nuevo->error = BIEN;
    nuevo->sig = NULL;
    nuevo->primerToken = NULL;
    nuevo->ultimoToken = NULL;
    return nuevo;
}

void agregarRenglon(Archivo *archivo, char *texto)
{
    if (!archivo || !texto) { return; }
    Renglon *nuevo = crearRenglon(texto);
    if (!nuevo) { return; }
    if (archivo->final) {
        archivo->final->sig = nuevo;
    } else {
        archivo->inicio = nuevo;
    }
    archivo->final = nuevo;
    archivo->tamanio++;
}

void liberarArchivo(Archivo *archivo)
{
    if (!archivo) { return; }
    Renglon *actual = archivo->inicio;
    while (actual) {
        Renglon *temp = actual;
        actual = actual->sig;
        liberarRenglon(temp);
    }
    free(archivo);
}

void liberarPCB(PCB *ejec)
{
    if (!ejec) { return; }
    liberarArchivo(ejec->programa);
    free(ejec->nombre);
    free(ejec->registro);
    ejec->registro = NULL;
    free(ejec);
}

int leerArchivo(char *nomArchivo, Archivo *archivo)
{
    if (!archivo) { return NO_HAY_ARCHIVO; }
    if (!nomArchivo) { return NOMBRE_INCORRECTO; }

    char *ren = NULL;
    size_t tamanio = 0;

    errno = 0;
    FILE *arch = fopen(nomArchivo, "r");
    if (arch == NULL) {
        return (errno == ENOENT || errno == ENOTDIR)
                   ? NOMBRE_INCORRECTO : NO_HAY_ARCHIVO;
    }

    ssize_t leidos;
    while ((leidos = getline(&ren, &tamanio, arch)) != -1) {
        int anterior = archivo->tamanio;
        agregarRenglon(archivo, ren);
        if (archivo->tamanio == anterior) {
            free(ren);
            fclose(arch);
            return NO_HAY_ARCHIVO;
        }
    }

    int errorLectura = ferror(arch);
    fclose(arch);
    free(ren);
    return errorLectura ? NO_HAY_ARCHIVO : BIEN;
}

/* Carga el archivo, valida MAX y deja el proceso en Nuevos o Terminados. */
int cargarArchivo(char *nombre, Cola *nuevos, Cola *terminados)
{
    if (!nombre || !*nombre) { return NOMBRE_INCORRECTO; }
    if (!nuevos || !terminados) { return NO_HAY_ARCHIVO; }

    Archivo *archivo = crearArchivo();
    if (!archivo) { return NO_HAY_ARCHIVO; }

    int resultado = leerArchivo(nombre, archivo);
    if (resultado == BIEN) { resultado = tokenizar(archivo); }
    if (resultado == BIEN) { resultado = verifSintaxis(archivo); }

    if (resultado != BIEN) {
        liberarArchivo(archivo);
        return resultado;
    }

    /* MAX debe ser la primera instruccion del programa. */
    Renglon *maxRenglon = archivo->inicio;
    while (maxRenglon && maxRenglon->error == LINEA_VACIA)
        maxRenglon = maxRenglon->sig;

    int pedido[NUM_RECURSOS] = {0, 0, 0};
    if (!maxRenglon || !maxRenglon->primerToken ||
        strcmp(maxRenglon->primerToken->textoToken, "MAX") != 0) {
        resultado = FALTA_MAX;
    } else {
        resultado = extraerNumeros(maxRenglon, pedido);
        if (resultado == BIEN) {
            for (int i = 0; i < NUM_RECURSOS; i++) {
                if (pedido[i] > LIMITE_RECURSOS) {
                    resultado = MAX_EXCEDE_LIMITE;
                    break;
                }
            }
        }
    }

    PCB *proceso = crearPCB(archivo, nombre);
    if (!proceso) {
        liberarArchivo(archivo);
        return NO_HAY_ARCHIVO;
    }

    if (resultado != BIEN) {
        proceso->estado = TERMINADO;
        proceso->estatusFinal = resultado;
        encolar(terminados, proceso);
        return resultado;
    }

    /* Guarda el MAX validado en el PCB y conserva MAX como IR inicial. */
    for (int i = 0; i < NUM_RECURSOS; i++)
        proceso->max[i] = pedido[i];
    proceso->IR = maxRenglon;
    proceso->estado = NUEVO;
    encolar(nuevos, proceso);
    return BIEN;
}
