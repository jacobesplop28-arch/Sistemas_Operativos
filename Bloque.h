#ifndef BLOQUE_H
#define BLOQUE_H
#include <string>

const int MEJOR_AJUSTE = 1;
const int PEOR_AJUSTE = 2;

struct Configuracion {
    int algoritmo;
    int memoriaMB;
    int cuantoSistema;
    int tamMaxProceso;
    int cuantoMaxProceso;
};

class Bloque {
public:
    int id;
    int tamano;
    int cuanto;
    int ciclosAtendido;
    Bloque(int _id = 0, int _tam = 0, int _cuanto = 0)
        : id(_id), tamano(_tam), cuanto(_cuanto), ciclosAtendido(0) {}
    bool esHueco() const {
        return id == 0;
    }
    std::string toString() const {
        return "[" + std::to_string(id) + "," +
               std::to_string(tamano) + "," +
               std::to_string(cuanto) + "]";
    }
};

struct ResultadoCPU {
    bool huboProceso;
    Bloque procesoAntesDeResta;
    Bloque procesoDespuesDeResta;
    bool termino;
};

struct EstadoCiclo {
    int numeroCiclo;
    int velocidadMs;
    bool entroProceso;
    Bloque procesoCandidato;
    std::string mapaTrasEntrada;
    bool huboEjecucion;
    Bloque procesoAtendidoPrevio;
    std::string colaRRString;
    bool procesoTermino;
    Bloque procesoDescargado;
    std::string mapaTrasEjecucion;
    bool huboCondensacion;
    std::string mapaTrasCondensacion;
};

#endif