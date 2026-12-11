#include "Simulador.h"
#include "InterfazConsola.h"
#include "InterfazRaylib.h"
#include "Portada.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    mostrarPortada();
    Configuracion cfg = InterfazConsola::pedirConfiguracion();
    Simulador sim(cfg);
    InterfazRaylib::ejecutar(sim);
    cout << "\nPresione Enter para ver la pantalla final...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    mostrarSalida();
    return 0;
}
