
#include "Simulador.h"
#include "InterfazConsola.h"
#include "Portada.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    mostrarPortada(); 

    Configuracion cfg = InterfazConsola::pedirConfiguracion();
    Simulador sim(cfg);
    sim.iniciar();

    std::cout << std::endl << "Presione Enter para ver la pantalla final...";
    std::cin.ignore();
    std::cin.get();

    mostrarSalida();
    return 0;
}