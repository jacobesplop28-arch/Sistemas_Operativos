CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SRC      = main.cpp Simulador.cpp GestorMemoria.cpp PlanificadorRR.cpp Estadisticas.cpp InterfazConsola.cpp InterfazRaylib.cpp MenuConfig.cpp Portada.cpp

# Rutas de raylib (se pueden cambiar desde la terminal sin editar este archivo):
#   mingw32-make RAYLIB_INC=C:/raylib/include RAYLIB_LIB=C:/raylib/lib
RAYLIB_INC ?= C:/raylib/raylib/src
RAYLIB_LIB ?= C:/raylib/raylib/src

ifeq ($(OS),Windows_NT)
	CXXFLAGS += -I$(RAYLIB_INC)
	TARGET    = simulador.exe
	LIBS      = -L$(RAYLIB_LIB) -lraylib -lopengl32 -lgdi32 -lwinmm
	CLEAN     = del /Q $(TARGET) 2>nul || exit 0
else
	TARGET    = simulador
	LIBS      = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
	CLEAN     = rm -f $(TARGET)
endif

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LIBS)

clean:
	$(CLEAN)
