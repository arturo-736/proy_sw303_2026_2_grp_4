# Evaluador de Rendimiento Fotovoltaico
#
#   make          -> version estandar (C99 + libm). Graficos ASCII en consola.
#   make gui      -> version con ventana raylib (define USAR_RAYLIB). Requiere raylib instalada.
#   make test     -> pruebas de verificacion (version estandar).
#   make clean    -> elimina binarios, objetos y CSV generados.
#
# Si raylib esta en una ruta no estandar, ajuste RAYLIB_LIBS, por ejemplo:
#   make gui RAYLIB_CFLAGS="-I/ruta/include" RAYLIB_LIBS="-L/ruta/lib -lraylib -lm -lpthread -ldl -lrt -lX11"
# En macOS, por ejemplo: RAYLIB_LIBS="-lraylib -framework CoreVideo -framework IOKit -framework Cocoa -framework GLUT -framework OpenGL -lm"

CC       = gcc
CFLAGS   = -std=c99 -Wall -Wextra -pedantic -g
RAYLIB_LIBS   ?= -lraylib -lm -lpthread -ldl -lrt -lX11
RAYLIB_CFLAGS ?=

CORE_SRC = lector_datos.c configuracion_panel.c modelo_potencia.c \
           integracion_energia.c comparacion.c reportes.c
CORE_OBJ_STD = $(patsubst %.c,build/std/%.o,$(CORE_SRC))

# ---- Variante estandar (por defecto) ----
ifneq ($(USAR_GUI),1)
DEFS    = 
OBJDIR  = build/std
EXTRA_SRC =
LIBS    = -lm
BIN     = fotovoltaico
endif

# ---- Variante con raylib (make gui) ----
ifeq ($(USAR_GUI),1)
DEFS    = -DUSAR_RAYLIB $(RAYLIB_CFLAGS)
OBJDIR  = build/gui
EXTRA_SRC = ventana_raylib.c
LIBS    = $(RAYLIB_LIBS)
BIN     = fotovoltaico_gui
endif

SRC = main.c $(CORE_SRC) $(EXTRA_SRC)
OBJ = $(patsubst %.c,$(OBJDIR)/%.o,$(SRC))
CORE_OBJ = $(patsubst %.c,$(OBJDIR)/%.o,$(CORE_SRC))

all: $(BIN)

gui:
	$(MAKE) USAR_GUI=1 fotovoltaico_gui

$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(CC) $(CFLAGS) $(DEFS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LIBS)

# Las pruebas siempre se compilan en la variante estandar.
test: build/std/test_modelo
	./build/std/test_modelo

build/std/test_modelo: build/std/test_modelo.o $(CORE_OBJ_STD)
	$(CC) $(CFLAGS) -o $@ $^ -lm

build/std/test_modelo.o: test_modelo.c
	mkdir -p build/std
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build fotovoltaico fotovoltaico_gui resultados_*.csv

.PHONY: all gui test clean
