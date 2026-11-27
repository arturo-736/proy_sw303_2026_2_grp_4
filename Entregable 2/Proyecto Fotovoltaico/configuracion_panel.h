#ifndef CONFIGURACION_PANEL_H
#define CONFIGURACION_PANEL_H

#include "lector_datos.h" /* MAX_REGISTROS */

/*
 * Configuracion de una instalacion: parametros nominales (entrada) y
 * series / estadisticos calculados (salida). Se usa para ConfigA y ConfigB.
 */
typedef struct {
    /* --- Parametros nominales --- */
    double P_nom;      /* W, potencia nominal unitaria (> 0)      */
    int    N;          /* cantidad de paneles (>= 1)              */
    double gamma_porc; /* %/C, coeficiente termico (|g| <= 5.0)   */
    double eta_sist;   /* eficiencia global (0 < eta <= 1)        */

    /* --- Series horarias --- */
    double P_ideal[MAX_REGISTROS]; /* W  */
    double P_neta[MAX_REGISTROS];  /* W  */
    double L_temp[MAX_REGISTROS];  /* W  */
    double L_sist[MAX_REGISTROS];  /* W  */
    double E_acum[MAX_REGISTROS];  /* Wh */

    /* --- Estadisticos globales --- */
    double P_max;        /* W  */
    double L_temp_total; /* Wh */
    double L_sist_total; /* Wh */
    double E_diaria;     /* Wh */

    /* --- Estado --- */
    int configurada; /* 1 si los parametros fueron validados */
    int calculada;   /* 1 si las series estan al dia          */
} ConfigPanel;

/* Deja la configuracion vacia (sin parametros ni resultados). */
void inicializar_config(ConfigPanel *cfg);

/* Marca los resultados como desactualizados (p. ej. al cargar datos nuevos). */
void invalidar_resultados(ConfigPanel *cfg);

/*
 * RF-03: valida rangos y guarda los parametros.
 * Devuelve 1 si son validos; en caso contrario imprime el motivo y devuelve 0
 * sin modificar cfg.
 */
int configurar_panel(ConfigPanel *cfg, double P_nom, int N,
                     double gamma_porc, double eta_sist);

/* CU-02: pide los parametros por consola (reintenta hasta que sean validos). */
void ingresar_config_interactivo(ConfigPanel *cfg, const char *nombre);

#endif
