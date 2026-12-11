#include "PlanificadorRR.h"
#include <cstdlib>

PlanificadorRR::PlanificadorRR(int _tamMax, int _cuantoMax)
    : siguienteId(1), tamMaxProceso(_tamMax), cuantoMaxProceso(_cuantoMax) {
    generarNuevoProcesoEnEspera();
}

void PlanificadorRR::generarNuevoProcesoEnEspera() {
    int minTam = (tamMaxProceso >= 32) ? 32 : 1;
    int tam = minTam + (std::rand() % (tamMaxProceso - minTam + 1));
    int q = 1 + (std::rand() % cuantoMaxProceso);
    procesoEnEspera = Bloque(siguienteId++, tam, q);
}

Bloque PlanificadorRR::getProcesoEnEspera() const {
    return procesoEnEspera;
}

void PlanificadorRR::confirmarEntradaAMemoria() {
    colaListos.push_back(procesoEnEspera);
    generarNuevoProcesoEnEspera();
}

bool PlanificadorRR::hayProcesosListos() const {
    return !colaListos.empty();
}

ResultadoCPU PlanificadorRR::ejecutarCicloCPU(int cuantoSistema) {
    ResultadoCPU res;
    res.huboProceso = false;
    res.termino = false;
    if (colaListos.empty()) {
        return res;
    }
    res.huboProceso = true;
    Bloque act = colaListos.front();
    colaListos.pop_front();
    res.procesoAntesDeResta = act;
    act.cuanto -= cuantoSistema;
    act.ciclosAtendido++;
    if (act.cuanto <= 0) {
        act.cuanto = 0;
        res.termino = true;
    } else {
        res.termino = false;
        colaListos.push_back(act);
    }
    res.procesoDespuesDeResta = act;
    return res;
}

std::string PlanificadorRR::obtenerColaString() const {
    std::string sal = "Lista RR ";
    if (colaListos.empty()) {
        return sal + "[Vacia]";
    }
    for (const auto& p : colaListos) {
        sal += p.toString() + " ";
    }
    return sal;
}