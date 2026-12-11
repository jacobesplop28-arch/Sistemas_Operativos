CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SRC      = main.cpp Simulador.cpp GestorMemoria.cpp PlanificadorRR.cpp Estadisticas.cpp InterfazConsola.cpp InterfazRaylib.cpp Portada.cpp

ifeq ($(OS),Windows_NT)
	CXXFLAGS += -IC:/raylib/raylib/src
	TARGET    = simulador.exe
	LIBS      = -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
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