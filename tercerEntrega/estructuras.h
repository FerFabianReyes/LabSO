
#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H
#define NUM_RECURSOS     3
#define LIMITE_RECURSOS  8

typedef struct Token{
    char *textoToken;
    int tipoParam;
    struct Token *sig;
} Token;

typedef struct Renglon{
    char *texto;
    int error;
    struct Renglon *sig;
    Token *primerToken;
    Token *ultimoToken;
} Renglon;

typedef struct {
    Renglon *inicio;
    Renglon *final;
    int tamanio;
} Archivo;

/*
 * Banco de registros activo de la CPU.
 */
typedef struct {
    int EAX;    int EBX;
    int ECX;    int EDX;
} Registros;

extern Registros *reg;

extern int Q;
extern int recursos[NUM_RECURSOS];

/*
 * Cada PCB conserva una copia propia de sus registros.
 */
typedef struct PCB{
    Registros *registro;
    char *nombre;
    Archivo *programa;
    int PC;
    Renglon *IR;
    int estado;
    int espera;
    int id;
    int max[NUM_RECURSOS];
    int usado[NUM_RECURSOS];
    int ejecutadas;
    int estatusFinal;
    struct PCB *siguiente;
} PCB;

/*
 * Cola FIFO de PCB.
 */
typedef struct {
    PCB *frente;
    PCB *final;
    int tamanio;
} Cola;

/*------------ TIPO DE PARAMETRO ------------*/
typedef enum tipoParametro{
    INSTR = 1, REG_COM, REG, NUM, NUM_COM
} tipoParametro;

/*------------ COMANDO EN LA TERMINAL ------------*/
typedef enum comandoTerminal{
    SALIR = 10, EJECUTAR_ARCHIVO, KILL_PROCESO
} comandoTerminal;

/*------------ ESTADOS DEL SISTEMA ------------*/
typedef enum estadoSistema{
    EJECUCION = 50, ESPERA, TERMINADO, NUEVO, BLOQUEADO
} estadoSistema;

/*------------ ERRORES Y ADVERTENCIAS ------------*/
typedef enum errorAdvertencia{
    BIEN = 0,

/*----- Archivos -----*/
    NOMBRE_INCORRECTO = 100,
    NO_HAY_ARCHIVO,
    NO_HAY_TEXTO,

/*----- Tokens -----*/
    LINEA_VACIA = 200,

/*----- Lexico -----*/
    TIPO_PARAM_INVALIDO = 300,
    INICIA_MINUSCULA,
    REGISTRO_INVALIDO,
    NUM_DECIMAL,

/*----- Sintactico -----*/
    INSTR_REG_INCUMPLIDA = 400,
    PARAMETROS_INCORRECTOS,
    PARAMETROS_INSUFICIENTES,
    PARAMETROS_EXTRA,
    DIV_ENTRE_CERO,
    ESPACIOS_EXTRA,
    INSTRUCCION_NO_RECONOCIDA,
    COMA_CON_ESPACIOS,

/*----- Comandos -----*/
    COMANDO_INVALIDO = 500,

/*----- Recursos -----*/
    FALTA_MAX = 600,
    MAX_EXCEDE_LIMITE,
    GET_EXCEDE_LIMITE,
    NUMEROS_INVALIDOS,
    FRE_INVALIDO,

/*----- Procesos -----*/
    KILLED = 700,
    PROCESO_NO_EXISTE

} errorAdvertencia;

#endif
