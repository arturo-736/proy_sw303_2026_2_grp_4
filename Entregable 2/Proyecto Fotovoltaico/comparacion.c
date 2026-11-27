#include "comparacion.h"

int comparar_configuraciones(const ConfigPanel *A, const ConfigPanel *B,
                             ResultadoComparacion *res)
{
    if (!A->calculada || !B->calculada)
        return 0;

    res->dE_diaria = A->E_diaria - B->E_diaria;
    res->dP_max = A->P_max - B->P_max;
    res->dL_temp = A->L_temp_total - B->L_temp_total;
    res->dL_sist = A->L_sist_total - B->L_sist_total;
    return 1;
}
