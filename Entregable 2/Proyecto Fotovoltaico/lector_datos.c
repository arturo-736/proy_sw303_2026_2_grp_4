#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "lector_datos.h"

#define ENCABEZADO "hora,irradiancia,temperatura"

/* Devuelve 1 si la linea solo contiene espacios en blanco. */
static int linea_vacia(const char *s)
{ 
    return strspn(s, " \t\r\n") == strlen(s);
}

/* Exige exactamente tres campos numericos separados por comas. */
static int parsear_fila(const char *linea, double *h, double *g, double *t)
{
    double a, b, c;
    int n = 0;
    int campos = sscanf(linea, " %lf , %lf , %lf %n", &a, &b, &c, &n);

    if (campos != 3)
        return 0;                       /* faltan campos o hay texto inválido */
    if (linea[n] != '\0' && linea[n] != '\n' && linea[n] != '\r')
        return 0;                       /* sobra texto después de la tercera columna */
    if (!isfinite(a) || !isfinite(b) || !isfinite(c))
        return 0;                       /* rechaza nan e inf */

    *h = a;
    *g = b;
    *t = c;
    return 1;
}

static int fallar(FILE *f, DatosClima *datos)
{
    fclose(f);
    datos->n = 0;
    return 0;
}

int cargar_datos(const char *ruta, DatosClima *datos)
{
    FILE *f;
    char linea[256];
    int num_linea = 0;
    int encabezado_visto = 0;
    int n = 0;
    double h, g, t;

    datos->n = 0;

    f = fopen(ruta, "r");
    if (f == NULL) {
        printf("Error: no se pudo abrir el archivo '%s'.\n", ruta);
        return 0;
    }

    while (fgets(linea, sizeof(linea), f) != NULL) {
        num_linea++;
        
        if (strlen(linea) > 0 && linea[strlen(linea) - 1] != '\n' && !feof(f)) {
            printf("Error (linea %d): la linea excede 255 caracteres.\n", num_linea);
            return fallar(f, datos);
        }

        if (linea_vacia(linea))
            continue;

        if (!encabezado_visto) {
            if (strncmp(linea, ENCABEZADO, strlen(ENCABEZADO)) != 0 || !linea_vacia(linea + strlen(ENCABEZADO))) {
                printf("Error (linea %d): el encabezado debe ser exactamente '%s'.\n",
                       num_linea, ENCABEZADO);
                return fallar(f, datos);
            }
            encabezado_visto = 1;
            continue;
        }

        if (!parsear_fila(linea, &h, &g, &t)) {
            printf("Error (linea %d): se esperaban exactamente tres valores numericos "
                   "(hora,irradiancia,temperatura).\n", num_linea);
            return fallar(f, datos);
        }

        if (n >= MAX_REGISTROS) {
            printf("Error (linea %d): el archivo excede el maximo de %d registros.\n",
                   num_linea, MAX_REGISTROS);
            return fallar(f, datos);
        }

        if (h < 0.0 || h > 24.0) {
            printf("Error (linea %d): la hora debe estar entre 0 y 24 (%.2f).\n", num_linea, h);
            return fallar(f, datos);
        }

        if (g < 0.0) {
            printf("Error (linea %d): irradiancia negativa (%.2f W/m2).\n", num_linea, g);
            return fallar(f, datos);
        }

        if (n >= 1 && !(h > datos->hora[n - 1])) {
            printf("Error (linea %d): la hora debe ser estrictamente creciente (%.2f <= %.2f).\n",
                   num_linea, h, datos->hora[n - 1]);
            return fallar(f, datos);
        }

        datos->hora[n] = h;
        datos->G[n] = g;
        datos->T[n] = t;
        n++;
    }

    fclose(f);

    if (!encabezado_visto) {
        printf("Error: el archivo esta vacio o no tiene encabezado.\n");
        datos->n = 0;
        return 0;
    }

    if (n < 1) {
        printf("Error: el archivo no contiene registros validos.\n");
        datos->n = 0;
        return 0;
    }

    datos->n = n;
    return 1;
}
