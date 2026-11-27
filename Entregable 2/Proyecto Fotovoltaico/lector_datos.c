#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "lector_datos.h"

#define ENCABEZADO "hora,irradiancia,temperatura"

/* Devuelve 1 si la linea solo contiene espacios en blanco. */
static int linea_vacia(const char *s)
{
    while (*s) {
        if (*s != ' ' && *s != '\t' && *s != '\r' && *s != '\n')
            return 0;
        s++;
    }
    return 1;
}

/* Quita espacios y saltos de linea al final de la cadena. */
static void recortar_final(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' ||
                     s[n - 1] == '\r' || s[n - 1] == '\n'))
        s[--n] = '\0';
}

/* Convierte un campo a real finito; el campo debe contener solo ese numero. */
static int parsear_real(const char *s, double *v)
{
    char *fin;

    while (*s == ' ' || *s == '\t')
        s++;
    *v = strtod(s, &fin);
    if (fin == s || !isfinite(*v))
        return 0;
    while (*fin == ' ' || *fin == '\t' || *fin == '\r' || *fin == '\n')
        fin++;
    return *fin == '\0';
}

/* Exige exactamente tres campos numericos separados por comas. */
static int parsear_fila(const char *linea, double *h, double *g, double *t)
{
    char copia[256];
    char *c1, *c2;

    strncpy(copia, linea, sizeof(copia) - 1);
    copia[sizeof(copia) - 1] = '\0';

    c1 = strchr(copia, ',');
    if (c1 == NULL)
        return 0;
    c2 = strchr(c1 + 1, ',');
    if (c2 == NULL)
        return 0;
    if (strchr(c2 + 1, ',') != NULL)
        return 0;

    *c1 = '\0';
    *c2 = '\0';
    return parsear_real(copia, h) && parsear_real(c1 + 1, g) && parsear_real(c2 + 1, t);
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
    char sin_salto[256];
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

        if (linea_vacia(linea))
            continue;

        if (!encabezado_visto) {
            strcpy(sin_salto, linea);
            recortar_final(sin_salto);
            if (strcmp(sin_salto, ENCABEZADO) != 0) {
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
