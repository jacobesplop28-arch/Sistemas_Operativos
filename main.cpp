
#include "Simulador.h"
#include "InterfazConsola.h"
<<<<<<< HEAD
#include "InterfazRaylib.h"
=======
>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
#include "Portada.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

int main() {
<<<<<<< HEAD
    srand(static_cast<unsigned int>(time(nullptr)));
    mostrarPortada();
    Configuracion cfg = InterfazConsola::pedirConfiguracion();
    Simulador sim(cfg);
    InterfazRaylib::ejecutar(sim);
    cout << "\nPresione Enter para ver la pantalla final...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
=======
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    mostrarPortada(); 

    Configuracion cfg = InterfazConsola::pedirConfiguracion();
    Simulador sim(cfg);
    sim.iniciar();

    std::cout << std::endl << "Presione Enter para ver la pantalla final...";
    std::cin.ignore();
    std::cin.get();

>>>>>>> 5f9fa525478040af780efaa6a4ba65dcb97f5192
    mostrarSalida();
    return 0;
}