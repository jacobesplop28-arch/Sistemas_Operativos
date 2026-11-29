#include "PantallaCaca.h"
#include <caca.h>
#include <vector>
#include <string>

// Utilidad interna: dibuja un vector de lineas centrado en el lienzo
static void dibujarCentrado(caca_canvas_t* cv, const std::vector<std::string>& lineas) {
    int anchoLienzo = caca_get_canvas_width(cv);
    int altoLienzo  = caca_get_canvas_height(cv);

    int anchoMax = 0;
    for (const auto& l : lineas) {
        int w = caca_utf8_to_utf32(l.c_str(), nullptr);
        if (w > anchoMax) anchoMax = w;
    }

    int altoArte = static_cast<int>(lineas.size());
    int x0 = (anchoLienzo - anchoMax) / 2;
    int y0 = (altoLienzo - altoArte) / 2;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;

    for (int i = 0; i < altoArte; ++i) {
        caca_put_str(cv, x0, y0 + i, lineas[i].c_str());
    }
}

// Utilidad interna: espera hasta que se presione ESPACIO
static void esperarEspacio(caca_display_t* dp, caca_canvas_t* cv) {
    int ancho = caca_get_canvas_width(cv);
    int alto  = caca_get_canvas_height(cv);
    const char* msg = "Presione ESPACIO para continuar...";
    int x = (ancho - static_cast<int>(caca_utf8_to_utf32(msg, nullptr))) / 2;
    if (x < 0) x = 0;
    caca_put_str(cv, x, alto - 2, msg);
    caca_refresh_display(dp);

    caca_event_t ev;
    while (true) {
        if (caca_get_event(dp, CACA_EVENT_KEY_PRESS, &ev, -1)) {
            int tecla = caca_get_event_key_ch(&ev);
            if (tecla == ' ' || tecla == CACA_KEY_RETURN) break;
        }
    }
}

void PantallaCaca::mostrarBienvenida() {
    caca_display_t* dp = caca_create_display(nullptr);
    if (!dp) return;
    caca_canvas_t* cv = caca_get_canvas(dp);

    caca_set_color_ansi(cv, CACA_LIGHTGREEN, CACA_BLACK);
    caca_clear_canvas(cv);

    std::vector<std::string> arte = {
        "               .-''''''''''-.               ",
        "             .'              '.             ",
        "            /     _.-''-._     \\            ",
        "           /     /        \\    \\           ",
        "          /     |    .-.   |     \\          ",
        "         /      |   (   )  |      \\         ",
        "        |       |    '-'   |       |        ",
        "        |        \\        /        |        ",
        "         \\        '-....-'        /         ",
        "          \\                      /          ",
        "           '.                  .'           ",
        "             '-.___________.-'             ",
        "                    |  |                    ",
        "            .-------'  '-------.            ",
        "           /                    \\           ",
        "          /      Proyecto        \\          ",
        "         /________________________\\         ",
        "         |  (O)    [|]    (O)     |         ",
        "         |________________________|         ",
        "",
        "       S I M U L A D O R   S . O .          ",
        "              Equipo 10                     "
    };
    dibujarCentrado(cv, arte);
    esperarEspacio(dp, cv);

    caca_free_display(dp);
}

void PantallaCaca::mostrarDespedida() {
    caca_display_t* dp = caca_create_display(nullptr);
    if (!dp) return;
    caca_canvas_t* cv = caca_get_canvas(dp);

    caca_set_color_ansi(cv, CACA_LIGHTCYAN, CACA_BLACK);
    caca_clear_canvas(cv);

    std::vector<std::string> arte = {
        "               .-''''''''''-.               ",
        "             .'              '.             ",
        "            /                  \\            ",
        "           /                    \\          ",
        "          /                      \\         ",
        "         /                        \\        ",
        "        |       Fin de la          |        ",
        "        |       simulacion         |        ",
        "         \\                        /         ",
        "          \\                      /          ",
        "           '.                  .'           ",
        "             '-.___________.-'             ",
        "                    |  |                    ",
        "            .-------'  '-------.            ",
        "           /                    \\           ",
        "          /      Gracias :3      \\          ",
        "         /________________________\\         ",
        "         |  (O)    [X]    (O)     |         ",
        "         |________________________|         ",
        "",
        "           ¡Vuelve pronto!                  "
    };
    dibujarCentrado(cv, arte);
    esperarEspacio(dp, cv);

    caca_free_display(dp);
}