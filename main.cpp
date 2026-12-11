#include "Simulador.h"
#include "InterfazRaylib.h"
#include "MenuConfig.h"
#include "Portada.h"
#include <cstdlib>
#include <ctime>

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    mostrarPortada();

    Configuracion cfg;
    if (!mostrarMenuConfiguracion(cfg)) return 0;   // cerraron la ventana sin iniciar

    Simulador sim(cfg);
    InterfazRaylib::ejecutar(sim);
    return 0;
}
