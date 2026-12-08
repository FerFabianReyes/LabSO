CC     = gcc
CFLAGS = -Wall -Wextra -std=gnu11
LIBS   = -lncursesw

# Archivos del proyecto, excepto las pruebas
SRC = $(filter-out test_%.c, $(wildcard *.c))
OBJ = $(SRC:.c=.o)
EXE = proyecto

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBS) -o $@

%.o: %.c prototipos.h estructuras.h
	$(CC) $(CFLAGS) -c $< -o $@

# ---- Pruebas (sin curses) ----

TESTS = test_colas test_planificador test_recursos test_carga test_c3 test_fre

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

test_colas: test_colas.c colas.c estructuras.h
	$(CC) $(CFLAGS) test_colas.c colas.c -o $@

test_planificador: test_planificador.c planificador.c colas.c estructuras.h prototipos.h
	$(CC) $(CFLAGS) -DLABSO_TEST_SIN_CURSES test_planificador.c planificador.c colas.c recursos.c -o $@

test_c3: test_c3.c planificador.c colas.c recursos.c estructuras.h prototipos.h
	$(CC) $(CFLAGS) -DLABSO_TEST_SIN_CURSES test_c3.c planificador.c colas.c recursos.c -o $@

test_carga: test_carga.c archivos.c colas.c tokens.c lexicoSintactico.c instrucciones.c recursos.c estructuras.h prototipos.h
	$(CC) $(CFLAGS) -DLABSO_TEST_SIN_CURSES test_carga.c archivos.c colas.c tokens.c lexicoSintactico.c instrucciones.c recursos.c -o $@

test_fre: test_fre.c archivos.c colas.c tokens.c lexicoSintactico.c instrucciones.c recursos.c planificador.c estructuras.h prototipos.h
	$(CC) $(CFLAGS) -DLABSO_TEST_SIN_CURSES test_fre.c archivos.c colas.c tokens.c lexicoSintactico.c instrucciones.c recursos.c planificador.c -o $@

test_recursos: test_recursos.c recursos.c estructuras.h prototipos.h
	$(CC) $(CFLAGS) test_recursos.c recursos.c -o $@

clean:
	rm -f $(OBJ) $(EXE) $(TESTS) test_lexico test_c3_asan

# Compila y ejecuta las pruebas con AddressSanitizer y UndefinedBehaviorSanitizer.
asan:
	$(CC) -Wall -Wextra -std=gnu11 -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -DLABSO_TEST_SIN_CURSES test_c3.c planificador.c colas.c recursos.c -o test_c3_asan
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 ./test_c3_asan
	rm -f test_c3_asan

.PHONY: all clean test asan