#ifndef INTEGRACION_ENERGIA_H
#define INTEGRACION_ENERGIA_H

#include "lector_datos.h"
#include "configuracion_panel.h"

/*
 * RF-06: integra P_neta[] con la regla del trapecio y llena E_acum[] y
 * E_diaria (Wh). Si n = 1 usa dt = 1 h.
 * Requiere que calcular_potencia() ya se haya ejecutado.
 * Devuelve 1 si se calculo; 0 si no hay datos (n < 1).
 */
int integrar_energia(const DatosClima *datos, ConfigPanel *cfg);

#endif
