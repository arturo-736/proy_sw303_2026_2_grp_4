#ifndef MODELO_POTENCIA_H
#define MODELO_POTENCIA_H

#include "lector_datos.h"
#include "configuracion_panel.h"

#define G_STC 1000.0 /* W/m2 */
#define T_STC 25.0   /* grados C */

/*
 * RF-05: estima P_ideal[], P_neta[], L_temp[], L_sist[], P_max,
 * L_temp_total y L_sist_total para cada registro horario.
 * Devuelve 1 si se calculo; 0 si no hay datos validos (n < 1) o la
 * configuracion no esta definida.
 */
int calcular_potencia(const DatosClima *datos, ConfigPanel *cfg);

#endif
