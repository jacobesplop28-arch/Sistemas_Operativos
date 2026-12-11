#include "Simulador.h"
#include "InterfazConsola.h"
#include <iostream>
#include <thread>
#include <chrono>
#ifdef _WIN32
#include <conio.h>
#endif
using namespace std;

Simulador::Simulador(const Configuracion& cfg)
    : config(cfg),
      memoria(cfg.memoriaMB),
      planificador(cfg.tamMaxProceso, cfg.cuantoMaxProceso),
      velocidadMs(1000),
      ejecutando(true),
      numeroCiclo(1) {}

void Simulador::leerControlesEnVivo() {
#ifdef _WIN32
    while (_kbhit()) {
        int c = _getch();
        if (c == '+' || c == '=') {
            if (velocidadMs > 200) {
                velocidadMs -= 200;
                cout << ">> Velocidad aumentada (Pausa actual: " << velocidadMs << " ms)\n";
            } else {
                cout << ">> Ya estas en la velocidad maxima (200 ms)\n";
            }
        } else if (c == '-') {
            if (velocidadMs < 5000) {
                velocidadMs += 200;
                cout << ">> Velocidad reducida (Pausa actual: " << velocidadMs << " ms)\n";
            } else {
                cout << ">> Ya estas en la velocidad minima (5000 ms)\n";
            }
        } else if (c == 'q' || c == 'Q' || c == 27) {
            ejecutando = false;
            cout << "\n>> Condicion de paro activada por el usuario...\n";
        }
    }
#endif
}

EstadoCiclo Simulador::ejecutarUnCiclo() {
    EstadoCiclo est{};
    est.numeroCiclo = numeroCiclo;
    est.velocidadMs = velocidadMs;
    Bloque cand = planificador.getProcesoEnEspera();
    est.procesoCandidato = cand;
    bool entro = (config.algoritmo == MEJOR_AJUSTE)
        ? memoria.insertarMejorAjuste(cand)
        : memoria.insertarPeorAjuste(cand);
    est.entroProceso = entro;
    if (entro) {
        planificador.confirmarEntradaAMemoria();
    }
    est.mapaTrasEntrada = memoria.obtenerMapaString();
    ResultadoCPU cpu = planificador.ejecutarCicloCPU(config.cuantoSistema);
    est.huboEjecucion = cpu.huboProceso;
    est.colaRRString = planificador.obtenerColaString();
    if (cpu.huboProceso) {
        est.procesoAtendidoPrevio = cpu.procesoAntesDeResta;
        est.procesoTermino = cpu.termino;
        if (cpu.termino) {
            est.procesoDescargado = cpu.procesoDespuesDeResta;
            memoria.liberarProceso(cpu.procesoDespuesDeResta.id);
            est.mapaTrasEjecucion = memoria.obtenerMapaString();
            est.huboCondensacion = memoria.condensarHuecos();
            if (est.huboCondensacion) {
                est.mapaTrasCondensacion = memoria.obtenerMapaString();
            }
            stats.registrarProcesoTerminado(cpu.procesoDespuesDeResta.ciclosAtendido);
        } else {
            memoria.actualizarCuanto(cpu.procesoDespuesDeResta.id, cpu.procesoDespuesDeResta.cuanto);
            est.mapaTrasEjecucion = memoria.obtenerMapaString();
            est.huboCondensacion = false;
        }
    } else {
        est.procesoTermino = false;
        est.huboCondensacion = false;
    }
    stats.registrarCiclo(memoria.getMemoriaOcupadaKB(), memoria.getMemoriaTotalKB());
    numeroCiclo++;
    return est;
}

void Simulador::iniciar() {
    InterfazConsola::mostrarMemoriaInicial(memoria.obtenerMapaString());
    while (ejecutando) {
        leerControlesEnVivo();
        if (!ejecutando) break;
        EstadoCiclo est = ejecutarUnCiclo();
        InterfazConsola::renderizarCiclo(est);
        for (int t = 0; t < velocidadMs && ejecutando; t += 50) {
            leerControlesEnVivo();
            this_thread::sleep_for(chrono::milliseconds(50));
        }
    }
    stats.mostrarReporteFinal();
}