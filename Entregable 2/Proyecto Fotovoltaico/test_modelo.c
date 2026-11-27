/* Pruebas de verificacion segun la matriz 5.4 del Entregable 1. */
#include <stdio.h>
#include <math.h>
#include "lector_datos.h"
#include "configuracion_panel.h"
#include "modelo_potencia.h"
#include "integracion_energia.h"
#include "comparacion.h"

static int fallos = 0;

static void check(int cond, const char *desc)
{
    printf("[%s] %s\n", cond ? "OK  " : "FALLA", desc);
    if (!cond) fallos++;
}

static int casi(double a, double b) { return fabs(a - b) < 1e-9; }

static void escribir(const char *ruta, const char *texto)
{
    FILE *f = fopen(ruta, "w");
    fputs(texto, f);
    fclose(f);
}

static DatosClima un_registro(double G, double T)
{
    DatosClima d;
    d.n = 1; d.hora[0] = 12.0; d.G[0] = G; d.T[0] = T;
    return d;
}

int main(void)
{
    static ConfigPanel c, a, b;
    static DatosClima d;
    ResultadoComparacion r;
    double bal;

    /* --- Caso 1: irradiancia cero --- */
    inicializar_config(&c);
    configurar_panel(&c, 400.0, 10, -0.4, 0.9);
    d = un_registro(0.0, 60.0);
    calcular_potencia(&d, &c); integrar_energia(&d, &c);
    check(c.P_ideal[0] == 0 && c.P_neta[0] == 0 && c.L_temp[0] == 0 && c.L_sist[0] == 0,
          "Caso 1: G=0 -> P_ideal=P_neta=L_temp=L_sist=0");
    check(c.E_diaria == 0.0, "Caso 1: energia = 0 Wh");

    /* --- Caso 2: STC --- */
    d = un_registro(1000.0, 25.0);
    calcular_potencia(&d, &c); integrar_energia(&d, &c);
    check(casi(c.P_ideal[0], 4000.0), "Caso 2: P_ideal = N*Pnom = 4000 W");
    check(casi(c.L_temp[0], 0.0), "Caso 2: L_temp = 0");
    check(casi(c.P_neta[0], 3600.0), "Caso 2: P_neta = P_ideal*eta = 3600 W");
    check(casi(c.L_sist[0], 400.0), "Caso 2: L_sist = P_ideal*(1-eta) = 400 W");
    check(casi(c.E_diaria, 3600.0), "Caso 2 (n=1): E = P_neta * 1 h = 3600 Wh");

    /* --- Caso 3a: temperatura alta (45 C) --- */
    d = un_registro(1000.0, 45.0);
    calcular_potencia(&d, &c);
    check(casi(c.P_neta[0], 4000.0 * 0.92 * 0.9), "Caso 3 alta: P_neta = 0.92*P_ideal*eta");
    check(casi(c.L_temp[0], 0.08 * 4000.0), "Caso 3 alta: L_temp = 0.08*P_ideal");
    check(casi(c.L_sist[0], 0.92 * 4000.0 * 0.1), "Caso 3 alta: L_sist = 0.92*P_ideal*(1-eta)");
    bal = c.P_neta[0] + c.L_temp[0] + c.L_sist[0];
    check(casi(bal, c.P_ideal[0]), "Caso 3 alta: P_ideal = P_neta + L_temp + L_sist");

    /* --- Caso 3b: temperatura baja (15 C) --- */
    d = un_registro(1000.0, 15.0);
    calcular_potencia(&d, &c);
    check(casi(c.L_temp[0], 0.0), "Caso 3 baja: L_temp = 0 (f_temp = 1)");
    check(casi(c.P_neta[0] + c.L_sist[0], c.P_ideal[0]), "Caso 3 baja: balance de potencia");

    /* --- Temperatura extrema: f_temp acotado en 0, P_neta >= 0 --- */
    configurar_panel(&c, 400.0, 10, -5.0, 0.9);
    d = un_registro(1000.0, 500.0);
    calcular_potencia(&d, &c);
    check(c.P_neta[0] >= 0.0 && casi(c.P_neta[0], 0.0) && casi(c.L_temp[0], c.P_ideal[0]),
          "Extremo: f_temp = 0, P_neta = 0, balance se mantiene");

    /* --- Gamma positivo da el mismo resultado que negativo (|gamma|) --- */
    configurar_panel(&a, 400.0, 10, 0.4, 0.9);
    d = un_registro(1000.0, 45.0);
    calcular_potencia(&d, &a);
    check(casi(a.L_temp[0], 320.0), "gamma = +0.4 equivale a -0.4");

    /* --- Regla del trapecio con serie de 3 puntos --- */
    configurar_panel(&a, 1000.0, 1, 0.0, 1.0);
    d.n = 3;
    d.hora[0] = 0; d.hora[1] = 1; d.hora[2] = 3;
    d.G[0] = 0;    d.G[1] = 1000; d.G[2] = 500;
    d.T[0] = d.T[1] = d.T[2] = 25;
    calcular_potencia(&d, &a); integrar_energia(&d, &a);
    /* trapecios: (0+1000)/2*1 = 500 ; (1000+500)/2*2 = 1500 -> 2000 Wh */
    check(casi(a.E_acum[1], 500.0) && casi(a.E_diaria, 2000.0), "Trapecio: E_diaria = 2000 Wh");
    check(casi(a.P_max, 1000.0), "P_max = 1000 W");

    /* --- Validaciones de configuracion --- */
    check(!configurar_panel(&c, 0.0, 1, -0.4, 0.9), "Config: Pnom = 0 rechazado");
    check(!configurar_panel(&c, 400.0, 0, -0.4, 0.9), "Config: N = 0 rechazado");
    check(!configurar_panel(&c, 400.0, 1, -5.1, 0.9), "Config: |gamma| > 5 rechazado");
    check(!configurar_panel(&c, 400.0, 1, -0.4, 0.0), "Config: eta = 0 rechazado");
    check(!configurar_panel(&c, 400.0, 1, -0.4, 1.01), "Config: eta > 1 rechazado");

    /* --- Comparacion --- */
    configurar_panel(&a, 400.0, 10, -0.4, 0.9);
    configurar_panel(&b, 400.0, 5, -0.4, 0.8);
    d = un_registro(1000.0, 25.0);
    check(!comparar_configuraciones(&a, &b, &r), "Comparacion: rechaza si no hay resultados");
    calcular_potencia(&d, &a); integrar_energia(&d, &a);
    calcular_potencia(&d, &b); integrar_energia(&d, &b);
    check(comparar_configuraciones(&a, &b, &r), "Comparacion: ejecuta con ambos calculados");
    check(casi(r.dE_diaria, 3600.0 - 1600.0) && casi(r.dP_max, 2000.0), "Comparacion: dE y dPmax correctos");

    /* --- Lector de CSV --- */
    escribir("t_ok.csv", "hora,irradiancia,temperatura\n0,0,20\n1,100,21\n2,200,22\n");
    check(cargar_datos("t_ok.csv", &d) && d.n == 3, "CSV valido: 3 registros");
    escribir("t_neg.csv", "0,0,20\n1,-5,21\n");
    check(!cargar_datos("t_neg.csv", &d) && d.n == 0, "CSV: irradiancia negativa -> n = 0");
    escribir("t_tiempo.csv", "0,0,20\n1,10,21\n1,20,22\n");
    check(!cargar_datos("t_tiempo.csv", &d) && d.n == 0, "CSV: hora no creciente -> n = 0");
    escribir("t_vacio.csv", "hora,irradiancia,temperatura\n");
    check(!cargar_datos("t_vacio.csv", &d) && d.n == 0, "CSV: sin registros -> n = 0");
    check(!cargar_datos("no_existe.csv", &d) && d.n == 0, "CSV: archivo inexistente -> n = 0");

    /* --- Perdidas totales integradas (Wh), no suma de W --- */
    configurar_panel(&a, 400.0, 10, -0.4, 0.9);
    d = un_registro(1000.0, 45.0);
    calcular_potencia(&d, &a); integrar_energia(&d, &a);
    check(casi(a.L_temp_total, 320.0) && casi(a.L_sist_total, 368.0),
          "Perdidas n=1: L_temp_total = 320 Wh, L_sist_total = 368 Wh (1 h)");
    d.n = 3;
    d.hora[0] = 0; d.hora[1] = 1; d.hora[2] = 3;
    d.G[0] = d.G[1] = d.G[2] = 1000.0;
    d.T[0] = d.T[1] = d.T[2] = 45.0;
    calcular_potencia(&d, &a); integrar_energia(&d, &a);
    /* L_temp constante 320 W: trapecios 320*1 + 320*2 = 960 Wh */
    check(casi(a.L_temp_total, 960.0), "Perdidas n=3: L_temp_total = 960 Wh (trapecio)");

    /* --- Lector: encabezado exacto (caso 7) --- */
    escribir("t_enc.csv", "hora,G,T\n0,0,20\n1,100,21\n");
    check(!cargar_datos("t_enc.csv", &d) && d.n == 0, "CSV: encabezado distinto -> n = 0");
    escribir("t_crlf.csv", "hora,irradiancia,temperatura\r\n0, 0 , 20\r\n1,100,21\r\n");
    check(cargar_datos("t_crlf.csv", &d) && d.n == 2, "CSV: encabezado con CRLF y espacios aceptado");
    escribir("t_sin_enc.csv", "0,0,20\n1,100,21\n");
    check(!cargar_datos("t_sin_enc.csv", &d) && d.n == 0, "CSV: sin encabezado -> n = 0");

    /* --- Lector: exactamente tres valores (caso 8) --- */
    escribir("t_dos.csv", "hora,irradiancia,temperatura\n0,0,20\n9.0,850\n");
    check(!cargar_datos("t_dos.csv", &d) && d.n == 0, "CSV: fila con dos valores -> n = 0");
    escribir("t_cuatro.csv", "hora,irradiancia,temperatura\n0,0,20\n1,100,21,99\n");
    check(!cargar_datos("t_cuatro.csv", &d) && d.n == 0, "CSV: fila con cuatro valores -> n = 0");
    escribir("t_nan.csv", "hora,irradiancia,temperatura\n0,nan,20\n");
    check(!cargar_datos("t_nan.csv", &d) && d.n == 0, "CSV: valor nan -> n = 0");

    /* --- Lector: hora entre 0 y 24 --- */
    escribir("t_h30.csv", "hora,irradiancia,temperatura\n30,500,20\n31,600,21\n");
    check(!cargar_datos("t_h30.csv", &d) && d.n == 0, "CSV: hora 30 -> n = 0");
    escribir("t_h24.csv", "hora,irradiancia,temperatura\n23,500,20\n24,600,21\n");
    check(cargar_datos("t_h24.csv", &d) && d.n == 2, "CSV: hora 24 aceptada (limite)");

    /* --- Lector: maximo de 25 registros (caso 11) --- */
    {
        FILE *f = fopen("t_25.csv", "w");
        int i;
        fprintf(f, "hora,irradiancia,temperatura\n");
        for (i = 0; i < 25; i++) fprintf(f, "%d,500,20\n", i);
        fclose(f);
    }
    check(cargar_datos("t_25.csv", &d) && d.n == 25, "CSV: 25 registros aceptados (limite)");
    {
        FILE *f = fopen("t_26.csv", "w");
        int i;
        fprintf(f, "hora,irradiancia,temperatura\n");
        for (i = 0; i < 25; i++) fprintf(f, "%d,500,20\n", i);
        fprintf(f, "24.5,500,20\n");
        fclose(f);
    }
    check(!cargar_datos("t_26.csv", &d) && d.n == 0, "CSV: 26 registros -> n = 0 (caso 11)");

    printf("\n%s (%d fallos)\n", fallos ? "HAY FALLOS" : "TODAS LAS PRUEBAS PASARON", fallos);
    remove("t_ok.csv"); remove("t_neg.csv"); remove("t_tiempo.csv"); remove("t_vacio.csv");
    remove("t_enc.csv"); remove("t_crlf.csv"); remove("t_sin_enc.csv"); remove("t_dos.csv");
    remove("t_cuatro.csv"); remove("t_nan.csv"); remove("t_h30.csv"); remove("t_h24.csv");
    remove("t_25.csv"); remove("t_26.csv");
    return fallos ? 1 : 0;
}
