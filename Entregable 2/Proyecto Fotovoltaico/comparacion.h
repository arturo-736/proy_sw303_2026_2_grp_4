#ifndef COMPARACION_H
#define COMPARACION_H

#include "configuracion_panel.h"

/* Diferencias A - B (RF-07). */
typedef struct {
    double dE_diaria; /* Wh */
    double dP_max;    /* W  */
    double dL_temp;   /* Wh */
    double dL_sist;   /* Wh */
} ResultadoComparacion;

/*
 * Calcula las diferencias ConfigA - ConfigB.
 * Devuelve 1 si ambas configuraciones tienen resultados calculados; 0 si no.
 */
int comparar_configuraciones(const ConfigPanel *A, const ConfigPanel *B,
                             ResultadoComparacion *res);

#endif
