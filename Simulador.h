#ifndef SIMULADOR_H
#define SIMULADOR_H
#include "Bloque.h"
#include "GestorMemoria.h"
#include "PlanificadorRR.h"
#include "Estadisticas.h"

class Simulador {
private:
    Configuracion config;
    GestorMemoria memoria;
    PlanificadorRR planificador;
    Estadisticas stats;
    int velocidadMs;
    bool ejecutando;
    int numeroCiclo;
    void leerControlesEnVivo();

public:
    Simulador(const Configuracion& cfg);
    EstadoCiclo ejecutarUnCiclo();
    const Configuracion& getConfig() const { return config; }
    const GestorMemoria& getMemoria() const { return memoria; }
    const PlanificadorRR& getPlanificador() const { return planificador; }
    const Estadisticas& getStats() const { return stats; }
    void iniciar();
};
#endif