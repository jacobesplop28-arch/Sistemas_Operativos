#include "Portada.h"
#include "raylib.h"

// ---------------------------------------------------------------------------
//  Elementos de la portada
// ---------------------------------------------------------------------------

// Dibuja un Beatle en pose de caminata. 'sentido' (+1 o -1) decide que pierna va adelante.
static void DibujarBeatle(float x, float yBase, int sentido,
                          Color traje, Color pelo, Color piel,
                          bool descalzo = false, bool barba = false) {
    float paso = 8.0f * sentido;
    int xi = (int)x;
    int yi = (int)yBase;

    // Brazos (se balancean al reves que las piernas)
    DrawLineEx({x - 10, yBase - 50}, {x - 12 - paso * 0.8f, yBase - 22}, 4.0f, traje);
    DrawLineEx({x + 10, yBase - 50}, {x + 12 + paso * 0.8f, yBase - 22}, 4.0f, traje);

    // Piernas y zapatos (Paul va descalzo)
    Color zapato = descalzo ? piel : BLACK;
    DrawLineEx({x - 4, yBase - 28}, {x - 4 + paso, yBase - 3}, 5.0f, traje);
    DrawLineEx({x + 4, yBase - 28}, {x + 4 - paso, yBase - 3}, 5.0f, traje);
    DrawCircle((int)(x - 4 + paso), yi - 2, 4, zapato);
    DrawCircle((int)(x + 4 - paso), yi - 2, 4, zapato);

    // Torso, cabeza, cabello y barba
    DrawRectangle(xi - 10, yi - 58, 20, 30, traje);
    DrawCircle(xi, yi - 70, 12, piel);
    DrawRectangle(xi - 12, yi - 82, 24, 8, pelo);
    if (barba) DrawRectangle(xi - 8, yi - 64, 16, 6, pelo);
}

// Los cuatro Beatles en el orden de la caratula: John, Ringo, Paul, George.
// 'xJohn' es la posicion de John; los demas van separados 100 px.
static void DibujarGrupo(float xJohn, float yBase) {
    Color piel = Color{235, 190, 160, 255};

    Color cJohn   = RAYWHITE;                  // traje blanco
    Color cRingo  = BLACK;                     // traje negro
    Color cPaul   = Color{30, 40, 90, 255};    // traje azul oscuro
    Color cGeorge = Color{80, 110, 160, 255};  // mezclilla

    Color pJohn   = Color{90, 60, 40, 255};
    Color pOtros  = Color{60, 40, 30, 255};

    DibujarBeatle(xJohn,         yBase,  1, cJohn,   pJohn,  piel, false, true);
    DibujarBeatle(xJohn + 100.f, yBase,  1, cRingo,  pOtros, piel, false, false);
    DibujarBeatle(xJohn + 200.f, yBase, -1, cPaul,   pOtros, piel, true,  false); // Paul descalzo y a contrapaso
    DibujarBeatle(xJohn + 300.f, yBase,  1, cGeorge, pOtros, piel, false, true);
}

static void DibujarArbol(int x, int y, Color hojas) {
    DrawRectangle(x - 6, y - 60, 12, 60, BROWN);
    DrawCircle(x, y - 80, 40, hojas);
    DrawCircle(x - 28, y - 60, 28, hojas);
    DrawCircle(x + 28, y - 60, 28, hojas);
}

// El famoso Volkswagen blanco estacionado. 'y' es la altura del suelo.
static void DibujarEscarabajo(int x, int y, Color carroceria) {
    DrawRectangleRounded({(float)x, (float)y - 34, 130.0f, 28.0f}, 0.6f, 8, carroceria);
    DrawRectangleRounded({(float)x + 28, (float)y - 52, 70.0f, 28.0f}, 0.8f, 8, carroceria);
    DrawRectangleRounded({(float)x + 36, (float)y - 47, 54.0f, 17.0f}, 0.4f, 6, Color{120, 140, 150, 255});
    DrawCircle(x + 28, y - 6, 11, BLACK);
    DrawCircle(x + 102, y - 6, 11, BLACK);
    DrawCircle(x + 28, y - 6, 4, LIGHTGRAY);
    DrawCircle(x + 102, y - 6, 4, LIGHTGRAY);
}

// Calle con paso de cebra
static void DibujarCalle(Color pasto, Color acera, Color asfalto, Color rayas) {
    DrawRectangle(0, 300, 800, 300, pasto);
    DrawRectangle(0, 350, 800, 250, asfalto);
    DrawRectangle(0, 330, 800, 20, acera);
    DrawRectangle(0, 580, 800, 20, acera);
    for (int i = 50; i < 800; i += 100) {
        DrawRectangle(i, 370, 50, 200, rayas);
    }
}

// ---------------------------------------------------------------------------
//  Portada: caratula de Abbey Road (los Beatles cruzan la calle)
// ---------------------------------------------------------------------------
void mostrarPortada() {
    InitWindow(800, 600, "Simulador SO - Equipo 10");
    SetTargetFPS(60);

    while (!WindowShouldClose() && !IsKeyPressed(KEY_ENTER)) {
        BeginDrawing();

        // Cielo nublado de Londres
        DrawRectangleGradientV(0, 0, 800, 300, Color{170, 195, 215, 255}, Color{225, 235, 240, 255});

        // Arboles del fondo
        Color hojas = Color{50, 110, 55, 255};
        DibujarArbol(250, 310, hojas);
        DibujarArbol(430, 305, hojas);
        DibujarArbol(620, 310, hojas);
        DibujarArbol(760, 305, hojas);

        DibujarCalle(Color{60, 120, 60, 255}, LIGHTGRAY, DARKGRAY, RAYWHITE);
        DibujarEscarabajo(30, 352, RAYWHITE);

        DibujarGrupo(250.0f, 450);

        // Titulo
        DrawText("SIMULADOR DE MEMORIA Y ROUND ROBIN", 42, 42, 30, BLACK);
        DrawText("EQUIPO 10", 42, 82, 20, BLACK);
        DrawText("SIMULADOR DE MEMORIA Y ROUND ROBIN", 40, 40, 30, RAYWHITE);
        DrawText("EQUIPO 10", 40, 80, 20, RAYWHITE);
        DrawText("Inspirado en Abbey Road - The Beatles, 1969", 40, 112, 16, DARKGRAY);

        // Mensaje sobre la acera inferior
        const char* msg = "Presiona ENTER para comenzar";
        DrawText(msg, (800 - MeasureText(msg, 20)) / 2, 581, 20, BLACK);

        EndDrawing();
    }
    CloseWindow();
}
