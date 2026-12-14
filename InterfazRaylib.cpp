#include "InterfazRaylib.h"
#include "raylib.h"
#include <cmath>
#include <string>
#include <vector>
#include <deque>
#include <algorithm>

namespace {
const int W = 1280;
const int H = 760;
const int GX = 40, GY = 56;
const int GCOLS = 24, GFILAS = 16, CEL = 17;
const Vector2 CDISCO = {220.0f, 545.0f};
const float RDISCO = 150.0f;
const float RETIQ = 48.0f;
const Vector2 PIV = {490.0f, 395.0f};
const Vector2 REP = {435.0f, 415.0f};
const int DX = 680, DW = 580;
const int VMIN = 200;
const int VMAX = 5000;
const int MAX_HIST = 7;
const char* NOM_SIS = "Equipo 10";
const Color CFONDO = {24, 24, 30, 255};
const Color CPANEL = {32, 32, 40, 255};
const Color CROJO = {190, 60, 60, 255};
const int NCELDAS = GCOLS * GFILAS;

struct FilaHist {
    int ciclo;
    int id;
    int cuanto;
    bool termino;
};

Color colorProc(int id) {
    return ColorFromHSV(static_cast<float>((id * 47) % 360), 0.55f, 0.95f);
}

void txtCentrado(const std::string& t, Vector2 p, int tam, Color c) {
    int w = MeasureText(t.c_str(), tam);
    DrawText(t.c_str(), static_cast<int>(p.x - w / 2.0f), static_cast<int>(p.y - tam / 2.0f), tam, c);
}

bool btn(Rectangle r, const char* txt) {
    Vector2 m = GetMousePosition();
    bool enc = CheckCollisionPointRec(m, r);
    DrawRectangleRec(r, enc ? Color{70, 70, 80, 255} : Color{45, 45, 52, 255});
    DrawRectangleLinesEx(r, 1.0f, GRAY);
    int w = MeasureText(txt, 14);
    DrawText(txt, static_cast<int>(r.x + (r.width - w) / 2), static_cast<int>(r.y + (r.height - 14) / 2), 14, RAYWHITE);
    return enc && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

Color mezclar(Color a, Color b, float t) {
    t = std::max(0.0f, std::min(1.0f, t));
    return {static_cast<unsigned char>(a.r + (b.r - a.r) * t),
            static_cast<unsigned char>(a.g + (b.g - a.g) * t),
            static_cast<unsigned char>(a.b + (b.b - a.b) * t),
            255};
}

class MedidorMem {
    std::vector<int> obj, vis;
    std::vector<float> br, esp;
    std::vector<char> prev;
    int hovId = 0;

public:
    MedidorMem()
        : obj(NCELDAS, 0), vis(NCELDAS, 0), br(NCELDAS, 0.0f), esp(NCELDAS, 0.0f), prev(NCELDAS, 0) {}

    void actualizar(const GestorMemoria& mem, float dt) {
        const float kbCel = mem.getMemoriaTotalKB() / static_cast<float>(NCELDAS);
        std::fill(obj.begin(), obj.end(), 0);
        int ini = 0;
        for (const auto& b : mem.getBloques()) {
            int fin = ini + b.tamano;
            if (!b.esHueco()) {
                for (int i = 0; i < NCELDAS; ++i) {
                    float pos = (i + 0.5f) * kbCel;
                    if (pos >= ini && pos < fin) obj[i] = b.id;
                }
            }
            ini = fin;
        }
        const float sub = 1.0f - expf(-14.0f * dt);
        const float baj = 1.0f - expf(-5.0f * dt);
        for (int i = 0; i < NCELDAS; ++i) {
            bool enc = obj[i] != 0;
            if (enc != (prev[i] != 0)) {
                int ab = i % GFILAS;
                esp[i] = (enc ? ab : (GFILAS - 1 - ab)) * 0.012f;
                prev[i] = enc ? 1 : 0;
            }
            if (esp[i] > 0.0f) {
                esp[i] -= dt;
                continue;
            }
            if (enc) {
                vis[i] = obj[i];
                br[i] += (1.0f - br[i]) * sub;
            } else {
                br[i] += (0.0f - br[i]) * baj;
            }
        }
    }

    void dibujar(const GestorMemoria& mem, int idRes) {
        DrawText("MEMORIA", GX, 20, 22, RAYWHITE);
        DrawRectangle(GX - 6, GY - 6, GCOLS * CEL + 10, GFILAS * CEL + 10, CPANEL);
        hovId = 0;
        const float pulso = 0.85f + 0.15f * sinf(static_cast<float>(GetTime()) * 9.0f);
        const Color apag = {38, 38, 46, 255};
        for (int i = 0; i < NCELDAS; ++i) {
            int col = i / GFILAS;
            int ab = i % GFILAS;
            Rectangle r = {static_cast<float>(GX + col * CEL),
                           static_cast<float>(GY + (GFILAS - 1 - ab) * CEL),
                           CEL - 3.0f, CEL - 3.0f};
            float b = br[i];
            bool aten = idRes > 0 && vis[i] == idRes && b > 0.5f;
            if (aten) b *= pulso;
            Color base = colorProc(vis[i]);
            if (b > 0.3f) {
                Rectangle halo = {r.x - 2.0f, r.y - 2.0f, r.width + 4.0f, r.height + 4.0f};
                DrawRectangleRounded(halo, 0.35f, 4, Fade(base, 0.18f * b));
            }
            DrawRectangleRounded(r, 0.3f, 4, mezclar(apag, base, b));
            if (aten) DrawRectangleLinesEx(r, 1.0f, WHITE);
            bool prim = (i == 0) || vis[i - 1] != vis[i] || br[i - 1] < 0.3f;
            if (b > 0.6f && prim && vis[i] > 0) {
                const char* t = TextFormat("%d", vis[i]);
                int tw = MeasureText(t, 10);
                DrawText(t, static_cast<int>(r.x + (r.width - tw) / 2.0f), static_cast<int>(r.y + 2), 10, BLACK);
            }
            if (b > 0.3f && CheckCollisionPointRec(GetMousePosition(),
                    {r.x - 1.5f, r.y - 1.5f, static_cast<float>(CEL), static_cast<float>(CEL)}))
                hovId = vis[i];
        }
        int ocup = mem.getMemoriaOcupadaKB();
        int tot = mem.getMemoriaTotalKB();
        DrawText(TextFormat("Ocupada: %d / %d KB (%.1f%%)   |   1 celda = %.1f KB",
                            ocup, tot, 100.0f * ocup / tot, tot / static_cast<float>(NCELDAS)),
                 GX, GY + GFILAS * CEL + 12, 14, GRAY);
        DrawText("Apagadas = sin uso, encendidas = procesos (de abajo a arriba, izq. a der.)",
                 GX, GY + GFILAS * CEL + 30, 14, GRAY);
    }

    void dibujarTooltip(const GestorMemoria& mem) const {
        if (hovId <= 0) return;
        for (const auto& b : mem.getBloques()) {
            if (b.id != hovId) continue;
            Vector2 m = GetMousePosition();
            const char* t = TextFormat("P%d  |  %d KB  |  cuanto %d", b.id, b.tamano, b.cuanto);
            int tw = MeasureText(t, 14) + 16;
            int tx = std::min(static_cast<int>(m.x) + 14, W - tw - 4);
            int ty = static_cast<int>(m.y) + 14;
            DrawRectangle(tx, ty, tw, 26, Color{10, 10, 14, 235});
            DrawRectangleLines(tx, ty, tw, 26, GRAY);
            DrawText(t, tx + 8, ty + 6, 14, RAYWHITE);
            return;
        }
    }
};

struct NivFila { int fnt; int paso; };
const NivFila NIV_TABLA[] = {{14, 19}, {12, 15}, {10, 12}};

void dibujarTablaMem(const GestorMemoria& mem, int idRes, int& scr, const Configuracion& cfg) {
    const int x = GX + GCOLS * CEL + 20;
    const int y = GY - 6;
    const int w = 650 - x;
    const int h = GFILAS * CEL + 10;
    DrawRectangle(x, y, w, h, CPANEL);
    DrawRectangleLines(x, y, w, h, GRAY);
    DrawText("TABLA DE MEMORIA", x + 8, y + 6, 13, RAYWHITE);
    std::vector<const Bloque*> procs;
    int maxId = 0, maxTam = 0;
    for (const auto& b : mem.getBloques()) {
        procs.push_back(&b);
        maxId = std::max(maxId, b.id);
        maxTam = std::max(maxTam, b.tamano);
    }
    const int n = static_cast<int>(procs.size());
    const int ax = x + 8, ay = y + 28, aw = w - 16, ah = h - 48;
    if (n == 0) {
        DrawText("[memoria vacia]", ax, ay, 14, GRAY);
        return;
    }
    int niv = 0, cols = 1, fVis = 1;
    for (int k = 0; k < 3; ++k) {
        const NivFila& nv = NIV_TABLA[k];
        int wp = MeasureText(TextFormat("P%d %dK q%d", maxId, maxTam, cfg.cuantoMaxProceso), nv.fnt);
        int wh = MeasureText(TextFormat("libre %dK", maxTam), nv.fnt);
        int cw = std::max(wp, wh) + 16;
        cols = std::max(1, aw / cw);
        fVis = std::max(1, ah / nv.paso);
        niv = k;
        if (cols * fVis >= n) break;
    }
    const NivFila& nv = NIV_TABLA[niv];
    const int porPag = cols * fVis;
    const int maxScr = std::max(0, (n - porPag + cols - 1) / cols);
    if (CheckCollisionPointRec(GetMousePosition(),
                               {static_cast<float>(x), static_cast<float>(y),
                                static_cast<float>(w), static_cast<float>(h)}))
        scr -= static_cast<int>(GetMouseWheelMove());
    scr = std::max(0, std::min(maxScr, scr));
    const int ini = scr * cols;
    const int colW = aw / cols;
    for (int j = ini; j < std::min(n, ini + porPag); ++j) {
        const Bloque& b = *procs[j];
        int loc = j - ini;
        int col = loc / fVis, fila = loc % fVis;
        int rx = ax + col * colW;
        int ry = ay + fila * nv.paso;
        if (b.esHueco()) {
            DrawRectangle(rx, ry + 2, 8, nv.paso - 4, Color{70, 70, 78, 255});
            DrawText(TextFormat("libre %dK", b.tamano), rx + 13, ry + (nv.paso - nv.fnt) / 2, nv.fnt, GRAY);
        } else {
            DrawRectangle(rx, ry + 2, 8, nv.paso - 4, colorProc(b.id));
            DrawText(TextFormat("P%d %dK q%d", b.id, b.tamano, b.cuanto),
                     rx + 13, ry + (nv.paso - nv.fnt) / 2, nv.fnt, RAYWHITE);
        }
        if (idRes > 0 && b.id == idRes)
            DrawRectangleLines(rx - 2, ry, colW - 2, nv.paso, WHITE);
    }
    if (maxScr > 0) {
        DrawText(TextFormat("rueda: %d-%d de %d", ini + 1, std::min(n, ini + porPag), n),
                 x + 8, y + h - 16, 11, ORANGE);
    } else {
        DrawText("P(id) tam(KB) q(cuanto)", x + 8, y + h - 16, 11, GRAY);
    }
}

void dibujarDisco(float giro, Vector2 pta, bool apoy) {
    DrawCircleV(CDISCO, RDISCO, Color{12, 12, 14, 255});
    for (float r = RETIQ + 8.0f; r < RDISCO - 3.0f; r += 7.0f)
        DrawCircleLines(static_cast<int>(CDISCO.x), static_cast<int>(CDISCO.y), r, Color{40, 40, 46, 255});
    DrawCircleLines(static_cast<int>(CDISCO.x), static_cast<int>(CDISCO.y), RDISCO, Color{70, 70, 76, 255});
    DrawRing(CDISCO, RETIQ + 6.0f, RDISCO - 2.0f, giro, giro + 22.0f, 0, Color{255, 255, 255, 16});
    DrawRing(CDISCO, RETIQ + 6.0f, RDISCO - 2.0f, giro + 180.0f, giro + 202.0f, 0, Color{255, 255, 255, 16});
    DrawCircleV(CDISCO, RETIQ, CROJO);
    float rad = giro * DEG2RAD;
    Vector2 mrc = {CDISCO.x + cosf(rad) * (RETIQ - 8.0f), CDISCO.y + sinf(rad) * (RETIQ - 8.0f)};
    DrawLineEx(CDISCO, mrc, 3.0f, RAYWHITE);
    DrawCircleV(CDISCO, 5.0f, BLACK);
    DrawCircleV(PIV, 26.0f, Color{70, 70, 78, 255});
    DrawCircleV(PIV, 14.0f, Color{150, 150, 160, 255});
    DrawLineEx(PIV, pta, 6.0f, apoy ? LIGHTGRAY : GRAY);
    DrawCircleV(pta, 8.0f, apoy ? RED : MAROON);
}

void dibujarProc(const EstadoCiclo& e, bool hay, const Configuracion& cfg) {
    const int x = 400, y = 460, w = 240, h = 190;
    DrawRectangle(x, y, w, h, CPANEL);
    DrawRectangleLines(x, y, w, h, GRAY);
    DrawText("PROCESO EN EJECUCION", x + 10, y + 8, 15, GRAY);
    if (!hay) {
        DrawText("Esperando primer ciclo...", x + 10, y + 40, 16, GRAY);
        return;
    }
    if (!e.huboEjecucion) {
        DrawText("CPU ociosa: cola vacia", x + 10, y + 40, 16, ORANGE);
        return;
    }
    const Bloque& p = e.procesoAtendidoPrevio;
    int desp = std::max(0, p.cuanto - cfg.cuantoSistema);
    DrawText(TextFormat("ID: %d", p.id), x + 10, y + 36, 22, colorProc(p.id));
    DrawText(TextFormat("TAMANO: %d KB", p.tamano), x + 10, y + 66, 18, RAYWHITE);
    DrawText(TextFormat("CUANTO: %d -> %d", p.cuanto, desp), x + 10, y + 92, 18, RAYWHITE);
    DrawText("ESTADO:", x + 10, y + 122, 15, GRAY);
    if (e.procesoTermino) {
        DrawText("Termino su cuanto.", x + 10, y + 142, 15, RED);
        DrawText(e.huboCondensacion ? "Descargado y condensado" : "Descargando memoria",
                 x + 10, y + 162, 15, RED);
    } else {
        DrawText("Listo: vuelve a la cola", x + 10, y + 142, 15, GREEN);
    }
}

void dibujarCicloVel(const EstadoCiclo& e, bool hay, int vel, bool pausa, float prog) {
    const int y = 662, h = 44;
    DrawRectangle(400, y, 112, h, CPANEL);
    DrawRectangleLines(400, y, 112, h, GRAY);
    DrawText("CICLO", 408, y + 5, 12, GRAY);
    DrawText(TextFormat("%d", hay ? e.numeroCiclo : 0), 408, y + 20, 20, RAYWHITE);
    DrawRectangle(522, y, 118, h, CPANEL);
    DrawRectangleLines(522, y, 118, h, GRAY);
    DrawText(pausa ? "VELOCIDAD (PAUSA)" : "VELOCIDAD", 530, y + 5, 12, pausa ? ORANGE : GRAY);
    DrawText(TextFormat("%d ms", vel), 530, y + 20, 20, RAYWHITE);
    DrawRectangle(400, y + h + 4, 240, 4, DARKGRAY);
    DrawRectangle(400, y + h + 4, static_cast<int>(240 * prog), 4, GREEN);
}

struct NivChip { bool dosLin; int f1; int f2; int alto; };
const NivChip NIV_CHIP[] = {
    {true, 16, 12, 40},
    {false, 14, 0, 22},
    {false, 12, 0, 18},
    {false, 10, 0, 14}
};

void dibujarRR(const Simulador& sim, const EstadoCiclo& e, bool hay, int& scr) {
    const int x = DX, y = 126, w = DW, h = 310;
    const Configuracion& cfg = sim.getConfig();
    for (int i = 0; i < 3; ++i)
        DrawRectangle(x, 112 + i * 4, w, 2, i == 0 ? CROJO : Color{70, 70, 78, 255});
    DrawRectangle(x, y, w, h, CPANEL);
    DrawRectangleLines(x, y, w, h, GRAY);
    DrawText(TextFormat("%s  |  %d MB  |  cuanto sistema: %d",
                        cfg.algoritmo == MEJOR_AJUSTE ? "Mejor ajuste" : "Peor ajuste",
                        cfg.memoriaMB, cfg.cuantoSistema),
             x + 12, y + 10, 16, RAYWHITE);
    if (hay) {
        DrawText(TextFormat("Ciclo anterior: %s %s",
                            e.entroProceso ? "entro" : "en espera",
                            e.procesoCandidato.toString().c_str()),
                 x + 12, y + 32, 16, e.entroProceso ? GREEN : ORANGE);
    }
    Bloque sig = sim.getPlanificador().getProcesoEnEspera();
    DrawText(TextFormat("Siguiente candidato: %s", sig.toString().c_str()), x + 12, y + 52, 16, GRAY);
    const auto& cola = sim.getPlanificador().getCola();
    const int n = static_cast<int>(cola.size());
    DrawText(TextFormat("LISTA RR  (%d procesos)", n), x + 12, y + 72, 14, GRAY);
    const int ax = x + 12, ay = y + 92, aw = w - 24, ah = h - 118;
    const int GAP = 5;
    if (n == 0) {
        DrawText("[Vacia]", ax, ay, 18, GRAY);
    } else {
        int maxId = 0, maxTam = 0;
        for (const auto& p : cola) {
            maxId = std::max(maxId, p.id);
            maxTam = std::max(maxTam, p.tamano);
        }
        int niv = 0, cols = 1, fVis = 1, cw = 0, ch = 0;
        for (int k = 0; k < 4; ++k) {
            const NivChip& nv = NIV_CHIP[k];
            if (nv.dosLin) {
                int w1 = MeasureText(TextFormat("P%d", maxId), nv.f1);
                int w2 = MeasureText(TextFormat("%dK q%d", maxTam, cfg.cuantoMaxProceso), nv.f2);
                cw = std::max(w1, w2) + 12;
            } else {
                cw = MeasureText(TextFormat("P%d %dK q%d", maxId, maxTam, cfg.cuantoMaxProceso), nv.f1) + 12;
            }
            ch = nv.alto;
            cols = std::max(1, (aw + GAP) / (cw + GAP));
            fVis = std::max(1, (ah + GAP) / (ch + GAP));
            niv = k;
            if (cols * fVis >= n) break;
        }
        const NivChip& nv = NIV_CHIP[niv];
        int fTot = (n + cols - 1) / cols;
        int maxScr = std::max(0, fTot - fVis);
        if (CheckCollisionPointRec(GetMousePosition(),
                                   {static_cast<float>(x), static_cast<float>(y),
                                    static_cast<float>(w), static_cast<float>(h)}))
            scr -= static_cast<int>(GetMouseWheelMove());
        scr = std::max(0, std::min(maxScr, scr));
        int i = 0;
        for (const auto& p : cola) {
            int fila = i / cols, col = i % cols;
            if (fila >= scr && fila < scr + fVis) {
                int cx = ax + col * (cw + GAP);
                int cy = ay + (fila - scr) * (ch + GAP);
                DrawRectangle(cx, cy, cw, ch, colorProc(p.id));
                if (nv.dosLin) {
                    DrawText(TextFormat("P%d", p.id), cx + 6, cy + 4, nv.f1, BLACK);
                    DrawText(TextFormat("%dK q%d", p.tamano, p.cuanto), cx + 6, cy + 22, nv.f2,
                             Color{30, 30, 30, 255});
                } else {
                    DrawText(TextFormat("P%d %dK q%d", p.id, p.tamano, p.cuanto),
                             cx + 6, cy + (ch - nv.f1) / 2, nv.f1, BLACK);
                }
                if (i == 0)
                    DrawRectangleLinesEx({static_cast<float>(cx), static_cast<float>(cy),
                                          static_cast<float>(cw), static_cast<float>(ch)}, 2.0f, WHITE);
            }
            ++i;
        }
        if (maxScr > 0) {
            DrawText(TextFormat("rueda del mouse: filas %d-%d de %d",
                                scr + 1, std::min(fTot, scr + fVis), fTot),
                     x + 12, y + h - 20, 12, ORANGE);
        } else {
            DrawText("borde blanco = siguiente en CPU   |   formato: P(id) tamano(KB) q(cuanto restante)",
                     x + 12, y + h - 20, 12, GRAY);
        }
    }
    for (int i = 0; i < 3; ++i)
        DrawRectangle(x, y + h + 6 + i * 4, w, 2, i == 0 ? CROJO : Color{70, 70, 78, 255});
}

void dibujarHist(const std::deque<FilaHist>& hist) {
    const int x = DX, y = 458, w = DW, h = 240;
    DrawRectangle(x, y, w, h, CPANEL);
    DrawRectangleLines(x, y, w, h, GRAY);
    DrawText("HISTORIAL", x + 12, y + 8, 18, RAYWHITE);
    const int cx[4] = {x + 20, x + 130, x + 250, x + 390};
    const char* cab[4] = {"CICLO", "ID", "CUANTO", "ESTADO"};
    for (int i = 0; i < 4; ++i) DrawText(cab[i], cx[i], y + 40, 15, GRAY);
    DrawLine(x + 10, y + 60, x + w - 10, y + 60, GRAY);
    int fila = 0;
    for (const auto& f : hist) {
        int fy = y + 68 + fila * 23;
        DrawText(TextFormat("%d", f.ciclo), cx[0], fy, 18, RAYWHITE);
        DrawText(TextFormat("%d", f.id), cx[1], fy, 18, colorProc(f.id));
        DrawText(TextFormat("%d", f.cuanto), cx[2], fy, 18, RAYWHITE);
        DrawText(f.termino ? "Terminado" : "Listo", cx[3], fy, 18, f.termino ? RED : GREEN);
        ++fila;
    }
}

void caraB(const Estadisticas& st) {
    // Primero se dibuja y las teclas se leen despues de EndDrawing(). Asi la Q que
    // cerro la simulacion (aun "recien presionada" en este frame) no cierra tambien
    // esta pantalla antes de mostrarla.
    const double inicio = GetTime();
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(CFONDO);
        DrawCircleV({W / 2.0f, 230.0f}, 140.0f, Color{12, 12, 14, 255});
        DrawCircleV({W / 2.0f, 230.0f}, 52.0f, CROJO);
        txtCentrado("CARA B", {W / 2.0f, 230.0f}, 24, RAYWHITE);
        txtCentrado("ESTADISTICAS DE SIMULACION", {W / 2.0f, 420.0f}, 28, RAYWHITE);
        txtCentrado(TextFormat("Ciclos totales ejecutados: %d", st.getTotalCiclos()),
                    {W / 2.0f, 480.0f}, 22, LIGHTGRAY);
        txtCentrado(TextFormat("Procesos terminados: %d", st.getProcesosTerminados()),
                    {W / 2.0f, 515.0f}, 22, LIGHTGRAY);
        txtCentrado(TextFormat("Ocupacion media de memoria: %.2f %%", st.getOcupacionMedia()),
                    {W / 2.0f, 550.0f}, 22, LIGHTGRAY);
        txtCentrado(TextFormat("Turnos medios por proceso: %.2f", st.getTurnosMedios()),
                    {W / 2.0f, 585.0f}, 22, LIGHTGRAY);
        txtCentrado("Presione ENTER para cerrar", {W / 2.0f, 680.0f}, 16, GRAY);
        EndDrawing();
        if (GetTime() - inicio > 0.3 &&
            (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
             IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE))) break;
    }
}
}

void InterfazRaylib::ejecutar(Simulador& sim) {
    InitWindow(W, H, "Simulador de Memoria y Round Robin - Equipo 10");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    EstadoCiclo est{};
    bool hayEst = false;
    bool pausa = false;
    int vel = 1000;
    float acum = static_cast<float>(vel);
    float giro = 0.0f;
    MedidorMem med;
    int scrRR = 0;
    int scrMem = 0;
    Vector2 pta = REP;
    std::deque<FilaHist> hist;
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE)) break;
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))
            vel = std::max(VMIN, vel - 200);
        if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT))
            vel = std::min(VMAX, vel + 200);
        if (!pausa) {
            giro += 200.0f * dt;
            if (giro >= 360.0f) giro -= 360.0f;
            acum += dt * 1000.0f;
            if (acum >= vel) {
                acum = 0.0f;
                est = sim.ejecutarUnCiclo();
                hayEst = true;
                if (est.huboEjecucion) {
                    int desp = std::max(0, est.procesoAtendidoPrevio.cuanto - sim.getConfig().cuantoSistema);
                    hist.push_back({est.numeroCiclo, est.procesoAtendidoPrevio.id, desp, est.procesoTermino});
                    if (static_cast<int>(hist.size()) > MAX_HIST) hist.pop_front();
                }
            }
        }
        bool apoy = hayEst && est.huboEjecucion && !pausa;
        Vector2 obj = REP;
        if (apoy) {
            float a = -35.0f * DEG2RAD;
            obj = {CDISCO.x + cosf(a) * 105.0f, CDISCO.y + sinf(a) * 105.0f};
        }
        float k = 1.0f - expf(-8.0f * dt);
        pta.x += (obj.x - pta.x) * k;
        pta.y += (obj.y - pta.y) * k;
        BeginDrawing();
        ClearBackground(CFONDO);
        int idRes = (hayEst && est.huboEjecucion) ? est.procesoAtendidoPrevio.id : -1;
        med.actualizar(sim.getMemoria(), dt);
        med.dibujar(sim.getMemoria(), idRes);
        dibujarTablaMem(sim.getMemoria(), idRes, scrMem, sim.getConfig());
        dibujarDisco(giro, pta, apoy);
        dibujarProc(est, hayEst, sim.getConfig());
        dibujarCicloVel(est, hayEst, vel, pausa, std::min(1.0f, acum / vel));
        DrawRectangle(DX, 20, DW, 50, CPANEL);
        DrawRectangleLines(DX, 20, DW, 50, RAYWHITE);
        txtCentrado(NOM_SIS, {DX + DW / 2.0f, 45.0f}, 26, RAYWHITE);
        DrawRectangle(DX + 150, 78, DW - 300, 26, CPANEL);
        DrawRectangleLines(DX + 150, 78, DW - 300, 26, GRAY);
        txtCentrado("ROUND ROBIN", {DX + DW / 2.0f, 91.0f}, 18, RAYWHITE);
        dibujarRR(sim, est, hayEst, scrRR);
        dibujarHist(hist);
        bool cMas = btn({680.0f, 708.0f, 135.0f, 36.0f}, "[+] Rapido");
        bool cMen = btn({828.0f, 708.0f, 135.0f, 36.0f}, "[-] Lento");
        bool cPau = btn({976.0f, 708.0f, 135.0f, 36.0f}, pausa ? "[Esp] Reanudar" : "[Esp] Pausa");
        bool cSal = btn({1124.0f, 708.0f, 135.0f, 36.0f}, "[Q] Salir");
        med.dibujarTooltip(sim.getMemoria());
        EndDrawing();
        if (cMas) vel = std::max(VMIN, vel - 200);
        if (cMen) vel = std::min(VMAX, vel + 200);
        if (cPau) pausa = !pausa;
        if (cSal) break;
    }
    caraB(sim.getStats());
    CloseWindow();
}