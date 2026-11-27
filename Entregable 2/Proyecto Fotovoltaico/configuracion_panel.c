#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "configuracion_panel.h"

void inicializar_config(ConfigPanel *cfg)
{
    memset(cfg, 0, sizeof(*cfg));
}

void invalidar_resultados(ConfigPanel *cfg)
{
    cfg->calculada = 0;
}

int configurar_panel(ConfigPanel *cfg, double P_nom, int N,
                     double gamma_porc, double eta_sist)
{
    if (!(P_nom > 0.0)) {
        printf("Error: la potencia nominal debe ser > 0 W.\n");
        return 0;
    }
    if (N < 1) {
        printf("Error: la cantidad de paneles debe ser un entero >= 1.\n");
        return 0;
    }
    if (fabs(gamma_porc) > 5.0) {
        printf("Error: el coeficiente termico debe cumplir |gamma| <= 5.0 %%/C.\n");
        return 0;
    }
    if (!(eta_sist > 0.0 && eta_sist <= 1.0)) {
        printf("Error: la eficiencia global debe cumplir 0 < eta <= 1.\n");
        return 0;
    }

    cfg->P_nom = P_nom;
    cfg->N = N;
    cfg->gamma_porc = gamma_porc;
    cfg->eta_sist = eta_sist;
    cfg->configurada = 1;
    cfg->calculada = 0; /* los parametros cambiaron: hay que recalcular */
    return 1;
}

/* Lee un numero real de stdin; devuelve 1 si fue valido. */
static int leer_real(const char *msg, double *valor)
{
    char buf[64];
    char *fin;

    printf("%s", msg);
    if (fgets(buf, sizeof(buf), stdin) == NULL)
        return 0;
    *valor = strtod(buf, &fin);
    if (fin == buf)
        return 0;
    while (*fin == ' ' || *fin == '\t' || *fin == '\r' || *fin == '\n')
        fin++;
    return *fin == '\0';
}

/* Lee un entero de stdin; devuelve 1 si fue valido. */
static int leer_entero(const char *msg, int *valor)
{
    char buf[64];
    char *fin;
    long v;

    printf("%s", msg);
    if (fgets(buf, sizeof(buf), stdin) == NULL)
        return 0;
    v = strtol(buf, &fin, 10);
    if (fin == buf)
        return 0;
    while (*fin == ' ' || *fin == '\t' || *fin == '\r' || *fin == '\n')
        fin++;
    if (*fin != '\0' || v > 1000000L || v < -1000000L)
        return 0;
    *valor = (int)v;
    return 1;
}

void ingresar_config_interactivo(ConfigPanel *cfg, const char *nombre)
{
    double P_nom = 0.0, gamma = 0.0, eta = 0.0;
    int N = 0;
    int ok = 0;

    printf("\n--- Configuracion %s ---\n", nombre);

    while (!ok) {
        while (!leer_real("Potencia nominal por panel Pnom [W] (> 0): ", &P_nom) || !(P_nom > 0.0))
            printf("Valor invalido. Ingrese un numero > 0.\n");

        while (!leer_entero("Cantidad de paneles N (entero >= 1): ", &N) || N < 1)
            printf("Valor invalido. Ingrese un entero >= 1.\n");

        while (!leer_real("Coeficiente termico gamma [%/C] (|gamma| <= 5, ej. -0.4): ", &gamma)
               || fabs(gamma) > 5.0)
            printf("Valor invalido. Ingrese un numero con |gamma| <= 5.\n");

        while (!leer_real("Eficiencia global del sistema eta (0 < eta <= 1): ", &eta)
               || !(eta > 0.0 && eta <= 1.0))
            printf("Valor invalido. Ingrese un numero en (0, 1].\n");

        ok = configurar_panel(cfg, P_nom, N, gamma, eta);
    }

    printf("Configuracion %s guardada: Pnom=%.2f W, N=%d, gamma=%.3f %%/C, eta=%.3f\n",
           nombre, cfg->P_nom, cfg->N, cfg->gamma_porc, cfg->eta_sist);
}
