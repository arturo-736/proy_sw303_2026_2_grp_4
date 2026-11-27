#ifndef REPORTES_H
#define REPORTES_H

#include "lector_datos.h"
#include "configuracion_panel.h"
#include "comparacion.h"

/* RF-08: grafica en consola (barras ASCII) irradiancia y potencia neta vs hora. */
void graficar_series(const DatosClima *datos, const ConfigPanel *cfg);

/*
 * RF-09: exporta las series horarias y las estadisticas globales a un CSV.
 * Devuelve 1 si se escribio correctamente; 0 si no se pudo crear el archivo.
 */
int exportar_csv(const char *ruta, const DatosClima *datos, const ConfigPanel *cfg);

/* RF-09: imprime la tabla comparativa ConfigA vs ConfigB. */
void imprimir_comparacion(const ConfigPanel *A, const ConfigPanel *B,
                          const ResultadoComparacion *res);

/* Resumen de una configuracion (energia en Wh y kWh, P_max y perdidas). */
void imprimir_resumen(const ConfigPanel *cfg, const char *nombre);

#endif
