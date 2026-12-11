#ifndef MENU_CONFIG_H
#define MENU_CONFIG_H

#include "Bloque.h"

// Muestra el menu grafico (tematica de tocadiscos) para capturar la configuracion.
// Devuelve true si el usuario presiono INICIAR (y llena 'cfg');
// devuelve false si cerro la ventana sin iniciar.
bool mostrarMenuConfiguracion(Configuracion& cfg);

#endif
