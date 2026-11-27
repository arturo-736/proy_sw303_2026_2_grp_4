#include "integracion_energia.h"

/* Integra y[] sobre el tiempo con la regla del trapecio (resultado en Wh).
 * Si n = 1 usa dt = 1 h. */
static double trapecio(const double *y, const double *hora, int n)
{
    double suma = 0.0;
    int i;

    if (n == 1)
        return y[0] * 1.0;

    for (i = 1; i < n; i++)
        suma += ((y[i - 1] + y[i]) / 2.0) * (hora[i] - hora[i - 1]);
    return suma;
}

int integrar_energia(const DatosClima *datos, ConfigPanel *cfg)
{
    int i;

    if (datos->n < 1)
        return 0;

    cfg->E_acum[0] = (datos->n == 1) ? cfg->P_neta[0] * 1.0 : 0.0;
    for (i = 1; i < datos->n; i++) {
        cfg->E_acum[i] = cfg->E_acum[i - 1]
                       + ((cfg->P_neta[i - 1] + cfg->P_neta[i]) / 2.0)
                         * (datos->hora[i] - datos->hora[i - 1]);
    }

    cfg->E_diaria = cfg->E_acum[datos->n - 1];
    cfg->L_temp_total = trapecio(cfg->L_temp, datos->hora, datos->n);
    cfg->L_sist_total = trapecio(cfg->L_sist, datos->hora, datos->n);
    cfg->calculada = 1;
    return 1;
}
