#include <stdio.h>
#include "reportes.h"

#define ANCHO_BARRA 50

/* Imprime una serie como barras horizontales escaladas a su maximo. */
static void grafica_barras(const char *titulo, const char *unidad, char simbolo,
                           const double *hora, const double *valor, int n)
{
    int i, j, largo;
    double max = 0.0;

    for (i = 0; i < n; i++)
        if (valor[i] > max)
            max = valor[i];

    printf("\n%s\n", titulo);
    printf("  hora | %s (cada '%c' = %.2f %s)\n", "barra", simbolo,
           max > 0.0 ? max / ANCHO_BARRA : 0.0, unidad);
    printf("  -----+-");
    for (j = 0; j < ANCHO_BARRA + 12; j++)
        putchar('-');
    putchar('\n');

    for (i = 0; i < n; i++) {
        largo = (max > 0.0) ? (int)(valor[i] / max * ANCHO_BARRA + 0.5) : 0;
        printf("  %4.1f | ", hora[i]);
        for (j = 0; j < largo; j++)
            putchar(simbolo);
        printf(" %.2f\n", valor[i]);
    }
}

void graficar_series(const DatosClima *datos, const ConfigPanel *cfg)
{
    grafica_barras("Irradiancia G vs tiempo", "W/m2", '#',
                   datos->hora, datos->G, datos->n);
    grafica_barras("Potencia neta vs tiempo", "W", '*',
                   datos->hora, cfg->P_neta, datos->n);
}

int exportar_csv(const char *ruta, const DatosClima *datos, const ConfigPanel *cfg)
{
    FILE *f;
    int i;

    f = fopen(ruta, "w");
    if (f == NULL) {
        printf("Error: no se pudo crear el archivo '%s'.\n", ruta);
        return 0;
    }

    fprintf(f, "hora,G,T,P_ideal,P_neta,L_temp,L_sist,E_acum\n");
    for (i = 0; i < datos->n; i++) {
        fprintf(f, "%.2f,%.2f,%.2f,%.4f,%.4f,%.4f,%.4f,%.4f\n",
                datos->hora[i], datos->G[i], datos->T[i],
                cfg->P_ideal[i], cfg->P_neta[i],
                cfg->L_temp[i], cfg->L_sist[i], cfg->E_acum[i]);
    }

    fprintf(f, "\nestadistica,valor\n");
    fprintf(f, "E_diaria_Wh,%.4f\n", cfg->E_diaria);
    fprintf(f, "P_max_W,%.4f\n", cfg->P_max);
    fprintf(f, "L_temp_total_Wh,%.4f\n", cfg->L_temp_total);
    fprintf(f, "L_sist_total_Wh,%.4f\n", cfg->L_sist_total);

    fclose(f);
    return 1;
}

void imprimir_resumen(const ConfigPanel *cfg, const char *nombre)
{
    printf("\n=== Resumen %s ===\n", nombre);
    printf("Pnom = %.2f W | N = %d | gamma = %.3f %%/C | eta = %.3f\n",
           cfg->P_nom, cfg->N, cfg->gamma_porc, cfg->eta_sist);
    printf("E_diaria     = %12.2f Wh (%.3f kWh)\n", cfg->E_diaria, cfg->E_diaria / 1000.0);
    printf("P_max        = %12.2f W\n", cfg->P_max);
    printf("L_temp_total = %12.2f Wh\n", cfg->L_temp_total);
    printf("L_sist_total = %12.2f Wh\n", cfg->L_sist_total);
}

void imprimir_comparacion(const ConfigPanel *A, const ConfigPanel *B,
                          const ResultadoComparacion *res)
{
    printf("\n=== Comparacion ConfigA vs ConfigB ===\n");
    printf("%-22s %14s %14s %14s\n", "Magnitud", "ConfigA", "ConfigB", "Diferencia (A-B)");
    printf("---------------------------------------------------------------------\n");
    printf("%-22s %14.2f %14.2f %14.2f\n", "E_diaria [Wh]",
           A->E_diaria, B->E_diaria, res->dE_diaria);
    printf("%-22s %14.2f %14.2f %14.2f\n", "P_max [W]",
           A->P_max, B->P_max, res->dP_max);
    printf("%-22s %14.2f %14.2f %14.2f\n", "L_temp_total [Wh]",
           A->L_temp_total, B->L_temp_total, res->dL_temp);
    printf("%-22s %14.2f %14.2f %14.2f\n", "L_sist_total [Wh]",
           A->L_sist_total, B->L_sist_total, res->dL_sist);

    if (res->dE_diaria > 0.0)
        printf("\nConfigA genera mas energia diaria.\n");
    else if (res->dE_diaria < 0.0)
        printf("\nConfigB genera mas energia diaria.\n");
    else
        printf("\nAmbas configuraciones generan la misma energia diaria.\n");
}
