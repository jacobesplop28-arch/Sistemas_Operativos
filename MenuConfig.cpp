#include "MenuConfig.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>

namespace {

// ---------------------------------------------------------------------------
//  Constantes (mismo estilo visual que InterfazRaylib)
// ---------------------------------------------------------------------------
const int W = 1280;
const int H = 760;
const int DX = 680, DW = 580;           // columna derecha (igual que el simulador)

const Color CFONDO  = {24, 24, 30, 255};
const Color CPANEL  = {32, 32, 40, 255};
const Color CROJO   = {190, 60, 60, 255};
const Color CROJOH  = {220, 85, 85, 255};
const Color CBOTON  = {45, 45, 52, 255};
const Color CBOTONH = {70, 70, 80, 255};
const Color CLINEA  = {70, 70, 78, 255};
const Color CCAMPO  = {18, 18, 22, 255};
const Color CERROR  = {255, 120, 120, 255};

// Tocadiscos
const Vector2 CDISCO = {310.0f, 500.0f};
const float RDISCO = 200.0f;
const float RETIQ = 62.0f;
const Vector2 PIV = {590.0f, 300.0f};       // pivote del brazo
const Vector2 DESTINO = {410.0f, 400.0f};   // donde cae la aguja sobre el disco

// Formulario
const int FILA_Y0 = 144;
const int FILA_H = 96;
const int NFOCOS = 6;                       // 5 filas + boton INICIAR

const int MEMS[3] = {1, 4, 8};
const int MAXCUANTO = 9999;

bool g_hover = false;                       // para cambiar el cursor a "manita"

struct Menu {
    int algoritmo = MEJOR_AJUSTE;
    int memIdx = 1;                                  // 0:1MB 1:4MB 2:8MB
    std::string txt[3] = {"1", "512", "8"};          // cuanto sistema, tam max, cuanto max
    int foco = 0;
    bool iniciando = false;
    float tInicio = 0.0f;
};

// ---------------------------------------------------------------------------
//  Utilidades de datos
// ---------------------------------------------------------------------------
int valorDe(const std::string& s) { return s.empty() ? 0 : std::atoi(s.c_str()); }

int maximoCampo(const Menu& m, int k) { return k == 1 ? MEMS[m.memIdx] * 1024 : MAXCUANTO; }

bool campoValido(const Menu& m, int k) {
    int v = valorDe(m.txt[k]);
    return v >= 1 && v <= maximoCampo(m, k);
}

bool todoValido(const Menu& m) { return campoValido(m, 0) && campoValido(m, 1) && campoValido(m, 2); }

int paso() { return (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) ? 10 : 1; }

void ajustar(Menu& m, int k, int delta) {
    int v = valorDe(m.txt[k]);
    if (v < 1) v = (delta > 0) ? 0 : 1;
    v += delta;
    v = std::max(1, std::min(maximoCampo(m, k), v));
    m.txt[k] = std::to_string(v);
}

// Si se baja la memoria, el tamano maximo de proceso no puede pasarse
void limitarTamMax(Menu& m) {
    int maxKB = MEMS[m.memIdx] * 1024;
    if (valorDe(m.txt[1]) > maxKB) m.txt[1] = std::to_string(maxKB);
}

void arrancar(Menu& m) {
    m.iniciando = true;
    m.tInicio = 0.0f;
}

// ---------------------------------------------------------------------------
//  Primitivas de dibujo
// ---------------------------------------------------------------------------
void txtCentrado(const char* t, Vector2 p, int tam, Color c) {
    int w = MeasureText(t, tam);
    DrawText(t, static_cast<int>(p.x - w / 2.0f), static_cast<int>(p.y - tam / 2.0f), tam, c);
}

bool pulsado(Rectangle r, bool habilitado) {
    bool enc = CheckCollisionPointRec(GetMousePosition(), r);
    if (enc && habilitado) g_hover = true;
    return enc && habilitado && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Boton / segmento de opcion. 'sel' lo pinta de rojo (opcion elegida).
bool segmento(Rectangle r, const char* txt, bool sel, bool hab) {
    bool enc = hab && CheckCollisionPointRec(GetMousePosition(), r);
    Color fondo = sel ? CROJO : (enc ? CBOTONH : CBOTON);
    DrawRectangleRec(r, fondo);
    DrawRectangleLinesEx(r, 1.0f, sel ? Color{230, 120, 120, 255} : GRAY);
    txtCentrado(txt, {r.x + r.width / 2.0f, r.y + r.height / 2.0f}, 16, sel ? RAYWHITE : LIGHTGRAY);
    return pulsado(r, hab);
}

void filaBase(const Menu& m, int i, const char* titulo, const char* desc) {
    int y = FILA_Y0 + i * FILA_H;
    if (i > 0) DrawRectangle(DX + 12, y - 2, DW - 24, 1, Color{50, 50, 58, 255});
    if (m.foco == i) DrawRectangle(DX + 1, y + 4, 3, FILA_H - 12, CROJO);
    DrawText(titulo, DX + 16, y + 10, 16, m.foco == i ? RAYWHITE : LIGHTGRAY);
    DrawText(desc, DX + 16, y + 32, 12, GRAY);
}

void filaAlgoritmo(Menu& m) {
    const bool hab = !m.iniciando;
    filaBase(m, 0, "ALGORITMO DE MEMORIA",
             m.algoritmo == MEJOR_AJUSTE ? "Mejor ajuste: elige el hueco que deja menos sobrante"
                                         : "Peor ajuste: elige el hueco mas grande disponible");
    const float y = static_cast<float>(FILA_Y0 + 52);
    if (segmento({696.0f, y, 270.0f, 34.0f}, "MEJOR AJUSTE", m.algoritmo == MEJOR_AJUSTE, hab)) {
        m.algoritmo = MEJOR_AJUSTE;
        m.foco = 0;
    }
    if (segmento({974.0f, y, 270.0f, 34.0f}, "PEOR AJUSTE", m.algoritmo == PEOR_AJUSTE, hab)) {
        m.algoritmo = PEOR_AJUSTE;
        m.foco = 0;
    }
}

void filaMemoria(Menu& m) {
    const bool hab = !m.iniciando;
    filaBase(m, 1, "TAMANO DE MEMORIA", TextFormat("Memoria total del simulador: %d KB", MEMS[m.memIdx] * 1024));
    const float y = static_cast<float>(FILA_Y0 + FILA_H + 52);
    const char* nombres[3] = {"1 MB", "4 MB", "8 MB"};
    for (int j = 0; j < 3; ++j) {
        Rectangle r = {696.0f + j * 185.0f, y, 178.0f, 34.0f};
        if (segmento(r, nombres[j], m.memIdx == j, hab)) {
            m.memIdx = j;
            m.foco = 1;
            limitarTamMax(m);
        }
    }
}

// k: 0 = cuanto del sistema, 1 = tamano maximo de proceso, 2 = cuanto maximo por proceso
void filaNumerica(Menu& m, int k, const char* titulo, const char* desc, const char* unidad) {
    const int i = k + 2;
    const bool hab = !m.iniciando;
    filaBase(m, i, titulo, desc);

    const float y = static_cast<float>(FILA_Y0 + i * FILA_H + 52);
    Rectangle rMenos = {696.0f, y, 40.0f, 34.0f};
    Rectangle rCampo = {744.0f, y, 200.0f, 34.0f};
    Rectangle rMas = {952.0f, y, 40.0f, 34.0f};

    if (segmento(rMenos, "-", false, hab)) { m.foco = i; ajustar(m, k, -paso()); }
    if (segmento(rMas, "+", false, hab)) { m.foco = i; ajustar(m, k, paso()); }

    const bool valido = campoValido(m, k);
    const bool enfocado = (m.foco == i);
    DrawRectangleRec(rCampo, CCAMPO);
    Color borde = !valido ? Color{220, 70, 70, 255} : (enfocado ? CROJO : GRAY);
    DrawRectangleLinesEx(rCampo, enfocado ? 2.0f : 1.0f, borde);

    const char* t = m.txt[k].c_str();
    DrawText(t, 756, static_cast<int>(y) + 6, 22, valido ? RAYWHITE : CERROR);
    if (enfocado && hab && (static_cast<int>(GetTime() * 2.0) % 2 == 0)) {
        int w = MeasureText(t, 22);
        DrawRectangle(756 + w + 3, static_cast<int>(y) + 7, 2, 20, CROJO);
    }
    int uw = MeasureText(unidad, 14);
    DrawText(unidad, 944 - 10 - uw, static_cast<int>(y) + 10, 14, GRAY);

    if (pulsado(rCampo, hab)) m.foco = i;

    DrawText(TextFormat("rango: 1 a %d", maximoCampo(m, k)), 1004, static_cast<int>(y) + 10, 13,
             valido ? GRAY : CERROR);
}

void dibujarBotonInicio(Menu& m) {
    Rectangle r = {static_cast<float>(DX), 668.0f, static_cast<float>(DW), 64.0f};
    const bool ok = todoValido(m) && !m.iniciando;
    const bool enc = ok && CheckCollisionPointRec(GetMousePosition(), r);

    DrawRectangleRec(r, ok ? (enc ? CROJOH : CROJO) : CBOTON);
    DrawRectangleLinesEx(r, m.foco == 5 ? 2.0f : 1.0f, m.foco == 5 ? RAYWHITE : GRAY);

    const char* txt = m.iniciando ? "REPRODUCIENDO..."
                      : (ok ? "INICIAR SIMULACION" : "REVISA LOS CAMPOS EN ROJO");
    int tam = 24;
    int tw = MeasureText(txt, tam);
    float cx = r.x + r.width / 2.0f;
    float cy = r.y + r.height / 2.0f;
    Color ct = ok || m.iniciando ? RAYWHITE : GRAY;
    DrawText(txt, static_cast<int>(cx - tw / 2.0f) + (ok ? 16 : 0), static_cast<int>(cy - tam / 2.0f), tam, ct);
    if (ok) {  // triangulo de "play"
        float ax = cx - tw / 2.0f - 22.0f;
        DrawTriangle({ax, cy - 11.0f}, {ax, cy + 11.0f}, {ax + 20.0f, cy}, RAYWHITE);
    }

    if (pulsado(r, ok)) arrancar(m);
}

// ---------------------------------------------------------------------------
//  Tocadiscos
// ---------------------------------------------------------------------------
void dibujarTocadiscos(float giro, float progreso) {
    const int cx = static_cast<int>(CDISCO.x), cy = static_cast<int>(CDISCO.y);
    DrawCircleV(CDISCO, RDISCO, Color{12, 12, 14, 255});
    for (float r = RETIQ + 8.0f; r < RDISCO - 3.0f; r += 7.0f)
        DrawCircleLines(cx, cy, r, Color{40, 40, 46, 255});
    DrawCircleLines(cx, cy, RDISCO, Color{70, 70, 76, 255});
    DrawRing(CDISCO, RETIQ + 6.0f, RDISCO - 2.0f, giro, giro + 22.0f, 0, Color{255, 255, 255, 16});
    DrawRing(CDISCO, RETIQ + 6.0f, RDISCO - 2.0f, giro + 180.0f, giro + 202.0f, 0, Color{255, 255, 255, 16});
    DrawCircleV(CDISCO, RETIQ, CROJO);
    float rad = giro * DEG2RAD;
    Vector2 mrc = {CDISCO.x + std::cos(rad) * (RETIQ - 8.0f), CDISCO.y + std::sin(rad) * (RETIQ - 8.0f)};
    DrawLineEx(CDISCO, mrc, 3.0f, RAYWHITE);
    DrawCircleV(CDISCO, 5.0f, BLACK);

    // Brazo: de reposo (fuera del disco) a reproduccion (sobre el disco)
    const float largo = std::hypot(DESTINO.x - PIV.x, DESTINO.y - PIV.y);
    const float aRep = 100.0f * DEG2RAD;
    const float aPlay = std::atan2(DESTINO.y - PIV.y, DESTINO.x - PIV.x);
    const float ang = aRep + (aPlay - aRep) * progreso;
    Vector2 pta = {PIV.x + std::cos(ang) * largo, PIV.y + std::sin(ang) * largo};
    const bool apoy = progreso >= 0.98f;

    DrawCircleV(PIV, 26.0f, Color{70, 70, 78, 255});
    DrawCircleV(PIV, 14.0f, Color{150, 150, 160, 255});
    DrawLineEx(PIV, pta, 6.0f, apoy ? LIGHTGRAY : GRAY);
    DrawCircleV(pta, 8.0f, apoy ? RED : MAROON);

    txtCentrado("LADO A  -  NUEVA SIMULACION", {CDISCO.x, 728.0f}, 14, GRAY);
}

// ---------------------------------------------------------------------------
//  Paneles
// ---------------------------------------------------------------------------
void dibujarLadoIzquierdo(const Menu& m) {
    DrawText("SIMULADOR DE MEMORIA", 40, 24, 30, RAYWHITE);
    DrawText("Y ROUND ROBIN", 40, 60, 30, CROJO);
    for (int i = 0; i < 3; ++i)
        DrawRectangle(40, 104 + i * 4, 560, 2, i == 0 ? CROJO : CLINEA);

    // Resumen en vivo (mismo formato que el encabezado del simulador)
    DrawRectangle(40, 126, 560, 96, CPANEL);
    DrawRectangleLines(40, 126, 560, 96, GRAY);
    const char* cs = m.txt[0].empty() ? "--" : m.txt[0].c_str();
    const char* tm = m.txt[1].empty() ? "--" : m.txt[1].c_str();
    const char* cm = m.txt[2].empty() ? "--" : m.txt[2].c_str();
    DrawText(TextFormat("%s  |  %d MB  |  cuanto sistema: %s",
                        m.algoritmo == MEJOR_AJUSTE ? "Mejor ajuste" : "Peor ajuste",
                        MEMS[m.memIdx], cs),
             52, 138, 16, RAYWHITE);
    DrawText(TextFormat("Procesos de hasta %s KB  |  cuanto maximo: %s", tm, cm), 52, 164, 14, GRAY);
    DrawText("Ajusta los parametros y presiona INICIAR para poner la aguja.", 52, 192, 12, ORANGE);
}

void dibujarLadoDerecho(Menu& m) {
    DrawRectangle(DX, 24, DW, 52, CPANEL);
    DrawRectangleLines(DX, 24, DW, 52, GRAY);
    txtCentrado("EQUIPO 10", {DX + DW / 2.0f, 50.0f}, 28, RAYWHITE);
    DrawRectangle(DX + 150, 84, 280, 26, CPANEL);
    DrawRectangleLines(DX + 150, 84, 280, 26, GRAY);
    txtCentrado("CONFIGURACION", {DX + DW / 2.0f, 97.0f}, 16, RAYWHITE);
    for (int i = 0; i < 3; ++i)
        DrawRectangle(DX, 118 + i * 4, DW, 2, i == 0 ? CROJO : CLINEA);

    DrawRectangle(DX, 136, DW, 516, CPANEL);
    DrawRectangleLines(DX, 136, DW, 516, GRAY);

    filaAlgoritmo(m);
    filaMemoria(m);
    filaNumerica(m, 0, "CUANTO DEL SISTEMA",
                 "Cuanto que recibe cada proceso en la CPU por turno", "");
    filaNumerica(m, 1, "TAMANO MAXIMO DE PROCESO",
                 "Cada proceso nace con un tamano aleatorio hasta este valor", "KB");
    filaNumerica(m, 2, "CUANTO MAXIMO POR PROCESO",
                 "Cada proceso nace con un cuanto aleatorio de 1 hasta este valor", "");

    DrawText("TAB / arriba-abajo: cambiar campo  |  izq-der: ajustar  |  SHIFT: x10",
             DX + 16, 634, 11, GRAY);
    dibujarBotonInicio(m);
}

// ---------------------------------------------------------------------------
//  Teclado
// ---------------------------------------------------------------------------
void manejarTeclado(Menu& m, float dt) {
    static float tBorrar = 0.0f;
    const bool shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

    if (IsKeyPressed(KEY_TAB)) m.foco = shift ? (m.foco + NFOCOS - 1) % NFOCOS : (m.foco + 1) % NFOCOS;
    if (IsKeyPressed(KEY_DOWN)) m.foco = std::min(NFOCOS - 1, m.foco + 1);
    if (IsKeyPressed(KEY_UP)) m.foco = std::max(0, m.foco - 1);

    if (m.foco == 0) {
        if (IsKeyPressed(KEY_LEFT)) m.algoritmo = MEJOR_AJUSTE;
        if (IsKeyPressed(KEY_RIGHT)) m.algoritmo = PEOR_AJUSTE;
    } else if (m.foco == 1) {
        int ant = m.memIdx;
        if (IsKeyPressed(KEY_LEFT)) m.memIdx = std::max(0, m.memIdx - 1);
        if (IsKeyPressed(KEY_RIGHT)) m.memIdx = std::min(2, m.memIdx + 1);
        if (ant != m.memIdx) limitarTamMax(m);
    }

    if (m.foco >= 2 && m.foco <= 4) {
        const int k = m.foco - 2;
        std::string& t = m.txt[k];
        if (IsKeyPressed(KEY_LEFT)) ajustar(m, k, -paso());
        if (IsKeyPressed(KEY_RIGHT)) ajustar(m, k, paso());

        int ch;
        while ((ch = GetCharPressed()) > 0) {
            if (ch >= '0' && ch <= '9' && t.size() < 4) {
                if (t == "0") t.clear();
                t += static_cast<char>(ch);
            }
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            if (!t.empty()) t.pop_back();
            tBorrar = 0.0f;
        } else if (IsKeyDown(KEY_BACKSPACE)) {
            tBorrar += dt;
            if (tBorrar > 0.4f) {
                if (!t.empty()) t.pop_back();
                tBorrar = 0.35f;
            }
        }
        if (IsKeyPressed(KEY_DELETE)) t.clear();
    } else {
        while (GetCharPressed() > 0) {}   // descarta lo que se teclee fuera de los campos numericos
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
        if (m.foco < NFOCOS - 1) m.foco++;
        else if (todoValido(m)) arrancar(m);
    }
}

}  // namespace

// ---------------------------------------------------------------------------
//  Funcion publica
// ---------------------------------------------------------------------------
bool mostrarMenuConfiguracion(Configuracion& cfg) {
    InitWindow(W, H, "Simulador de Memoria y Round Robin - Equipo 10");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    Menu m;
    float giro = 0.0f;
    bool aceptado = false;

    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();
        g_hover = false;

        if (!m.iniciando) {
            // Un clic dentro de una fila le da el foco (los botones de la fila actuan en el mismo clic)
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                Vector2 mp = GetMousePosition();
                for (int i = 0; i < 5; ++i) {
                    Rectangle fr = {static_cast<float>(DX), static_cast<float>(FILA_Y0 + i * FILA_H),
                                    static_cast<float>(DW), static_cast<float>(FILA_H - 2)};
                    if (CheckCollisionPointRec(mp, fr)) m.foco = i;
                }
            }
            manejarTeclado(m, dt);
        } else {
            while (GetCharPressed() > 0) {}
        }

        giro += (m.iniciando ? 220.0f : 50.0f) * dt;
        if (giro >= 360.0f) giro -= 360.0f;

        float progreso = 0.0f;
        if (m.iniciando) {
            m.tInicio += dt;
            float p = std::min(1.0f, m.tInicio / 0.9f);
            progreso = p * p * (3.0f - 2.0f * p);   // suavizado
        }

        BeginDrawing();
        ClearBackground(CFONDO);
        dibujarLadoIzquierdo(m);
        dibujarTocadiscos(giro, progreso);
        dibujarLadoDerecho(m);
        EndDrawing();

        SetMouseCursor(g_hover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);

        if (m.iniciando && m.tInicio >= 1.5f) {
            aceptado = true;
            break;
        }
    }

    if (aceptado) {
        cfg.algoritmo = m.algoritmo;
        cfg.memoriaMB = MEMS[m.memIdx];
        cfg.cuantoSistema = valorDe(m.txt[0]);
        cfg.tamMaxProceso = valorDe(m.txt[1]);
        cfg.cuantoMaxProceso = valorDe(m.txt[2]);
    }

    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    CloseWindow();
    return aceptado;
}
