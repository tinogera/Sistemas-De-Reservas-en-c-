CXX = g++
CXXFLAGS = -std=c++17 -Wall -MMD -MP $(shell fltk-config --cxxflags | sed 's/-specs=[^ ]*//g')
LDFLAGS = $(shell fltk-config --ldflags)

SRC = src/servicios/botin.cpp \
      src/servicios/pechera.cpp \
      src/canchas/canchas.cpp \
      src/predio/predio.cpp \
      src/turnos/bloqueHorario.cpp \
      src/turnos/reserva.cpp \
      src/usuario/usuario.cpp \
      src/gui/ventanaPrincipal.cpp \
      src/mai.cpp

OBJ = $(SRC:.cpp=.o)
DEP = $(OBJ:.o=.d)
BIN = reservas

all: $(BIN)

$(BIN): $(OBJ)
	$(CXX) $(OBJ) $(LDFLAGS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJ) $(DEP) $(BIN)

-include $(DEP)

.PHONY: all run clean
