#include <math.h>
#include "modelo_potencia.h"

int calcular_potencia(const DatosClima *datos, ConfigPanel *cfg)
{
    int i;
    double f_temp;
    double coef; /* |gamma%| / 100 */

    if (datos->n < 1 || !cfg->configurada)
        return 0;

    coef = fabs(cfg->gamma_porc) / 100.0;

    cfg->P_max = 0.0;

    for (i = 0; i < datos->n; i++) {
        if (datos->G[i] <= 0.0) {
            /* Regimen nocturno */
            cfg->P_ideal[i] = 0.0;
            cfg->P_neta[i] = 0.0;
            cfg->L_temp[i] = 0.0;
            cfg->L_sist[i] = 0.0;
        } else {
            cfg->P_ideal[i] = cfg->N * cfg->P_nom * (datos->G[i] / G_STC);

            f_temp = fmin(1.0, fmax(0.0, 1.0 - coef * (datos->T[i] - T_STC)));

            cfg->P_neta[i] = cfg->P_ideal[i] * f_temp * cfg->eta_sist;
            cfg->L_temp[i] = cfg->P_ideal[i] * (1.0 - f_temp);
            cfg->L_sist[i] = cfg->P_ideal[i] * f_temp * (1.0 - cfg->eta_sist);
        }

        if (cfg->P_neta[i] > cfg->P_max)
            cfg->P_max = cfg->P_neta[i];
    }

    return 1;
}
