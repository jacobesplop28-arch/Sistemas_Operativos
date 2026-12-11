#include "InterfazConsola.h"
#include <iostream>
using namespace std;

Configuracion InterfazConsola::pedirConfiguracion() {
    Configuracion cfg;
    cout << "=== SIMULADOR DE MEMORIA Y ROUND ROBIN (EQUIPO 10) ===\n";
    do {
        cout << "Seleccione algoritmo (" << MEJOR_AJUSTE << " = Mejor Ajuste, "
             << PEOR_AJUSTE << " = Peor Ajuste): ";
        cin >> cfg.algoritmo;
    } while (cfg.algoritmo != MEJOR_AJUSTE && cfg.algoritmo != PEOR_AJUSTE);
    do {
        cout << "Tamano de memoria en MB (1, 4 u 8): ";
        cin >> cfg.memoriaMB;
    } while (cfg.memoriaMB != 1 && cfg.memoriaMB != 4 && cfg.memoriaMB != 8);
    do {
        cout << "Cuanto del sistema: ";
        cin >> cfg.cuantoSistema;
    } while (cfg.cuantoSistema <= 0);
    int maxKB = cfg.memoriaMB * 1024;
    do {
        cout << "Tamano maximo de proceso en KB (1 a " << maxKB << "): ";
        cin >> cfg.tamMaxProceso;
    } while (cfg.tamMaxProceso <= 0 || cfg.tamMaxProceso > maxKB);
    do {
        cout << "Cuanto maximo por proceso: ";
        cin >> cfg.cuantoMaxProceso;
    } while (cfg.cuantoMaxProceso <= 0);
    return cfg;
}

void InterfazConsola::mostrarMemoriaInicial(const string& mapaInicial) {
    cout << "\nMemoria Inicial:\n" << mapaInicial << "\n";
}

void InterfazConsola::renderizarCiclo(const EstadoCiclo& estado) {
    cout << "\n------------------------------------------------------------\n";
    cout << "CICLO " << estado.numeroCiclo << " | Vel: " << estado.velocidadMs
         << "ms | [+] Mas rapido [-] Mas lento [Q] Salir\n";
    cout << "------------------------------------------------------------\n";
    if (estado.entroProceso) {
        cout << "Entra Proceso " << estado.procesoCandidato.toString() << "\n\n";
        cout << estado.mapaTrasEntrada << "\n\n";
    } else {
        cout << "En espera Proceso " << estado.procesoCandidato.toString()
             << " (Sin hueco suficiente, esperando espacio)\n\n";
    }
    if (estado.huboEjecucion) {
        cout << "Atendiendo proceso " << estado.procesoAtendidoPrevio.toString() << "\n\n";
        cout << estado.colaRRString << "\n\n";
        if (estado.procesoTermino) {
            cout << "Descargando proceso " << estado.procesoDescargado.toString() << "\n\n";
            cout << estado.mapaTrasEjecucion << "\n\n";
            if (estado.huboCondensacion) {
                cout << "Condensando huecos\n\n";
                cout << estado.mapaTrasCondensacion << "\n\n";
            }
        } else {
            cout << estado.mapaTrasEjecucion << "\n\n";
        }
    }
}

void InterfazConsola::mostrarMensaje(const string& msg) {
    cout << msg << "\n\n";
}