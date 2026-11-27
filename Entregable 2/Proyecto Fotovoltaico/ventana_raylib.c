#include <stdio.h>
#include <math.h>
#include "raylib.h"
#include "ventana_raylib.h"

#define ANCHO_VENTANA 1000
#define ALTO_VENTANA  620
#define PX0 70      /* borde izquierdo de la grafica */
#define PX1 690     /* borde derecho de la grafica   */
#define PY0 60      /* borde superior                */
#define PY1 520     /* eje horizontal                */
#define PANEL_X 725

static const Color COLOR_A = { 0, 121, 241, 255 };   /* azul */
static const Color COLOR_B = { 230, 126, 34, 255 };  /* naranja */

typedef struct {
    double hmin, hmax;  /* rango horario */
    double pmax;        /* maximo de potencia neta (escala Y) */
    double gmax;        /* maximo de irradiancia (barras) */
} Escala;

static int x_de_hora(double h, const Escala *e)
{
    return PX0 + (int)((h - e->hmin) / (e->hmax - e->hmin) * (PX1 - PX0) + 0.5);
}

static int y_de_valor(double v, double vmax)
{
    return PY1 - (int)(v / vmax * (PY1 - PY0) + 0.5);
}

static Escala calcular_escala(const DatosClima *datos, const ConfigPanel *A, const ConfigPanel *B)
{
    Escala e;
    int i;

    e.hmin = datos->hora[0];
    e.hmax = datos->hora[datos->n - 1];
    if (e.hmax - e.hmin < 1e-9)
        e.hmax = e.hmin + 1.0;

    e.pmax = 0.0;
    e.gmax = 0.0;
    for (i = 0; i < datos->n; i++) {
        if (A && A->P_neta[i] > e.pmax) e.pmax = A->P_neta[i];
        if (B && B->P_neta[i] > e.pmax) e.pmax = B->P_neta[i];
        if (datos->G[i] > e.gmax) e.gmax = datos->G[i];
    }
    if (e.pmax <= 0.0) e.pmax = 1.0;
    if (e.gmax <= 0.0) e.gmax = 1.0;
    return e;
}

static void dibujar_ejes(const Escala *e)
{
    char buf[64];
    int i;

    DrawLine(PX0, PY1, PX1, PY1, DARKGRAY);
    DrawLine(PX0, PY0, PX0, PY1, DARKGRAY);

    /* Escala vertical de potencia: 0, mitad y maximo */
    for (i = 0; i <= 2; i++) {
        double v = e->pmax * i / 2.0;
        int y = y_de_valor(v, e->pmax);
        snprintf(buf, sizeof(buf), "%.0f W", v);
        DrawText(buf, 8, y - 8, 16, DARKGRAY);
        DrawLine(PX0 - 4, y, PX0, y, DARKGRAY);
    }

    DrawText("Hora (h)", (PX0 + PX1) / 2 - 30, PY1 + 30, 16, DARKGRAY);
}

static void dibujar_series(const DatosClima *datos, const ConfigPanel *cfg,
                           const Escala *e, Color color)
{
    int i;
    Vector2 prev = { 0 }, actual;

    for (i = 0; i < datos->n; i++) {
        actual.x = (float)x_de_hora(datos->hora[i], e);
        actual.y = (float)y_de_valor(cfg->P_neta[i], e->pmax);
        if (i > 0)
            DrawLineEx(prev, actual, 2.5f, color);
        DrawCircleV(actual, 3.5f, color);
        prev = actual;
    }
}

static void dibujar_irradiancia(const DatosClima *datos, const Escala *e)
{
    int i;
    int ancho = (PX1 - PX0) / (datos->n > 0 ? datos->n : 1);
    if (ancho < 4) ancho = 4;
    ancho = ancho * 6 / 10;

    for (i = 0; i < datos->n; i++) {
        int x = x_de_hora(datos->hora[i], e);
        int alto = (int)(datos->G[i] / e->gmax * (PY1 - PY0) + 0.5);
        DrawRectangle(x - ancho / 2, PY1 - alto, ancho, alto, LIGHTGRAY);
    }
}

static void dibujar_etiquetas_horas(const DatosClima *datos, const Escala *e)
{
    char buf[16];
    int i, paso = datos->n > 13 ? 2 : 1;

    for (i = 0; i < datos->n; i += paso) {
        int x = x_de_hora(datos->hora[i], e);
        snprintf(buf, sizeof(buf), "%.0f", datos->hora[i]);
        DrawText(buf, x - 6, PY1 + 6, 14, DARKGRAY);
    }
}

static void dibujar_leyenda(void)
{
    DrawRectangle(PX0, 18, 14, 14, LIGHTGRAY);
    DrawText("Irradiancia G", PX0 + 20, 16, 16, DARKGRAY);
    DrawRectangle(PX0 + 170, 18, 14, 14, COLOR_A);
    DrawText("Pneta ConfigA", PX0 + 190, 16, 16, DARKGRAY);
    DrawRectangle(PX0 + 340, 18, 14, 14, COLOR_B);
    DrawText("Pneta ConfigB", PX0 + 360, 16, 16, DARKGRAY);
}

static void dibujar_panel_config(const ConfigPanel *cfg, const char *nombre, Color color, int y)
{
    char buf[128];

    DrawRectangle(PANEL_X, y, 12, 12, color);
    snprintf(buf, sizeof(buf), "%s", nombre);
    DrawText(buf, PANEL_X + 20, y - 2, 18, color);
    snprintf(buf, sizeof(buf), "E diaria  %.3f kWh", cfg->E_diaria / 1000.0);
    DrawText(buf, PANEL_X + 10, y + 24, 16, DARKGRAY);
    snprintf(buf, sizeof(buf), "P max     %.1f W", cfg->P_max);
    DrawText(buf, PANEL_X + 10, y + 44, 16, DARKGRAY);
    snprintf(buf, sizeof(buf), "Ltemp     %.1f Wh", cfg->L_temp_total);
    DrawText(buf, PANEL_X + 10, y + 64, 16, DARKGRAY);
    snprintf(buf, sizeof(buf), "Lsist     %.1f Wh", cfg->L_sist_total);
    DrawText(buf, PANEL_X + 10, y + 84, 16, DARKGRAY);
}

static void dibujar_comparacion(const ConfigPanel *A, const ConfigPanel *B, int y)
{
    char buf[128];

    DrawText("Diferencia A - B", PANEL_X, y, 18, BLACK);
    snprintf(buf, sizeof(buf), "dE      %.3f kWh", (A->E_diaria - B->E_diaria) / 1000.0);
    DrawText(buf, PANEL_X + 10, y + 26, 16, DARKGRAY);
    snprintf(buf, sizeof(buf), "dPmax   %.1f W", A->P_max - B->P_max);
    DrawText(buf, PANEL_X + 10, y + 46, 16, DARKGRAY);
}

static void dibujar_cursor(const DatosClima *datos, const ConfigPanel *A,
                           const ConfigPanel *B, const Escala *e)
{
    Vector2 raton = GetMousePosition();
    char buf[160];
    int i, mejor = -1, x, y;
    double dist, mejor_dist = 1e30;

    if (raton.x < PX0 || raton.x > PX1 || raton.y < PY0 || raton.y > PY1)
        return;

    for (i = 0; i < datos->n; i++) {
        dist = fabs(raton.x - x_de_hora(datos->hora[i], e));
        if (dist < mejor_dist) { mejor_dist = dist; mejor = i; }
    }
    if (mejor < 0)
        return;

    x = x_de_hora(datos->hora[mejor], e);
    DrawLine(x, PY0, x, PY1, GRAY);

    snprintf(buf, sizeof(buf), "h = %.2f | G = %.0f W/m2", datos->hora[mejor], datos->G[mejor]);
    y = (int)raton.y - 60;
    if (y < PY0) y = PY0;
    DrawRectangle(x + 8, y, 300, 60, Fade(WHITE, 0.9f));
    DrawText(buf, x + 14, y + 6, 14, BLACK);
    if (A) {
        snprintf(buf, sizeof(buf), "A: Pneta = %.1f W", A->P_neta[mejor]);
        DrawText(buf, x + 14, y + 26, 14, COLOR_A);
    }
    if (B) {
        snprintf(buf, sizeof(buf), "B: Pneta = %.1f W", B->P_neta[mejor]);
        DrawText(buf, x + 14, y + 42, 14, COLOR_B);
    }
}

void mostrar_ventana(const DatosClima *datos, const ConfigPanel *A, const ConfigPanel *B)
{
    Escala e;

    if (datos->n < 1 || (A == NULL && B == NULL))
        return;

    e = calcular_escala(datos, A, B);

    SetExitKey(KEY_NULL);  /* ESC lo manejamos aqui para volver al menu */
    InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "Evaluador de Rendimiento Fotovoltaico");
    SetTargetFPS(60);

    while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE)) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        dibujar_leyenda();
        dibujar_irradiancia(datos, &e);
        dibujar_ejes(&e);
        dibujar_etiquetas_horas(datos, &e);
        if (A) dibujar_series(datos, A, &e, COLOR_A);
        if (B) dibujar_series(datos, B, &e, COLOR_B);
        dibujar_cursor(datos, A, B, &e);

        if (A) dibujar_panel_config(A, "ConfigA", COLOR_A, 70);
        if (B) dibujar_panel_config(B, "ConfigB", COLOR_B, 220);
        if (A && B) dibujar_comparacion(A, B, 370);

        DrawText("ESC: volver al menu   |   Pase el cursor sobre la grafica para ver valores",
                 PX0, ALTO_VENTANA - 26, 14, GRAY);

        EndDrawing();
    }

    CloseWindow();
}
