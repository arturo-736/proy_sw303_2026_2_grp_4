#ifndef VENTANA_RAYLIB_H
#define VENTANA_RAYLIB_H

#include "lector_datos.h"
#include "configuracion_panel.h"

/*
 * Ventana interactiva (solo con USAR_RAYLIB, es decir, con `make gui`).
 * Muestra la irradiancia (barras) y la potencia neta de A y B (lineas).
 * Al pasar el cursor sobre la grafica aparecen los valores de esa hora.
 * ESC o cerrar la ventana regresan al menu.
 * A o B pueden ser NULL si esa configuracion no esta definida; ambas deben
 * tener resultados calculados.
 */
void mostrar_ventana(const DatosClima *datos, const ConfigPanel *A, const ConfigPanel *B);

#endif
