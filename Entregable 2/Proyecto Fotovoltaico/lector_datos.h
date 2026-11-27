#ifndef LECTOR_DATOS_H
#define LECTOR_DATOS_H

/* Maximo de registros horarios que acepta el sistema (RF-01). */
#define MAX_REGISTROS 25

/* Datos meteorologicos leidos del CSV (hora,irradiancia,temperatura). */
typedef struct {
    double hora[MAX_REGISTROS]; /* h     */
    double G[MAX_REGISTROS];    /* W/m2  */
    double T[MAX_REGISTROS];    /* grados C */
    int n;                      /* total de registros; n = 0 => sin datos validos */
} DatosClima;

/*
 * RF-01 / RF-02 / CU-01
 * Lee y valida el archivo CSV. Devuelve 1 si todo es valido; en caso de error
 * muestra un mensaje en consola, asigna n = 0 y devuelve 0.
 * La primera fila debe ser exactamente hora,irradiancia,temperatura; se descarta.
 * Solo se ignoran las lineas vacias.
 */
int cargar_datos(const char *ruta, DatosClima *datos);

#endif
