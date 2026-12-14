# Simulador de Memoria y Round Robin

Proyecto de la materia de **Sistemas Operativos** (Equipo 10). Es un simulador de **gestión de memoria** (algoritmos de **Mejor Ajuste** y **Peor Ajuste**) junto con un **planificador de CPU Round Robin**, con una interfaz gráfica hecha con la biblioteca [raylib](https://www.raylib.com/) y ambientada en un tocadiscos: el disco que gira es la CPU y la aguja marca el proceso en ejecución.

Está programado en **C++17**.

## Qué hace

- Simula una memoria de **1, 4 u 8 MB** dividida en bloques (procesos y huecos).
- Coloca los procesos con **Mejor Ajuste** (el hueco que deja menos sobrante) o **Peor Ajuste** (el hueco más grande).
- Planifica la CPU con **Round Robin**: cada turno resta el cuanto del sistema al proceso; si no termina, regresa al final de la cola.
- Genera procesos de forma **aleatoria y automática**, siempre con uno listo para entrar.
- Libera la memoria de los procesos que terminan y **condensa los huecos** contiguos.
- Muestra en todo momento la memoria, la lista de procesos, el proceso en ejecución y un historial de ciclos.
- El usuario controla la **velocidad** y decide cuándo **detener** la simulación.
- Al terminar muestra las **estadísticas** en una pantalla llamada *Cara B*.

## Requisitos

1. **Windows** (el proyecto está configurado para este sistema; el Makefile también tiene una rama para Linux).
2. **Compilador g++ de MinGW-w64** (por ejemplo WinLibs, w64devkit o MSYS2 UCRT64) con soporte para C++17.
3. **mingw32-make** (viene con los compiladores anteriores).
4. **raylib** compilada para MinGW-w64.
5. **Visual Studio Code** (opcional, se usa solo como editor y terminal).

## Instalación de raylib

Descarga raylib desde su página oficial en alguna de estas formas:

- **Instalador oficial para Windows.** Deja raylib en `C:\raylib`, con las fuentes en `C:\raylib\raylib\src`. Esa es la ruta que el Makefile usa por defecto.
- **Paquete `raylib-X.X_win64_mingw-w64.zip`** (sección *Releases* en GitHub). Al descomprimirlo quedan las carpetas `include` (con `raylib.h`) y `lib` (con `libraylib.a`). En este caso hay que indicar las rutas al compilar (ver abajo).

No uses el paquete `msvc16`: es para Visual Studio, no para g++.

## Cómo compilar

Abre una terminal en la carpeta del proyecto (en VS Code: *Terminal > Nueva terminal*) y ejecuta:

```
mingw32-make
```

Esto genera el archivo **`simulador.exe`**.

Si raylib está en otra ruta, indícala en el mismo comando, sin editar el Makefile:

```
mingw32-make RAYLIB_INC=C:/raylib/include RAYLIB_LIB=C:/raylib/lib
```

- `RAYLIB_INC`: carpeta donde está `raylib.h`.
- `RAYLIB_LIB`: carpeta donde está `libraylib.a`.

Para borrar el ejecutable generado:

```
mingw32-make clean
```

## Cómo ejecutar

```
./simulador.exe
```

También puedes abrirlo con doble clic desde el Explorador de archivos. El programa no necesita archivos externos (ni fuentes ni imágenes).

## Cómo se usa

### 1. Portada
Aparece una portada inspirada en la carátula de *Abbey Road*. Presiona **ENTER** para continuar.

### 2. Menú de configuración
Se capturan los parámetros de la simulación:

| Parámetro | Valores permitidos |
|---|---|
| Algoritmo de memoria | Mejor Ajuste o Peor Ajuste |
| Tamaño de memoria | 1, 4 u 8 MB |
| Cuanto del sistema | 1 a 9999 |
| Tamaño máximo de proceso | 1 KB hasta el tamaño de la memoria elegida |
| Cuanto máximo por proceso | 1 a 9999 |

- Si un campo no es válido se marca en rojo y el botón **INICIAR SIMULACION** queda bloqueado.
- Se maneja con el mouse o con el teclado: **TAB** o **↑/↓** cambian de campo, **←/→** ajustan el valor, **SHIFT** ajusta de 10 en 10, **ENTER** avanza al siguiente campo y, estando en el botón, inicia.

Los procesos se generan con un tamaño aleatorio entre **32 KB** (tamaño mínimo de proceso) y el tamaño máximo configurado, y con un cuanto aleatorio entre 1 y el cuanto máximo.

### 3. Pantalla de simulación

- **Memoria** (arriba a la izquierda): 384 celdas; cada una representa una fracción de la memoria total. Se encienden de abajo hacia arriba con un color por proceso. Al pasar el mouse sobre una celda se ve el id, el tamaño y el cuanto del proceso.
- **Tabla de memoria**: bloques en formato `P(id) tamaño(KB) q(cuanto)` y los huecos como *libre*.
- **Tocadiscos y Proceso en ejecución**: el disco gira y la aguja baja cuando hay un proceso en CPU; el panel muestra su id, tamaño, cuanto antes y después del turno y su estado.
- **Round Robin** (derecha): configuración actual, resultado del ciclo anterior (entró o quedó en espera), siguiente candidato a entrar y la lista de procesos listos; el borde blanco marca al que sigue en la CPU.
- **Historial**: los últimos ciclos con proceso atendido, cuanto restante y estado.
- **Ciclo y velocidad**: número de ciclo, velocidad actual y barra de avance.

### 4. Controles durante la simulación

| Acción | Tecla o botón |
|---|---|
| Más rápido | `+` o botón **[+] Rapido** |
| Más lento | `-` o botón **[-] Lento** |
| Pausa / reanudar | `Espacio` o botón **[Esp] Pausa** |
| Terminar la simulación | `Q`, `Esc` o botón **[Q] Salir** |
| Desplazar listas largas | Rueda del mouse sobre la tabla o la lista RR |

La velocidad va de **200 a 5000 ms por ciclo**, en pasos de 200 (inicia en 1000 ms). La simulación no termina sola: la detiene el usuario.

### 5. Estadísticas (Cara B)
Al salir se muestra un resumen con:

- Ciclos totales ejecutados.
- Procesos terminados.
- Ocupación media de memoria (%).
- Turnos medios por proceso.

Se cierra con **ENTER**, **Espacio**, **Q** o **Esc**.

## Cómo funciona un ciclo

1. El proceso candidato intenta entrar a memoria con el algoritmo elegido. Si no hay un hueco suficiente, espera al siguiente ciclo. Cuando entra, se genera el siguiente candidato.
2. La CPU atiende al primer proceso de la cola: le resta el cuanto del sistema.
3. Si su cuanto llega a cero, termina: se libera su bloque (queda como hueco) y se condensan los huecos contiguos. Si no, regresa al final de la cola.
4. Se registran las estadísticas del ciclo.

Notación de bloques: `[id, tamaño, cuanto]`. Un proceso es, por ejemplo, `[1,300,10]`; un hueco tiene id 0, por ejemplo `[0,96,0]`.

## Estructura del proyecto

| Archivo | Función |
|---|---|
| `main.cpp` | Punto de entrada: portada, menú, simulación. |
| `Bloque.h` | Estructura de procesos y huecos, configuración y estado de un ciclo. |
| `GestorMemoria.h/.cpp` | Lista de bloques, Mejor y Peor Ajuste, liberación y condensación de huecos. |
| `PlanificadorRR.h/.cpp` | Generación aleatoria de procesos y planificación Round Robin. |
| `Estadisticas.h/.cpp` | Acumulación y cálculo de las estadísticas. |
| `Simulador.h/.cpp` | Coordina memoria, planificador y estadísticas en cada ciclo. |
| `InterfazRaylib.h/.cpp` | Interfaz gráfica de la simulación y pantalla Cara B. |
| `MenuConfig.h/.cpp` | Menú gráfico de configuración. |
| `Portada.h/.cpp` | Portada de Abbey Road. |
| `InterfazConsola.h/.cpp` | Módulo de interfaz en modo texto. |
| `Makefile` | Compilación con `mingw32-make`. |

## Solución de problemas

- **`raylib.h: No such file or directory`**: la ruta de `RAYLIB_INC` es incorrecta. Busca dónde quedó `raylib.h` y pásala en el comando.
- **`cannot find -lraylib`**: la ruta de `RAYLIB_LIB` es incorrecta, o descargaste la versión equivocada de raylib (debe ser la de MinGW-w64).
- **`undefined reference to ...`**: faltan bibliotecas de enlace. Las necesarias en Windows son `-lraylib -lopengl32 -lgdi32 -lwinmm` (ya están en el Makefile).
- **`version control conflict marker in file`**: quedaron marcadores de Git (`<<<<<<<`, `=======`, `>>>>>>>`) sin resolver en algún archivo. Edita el archivo, conserva la versión correcta y borra esas líneas.
- **Error de DLL faltante al abrir el `.exe`**: abre el programa desde la terminal donde funciona el compilador, o copia junto al `.exe` las DLL del compilador (`libstdc++-6.dll`, `libgcc_s_seh-1.dll` y `libwinpthread-1.dll`, de la carpeta `bin` de tu MinGW-w64).

## Documentación adicional

Para más detalles sobre la operación del simulador, consulta el manual de usuario que acompaña al proyecto.
