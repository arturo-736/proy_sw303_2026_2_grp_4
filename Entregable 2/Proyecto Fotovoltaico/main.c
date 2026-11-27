#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lector_datos.h"
#include "configuracion_panel.h"
#include "modelo_potencia.h"
#include "integracion_energia.h"
#include "comparacion.h"
#include "reportes.h"
#ifdef USAR_RAYLIB
#include "ventana_raylib.h"
#endif

/* Lee una linea de stdin sin el salto final; devuelve 0 en EOF. */
static int leer_linea(const char *msg, char *buf, int tam)
{
    printf("%s", msg);
    if (fgets(buf, tam, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* Pide la ruta de un CSV de salida (con valor por defecto) y exporta. */
static void exportar_con_ruta(const DatosClima *datos, const ConfigPanel *cfg,
                              const char *defecto)
{
    char ruta[200];
    char msg[260];

    snprintf(msg, sizeof(msg), "Archivo CSV de salida [%s]: ", defecto);
    if (!leer_linea(msg, ruta, sizeof(ruta)) || ruta[0] == '\0')
        strcpy(ruta, defecto);

    if (exportar_csv(ruta, datos, cfg))
        printf("Resultados exportados a '%s'.\n", ruta);
}

/* Ejecuta potencia + energia sobre una configuracion. */
static int estimar(const DatosClima *datos, ConfigPanel *cfg)
{
    if (!calcular_potencia(datos, cfg))
        return 0;
    return integrar_energia(datos, cfg);
}

/* CU-05: reportes de una configuracion. */
static void generar_reportes(const DatosClima *datos, const ConfigPanel *cfg,
                             const char *nombre, const char *csv_defecto)
{
    imprimir_resumen(cfg, nombre);
    graficar_series(datos, cfg);
    exportar_con_ruta(datos, cfg, csv_defecto);
}

/* CU-03: estimar generacion de una configuracion. */
static void caso_estimar(const DatosClima *datos, ConfigPanel *A, ConfigPanel *B)
{
    char op[16];
    ConfigPanel *cfg;
    const char *nombre;
    const char *csv;

    if (datos->n < 1) {
        printf("Primero cargue un archivo de datos valido (opcion 1).\n");
        return;
    }
    if (!A->configurada && !B->configurada) {
        printf("Primero configure al menos una instalacion (opcion 2 o 3).\n");
        return;
    }

    if (A->configurada && B->configurada) {
        if (!leer_linea("Configuracion a evaluar (A/B): ", op, sizeof(op)))
            return;
        if (op[0] == 'b' || op[0] == 'B') {
            cfg = B; nombre = "ConfigB"; csv = "resultados_B.csv";
        } else {
            cfg = A; nombre = "ConfigA"; csv = "resultados_A.csv";
        }
    } else if (A->configurada) {
        cfg = A; nombre = "ConfigA"; csv = "resultados_A.csv";
    } else {
        cfg = B; nombre = "ConfigB"; csv = "resultados_B.csv";
    }

    if (!estimar(datos, cfg)) {
        printf("No se pudo realizar la estimacion.\n");
        return;
    }
    generar_reportes(datos, cfg, nombre, csv);
}

/* CU-04: comparar escenarios. */
static void caso_comparar(const DatosClima *datos, ConfigPanel *A, ConfigPanel *B)
{
    ResultadoComparacion res;

    if (datos->n < 1) {
        printf("Primero cargue un archivo de datos valido (opcion 1).\n");
        return;
    }
    if (!A->configurada || !B->configurada) {
        printf("Para comparar debe configurar ConfigA y ConfigB (opciones 2 y 3).\n");
        return;
    }

    if (!estimar(datos, A) || !estimar(datos, B) ||
        !comparar_configuraciones(A, B, &res)) {
        printf("No se pudo realizar la comparacion.\n");
        return;
    }

    imprimir_resumen(A, "ConfigA");
    imprimir_resumen(B, "ConfigB");
    imprimir_comparacion(A, B, &res);

    printf("\n-- Grafico ConfigA --");
    graficar_series(datos, A);
    exportar_con_ruta(datos, A, "resultados_A.csv");

    printf("\n-- Grafico ConfigB --");
    graficar_series(datos, B);
    exportar_con_ruta(datos, B, "resultados_B.csv");
}

#ifdef USAR_RAYLIB
/* Ventana raylib: calcula las configuraciones definidas y las muestra interactivas. */
static void caso_ventana(const DatosClima *datos, ConfigPanel *A, ConfigPanel *B)
{
    const ConfigPanel *a = NULL, *b = NULL;

    if (datos->n < 1) {
        printf("Primero cargue un archivo de datos valido (opcion 1).\n");
        return;
    }
    if (!A->configurada && !B->configurada) {
        printf("Primero configure al menos una instalacion (opcion 2 o 3).\n");
        return;
    }
    if (A->configurada) {
        if (!estimar(datos, A)) { printf("No se pudo estimar ConfigA.\n"); return; }
        a = A;
    }
    if (B->configurada) {
        if (!estimar(datos, B)) { printf("No se pudo estimar ConfigB.\n"); return; }
        b = B;
    }
    mostrar_ventana(datos, a, b);
}
#endif

static void mostrar_menu(const DatosClima *datos, const ConfigPanel *A, const ConfigPanel *B)
{
    printf("\n========================================\n");
    printf("  Evaluador de Rendimiento Fotovoltaico\n");
    printf("========================================\n");
    printf("Datos cargados: %d registros | ConfigA: %s | ConfigB: %s\n",
           datos->n, A->configurada ? "si" : "no", B->configurada ? "si" : "no");
    printf("1. Cargar mediciones (CSV)\n");
    printf("2. Configurar instalacion A\n");
    printf("3. Configurar instalacion B\n");
    printf("4. Estimar generacion (una configuracion)\n");
    printf("5. Comparar escenarios (A vs B)\n");
#ifdef USAR_RAYLIB
    printf("6. Abrir ventana grafica interactiva (raylib)\n");
#endif
    printf("0. Salir\n");
}

int main(void)
{
    static DatosClima datos;
    static ConfigPanel A, B;
    char entrada[200];
    int opcion;

    datos.n = 0;
    inicializar_config(&A);
    inicializar_config(&B);

    for (;;) {
        mostrar_menu(&datos, &A, &B);
        if (!leer_linea("Opcion: ", entrada, sizeof(entrada)))
            break;
        opcion = atoi(entrada);

        switch (opcion) {
        case 1:
            if (!leer_linea("Ruta del archivo CSV [datos_ejemplo.csv]: ", entrada, sizeof(entrada)))
                return 0;
            if (entrada[0] == '\0')
                strcpy(entrada, "datos_ejemplo.csv");
            if (cargar_datos(entrada, &datos)) {
                printf("Se cargaron %d registros.\n", datos.n);
                invalidar_resultados(&A);
                invalidar_resultados(&B);
            }
            break;
        case 2:
            ingresar_config_interactivo(&A, "A");
            break;
        case 3:
            ingresar_config_interactivo(&B, "B");
            break;
        case 4:
            caso_estimar(&datos, &A, &B);
            break;
        case 5:
            caso_comparar(&datos, &A, &B);
            break;
#ifdef USAR_RAYLIB
        case 6:
            caso_ventana(&datos, &A, &B);
            break;
#endif
        case 0:
            printf("Hasta luego.\n");
            return 0;
        default:
            printf("Opcion invalida.\n");
        }
    }

    return 0;
}
