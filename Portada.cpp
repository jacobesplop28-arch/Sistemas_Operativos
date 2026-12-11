#include "Portada.h"
#include "raylib.h"

<<<<<<< HEAD
=======
// ---------------------------------------------------------------------------
//  Elementos compartidos entre la portada y la pantalla de salida
// ---------------------------------------------------------------------------

// Dibuja un Beatle en pose de caminata. 'sentido' (+1 o -1) decide que pierna va adelante.
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
static void DibujarBeatle(float x, float yBase, int sentido,
                          Color traje, Color pelo, Color piel,
                          bool descalzo = false, bool barba = false) {
    float paso = 8.0f * sentido;
    int xi = (int)x;
    int yi = (int)yBase;
<<<<<<< HEAD
    DrawLineEx({x - 10, yBase - 50}, {x - 12 - paso * 0.8f, yBase - 22}, 4.0f, traje);
    DrawLineEx({x + 10, yBase - 50}, {x + 12 + paso * 0.8f, yBase - 22}, 4.0f, traje);
=======

    // Brazos (se balancean al reves que las piernas)
    DrawLineEx({x - 10, yBase - 50}, {x - 12 - paso * 0.8f, yBase - 22}, 4.0f, traje);
    DrawLineEx({x + 10, yBase - 50}, {x + 12 + paso * 0.8f, yBase - 22}, 4.0f, traje);

    // Piernas y zapatos (Paul va descalzo)
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
    Color zapato = descalzo ? piel : BLACK;
    DrawLineEx({x - 4, yBase - 28}, {x - 4 + paso, yBase - 3}, 5.0f, traje);
    DrawLineEx({x + 4, yBase - 28}, {x + 4 - paso, yBase - 3}, 5.0f, traje);
    DrawCircle((int)(x - 4 + paso), yi - 2, 4, zapato);
    DrawCircle((int)(x + 4 - paso), yi - 2, 4, zapato);
<<<<<<< HEAD
=======

    // Torso, cabeza, cabello y barba
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
    DrawRectangle(xi - 10, yi - 58, 20, 30, traje);
    DrawCircle(xi, yi - 70, 12, piel);
    DrawRectangle(xi - 12, yi - 82, 24, 8, pelo);
    if (barba) DrawRectangle(xi - 8, yi - 64, 16, 6, pelo);
}

<<<<<<< HEAD
static void DibujarGrupo(float xJohn, float yBase, bool silueta) {
    Color piel = silueta ? BLACK : Color{235, 190, 160, 255};
    Color cJohn = silueta ? BLACK : RAYWHITE;
    Color cRingo = BLACK;
    Color cPaul = silueta ? BLACK : Color{30, 40, 90, 255};
    Color cGeorge = silueta ? BLACK : Color{80, 110, 160, 255};
    Color pJohn = silueta ? BLACK : Color{90, 60, 40, 255};
    Color pOtros = silueta ? BLACK : Color{60, 40, 30, 255};
    DibujarBeatle(xJohn, yBase, 1, cJohn, pJohn, piel, false, true);
    DibujarBeatle(xJohn + 100.f, yBase, 1, cRingo, pOtros, piel, false, false);
    DibujarBeatle(xJohn + 200.f, yBase, -1, cPaul, pOtros, piel, true, false);
    DibujarBeatle(xJohn + 300.f, yBase, 1, cGeorge, pOtros, piel, false, true);
=======
// Los cuatro Beatles en el orden de la caratula: John, Ringo, Paul, George.
// 'xJohn' es la posicion de John; los demas van separados 100 px.
static void DibujarGrupo(float xJohn, float yBase, bool silueta) {
    Color piel = silueta ? BLACK : Color{235, 190, 160, 255};

    Color cJohn   = silueta ? BLACK : RAYWHITE;                 // traje blanco
    Color cRingo  = BLACK;                                       // traje negro
    Color cPaul   = silueta ? BLACK : Color{30, 40, 90, 255};    // traje azul oscuro
    Color cGeorge = silueta ? BLACK : Color{80, 110, 160, 255};  // mezclilla

    Color pJohn   = silueta ? BLACK : Color{90, 60, 40, 255};
    Color pOtros  = silueta ? BLACK : Color{60, 40, 30, 255};

    DibujarBeatle(xJohn,         yBase,  1, cJohn,   pJohn,  piel, false, true);
    DibujarBeatle(xJohn + 100.f, yBase,  1, cRingo,  pOtros, piel, false, false);
    DibujarBeatle(xJohn + 200.f, yBase, -1, cPaul,   pOtros, piel, true,  false); // Paul descalzo y a contrapaso
    DibujarBeatle(xJohn + 300.f, yBase,  1, cGeorge, pOtros, piel, false, true);
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
}

static void DibujarArbol(int x, int y, Color hojas) {
    DrawRectangle(x - 6, y - 60, 12, 60, BROWN);
    DrawCircle(x, y - 80, 40, hojas);
    DrawCircle(x - 28, y - 60, 28, hojas);
    DrawCircle(x + 28, y - 60, 28, hojas);
}

<<<<<<< HEAD
=======
// El famoso Volkswagen blanco estacionado. 'y' es la altura del suelo.
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
static void DibujarEscarabajo(int x, int y, Color carroceria) {
    DrawRectangleRounded({(float)x, (float)y - 34, 130.0f, 28.0f}, 0.6f, 8, carroceria);
    DrawRectangleRounded({(float)x + 28, (float)y - 52, 70.0f, 28.0f}, 0.8f, 8, carroceria);
    DrawRectangleRounded({(float)x + 36, (float)y - 47, 54.0f, 17.0f}, 0.4f, 6, Color{120, 140, 150, 255});
    DrawCircle(x + 28, y - 6, 11, BLACK);
    DrawCircle(x + 102, y - 6, 11, BLACK);
    DrawCircle(x + 28, y - 6, 4, LIGHTGRAY);
    DrawCircle(x + 102, y - 6, 4, LIGHTGRAY);
}

<<<<<<< HEAD
=======
// Calle con paso de cebra
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
static void DibujarCalle(Color pasto, Color acera, Color asfalto, Color rayas) {
    DrawRectangle(0, 300, 800, 300, pasto);
    DrawRectangle(0, 350, 800, 250, asfalto);
    DrawRectangle(0, 330, 800, 20, acera);
    DrawRectangle(0, 580, 800, 20, acera);
    for (int i = 50; i < 800; i += 100) {
        DrawRectangle(i, 370, 50, 200, rayas);
    }
}

<<<<<<< HEAD
=======
// Texto centrado con sombra
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
static void TextoCentrado(const char* texto, int y, int tam, Color color, Color sombra) {
    int x = (800 - MeasureText(texto, tam)) / 2;
    DrawText(texto, x + 2, y + 2, tam, sombra);
    DrawText(texto, x, y, tam, color);
}

<<<<<<< HEAD
void mostrarPortada() {
    InitWindow(800, 600, "Simulador SO - Equipo 10");
    SetTargetFPS(60);
    while (!WindowShouldClose() && !IsKeyPressed(KEY_ENTER)) {
        BeginDrawing();
        DrawRectangleGradientV(0, 0, 800, 300, Color{170, 195, 215, 255}, Color{225, 235, 240, 255});
=======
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
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
        Color hojas = Color{50, 110, 55, 255};
        DibujarArbol(250, 310, hojas);
        DibujarArbol(430, 305, hojas);
        DibujarArbol(620, 310, hojas);
        DibujarArbol(760, 305, hojas);
<<<<<<< HEAD
        DibujarCalle(Color{60, 120, 60, 255}, LIGHTGRAY, DARKGRAY, RAYWHITE);
        DibujarEscarabajo(30, 352, RAYWHITE);
        DibujarGrupo(250.0f, 450, false);
=======

        DibujarCalle(Color{60, 120, 60, 255}, LIGHTGRAY, DARKGRAY, RAYWHITE);
        DibujarEscarabajo(30, 352, RAYWHITE);

        DibujarGrupo(250.0f, 450, false);

        // Titulo
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
        DrawText("SIMULADOR DE MEMORIA Y ROUND ROBIN", 42, 42, 30, BLACK);
        DrawText("EQUIPO 10", 42, 82, 20, BLACK);
        DrawText("SIMULADOR DE MEMORIA Y ROUND ROBIN", 40, 40, 30, RAYWHITE);
        DrawText("EQUIPO 10", 40, 80, 20, RAYWHITE);
        DrawText("Inspirado en Abbey Road - The Beatles, 1969", 40, 112, 16, DARKGRAY);
<<<<<<< HEAD
        const char* msg = "Presiona ENTER para comenzar";
        DrawText(msg, (800 - MeasureText(msg, 20)) / 2, 581, 20, BLACK);
=======

        // Mensaje sobre la acera inferior
        const char* msg = "Presiona ENTER para comenzar";
        DrawText(msg, (800 - MeasureText(msg, 20)) / 2, 581, 20, BLACK);

>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
        EndDrawing();
    }
    CloseWindow();
}

<<<<<<< HEAD
void mostrarSalida() {
    InitWindow(800, 600, "Simulador SO - Equipo 10");
    SetTargetFPS(60);
    while (!WindowShouldClose() && !IsKeyPressed(KEY_ENTER)) {
        BeginDrawing();
        DrawRectangleGradientV(0, 0, 800, 300, Color{20, 24, 52, 255}, Color{245, 150, 90, 255});
=======
// ---------------------------------------------------------------------------
//  Pantalla de salida: atardecer, los Beatles en silueta y "THE END"
//  (el titulo de la ultima cancion del album)
// ---------------------------------------------------------------------------
void mostrarSalida() {
    InitWindow(800, 600, "Simulador SO - Equipo 10");
    SetTargetFPS(60);

    while (!WindowShouldClose() && !IsKeyPressed(KEY_ENTER)) {
        BeginDrawing();

        // Cielo al atardecer
        DrawRectangleGradientV(0, 0, 800, 300, Color{20, 24, 52, 255}, Color{245, 150, 90, 255});

        // Estrellas fijas
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
        for (int i = 0; i < 40; i++) {
            int ex = (i * 137) % 800;
            int ey = (i * 53) % 160;
            DrawCircle(ex, ey, 1.5f, Color{255, 255, 255, 220});
        }
<<<<<<< HEAD
=======

        // Arboles en sombra
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
        Color hojas = Color{15, 40, 25, 255};
        DibujarArbol(120, 310, hojas);
        DibujarArbol(300, 305, hojas);
        DibujarArbol(470, 310, hojas);
        DibujarArbol(660, 305, hojas);
<<<<<<< HEAD
        DibujarCalle(Color{20, 45, 30, 255}, Color{120, 120, 125, 255},
                     Color{40, 40, 48, 255}, Color{200, 200, 190, 255});
        DibujarEscarabajo(30, 352, Color{180, 180, 185, 255});
        DibujarGrupo(250.0f, 450, true);
        TextoCentrado("THE END", 60, 90, RAYWHITE, BLACK);
        TextoCentrado("Gracias por usar el simulador", 175, 24, RAYWHITE, BLACK);
        TextoCentrado("Equipo 10  -  Simulador de Memoria y Round Robin", 208, 16, RAYWHITE, BLACK);
        const char* msg = "Presiona ENTER para salir";
        DrawText(msg, (800 - MeasureText(msg, 20)) / 2, 581, 20, BLACK);
=======

        DibujarCalle(Color{20, 45, 30, 255}, Color{120, 120, 125, 255},
                     Color{40, 40, 48, 255}, Color{200, 200, 190, 255});

        DibujarEscarabajo(30, 352, Color{180, 180, 185, 255});

        // Los Beatles en silueta
        DibujarGrupo(250.0f, 450, true);

        // Texto final
        TextoCentrado("THE END", 60, 90, RAYWHITE, BLACK);
        TextoCentrado("Gracias por usar el simulador", 175, 24, RAYWHITE, BLACK);
        TextoCentrado("Equipo 10  -  Simulador de Memoria y Round Robin", 208, 16, RAYWHITE, BLACK);

        const char* msg = "Presiona ENTER para salir";
        DrawText(msg, (800 - MeasureText(msg, 20)) / 2, 581, 20, BLACK);

>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
        EndDrawing();
    }
    CloseWindow();
}