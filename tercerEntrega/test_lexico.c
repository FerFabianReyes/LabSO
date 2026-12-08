#include "prototipos.h"
#include <assert.h>

/* Prueba del lexico y sintactico con los programas de programas/ (sin curses). */

Registros *reg = NULL;

/* Carga un .asm y compara el error de cada renglon con lo esperado. */
static void revisar(const char *nombre, int n, const int esperado[])
{
    char ruta[128];
    snprintf(ruta, sizeof(ruta), "programas/%s", nombre);

    Archivo *a = crearArchivo();
    assert(a != NULL);
    assert(leerArchivo(ruta, a) == BIEN);
    assert(tokenizar(a) == BIEN);
    assert(verifSintaxis(a) == BIEN);
    assert(a->tamanio == n);

    int i = 0;
    for (Renglon *r = a->inicio; r; r = r->sig, i++) {
        if (r->error != esperado[i]) {
            printf("%s renglon %d: esperado %d, obtenido %d\n",
                   nombre, i + 1, esperado[i], r->error);
        }
        assert(r->error == esperado[i]);
    }
    liberarArchivo(a);
    printf("%s: correcto\n", nombre);
}

int main(void)
{
    int v1[]  = {BIEN, BIEN, BIEN, BIEN, BIEN, BIEN};
    int v2[]  = {BIEN, BIEN, BIEN, BIEN, BIEN, BIEN, BIEN};
    int exc[] = {BIEN, BIEN, BIEN, BIEN};                    /* >8 no es error lexico */
    int sm1[] = {FALTA_MAX, BIEN, BIEN};
    int sm2[] = {FALTA_MAX, BIEN, BIEN};
    int neg[] = {NUMEROS_INVALIDOS, BIEN, BIEN};
    int dec[] = {NUMEROS_INVALIDOS, BIEN, BIEN};
    int get[] = {BIEN, NUMEROS_INVALIDOS, NUMEROS_INVALIDOS, NUMEROS_INVALIDOS, BIEN};
    int sin[] = {BIEN, INSTR_REG_INCUMPLIDA, PARAMETROS_EXTRA, INICIA_MINUSCULA,
                 INSTRUCCION_NO_RECONOCIDA, BIEN};
    int inc[] = {PARAMETROS_INSUFICIENTES, PARAMETROS_EXTRA, PARAMETROS_INCORRECTOS, BIEN};

    revisar("valido1.asm", 6, v1);
    revisar("valido2.asm", 7, v2);
    revisar("exceso.asm", 4, exc);
    revisar("sin_max1.asm", 3, sm1);
    revisar("sin_max2.asm", 3, sm2);
    revisar("max_negativo.asm", 3, neg);
    revisar("max_decimal.asm", 3, dec);
    revisar("get_invalido.asm", 5, get);
    revisar("error_sintaxis.asm", 6, sin);
    revisar("max_incompleto.asm", 4, inc);

    puts("Pruebas de lexico y sintaxis: correctas");
    return 0;
}