#pragma once
#include <string>
#include <list>
#include <utility>
#include "../enums.h"
#include "../predio/predio.h"
#include "../canchas/canchas.h"
#include "bloqueHorario.h"

using namespace std;

class Reserva {
private:
    int codigoReserva;
    float precio;
    Estado estado;
    Predio* predio;
    CanchaFutbol* cancha;
    BloqueHorario bloque;
public:
    Reserva(int codigoReserva, Predio* predio, CanchaFutbol* cancha, BloqueHorario bloque);
    bool reservarCancha();
    float calcularTotal(list<pair<int,int>> botinesSelec, list<pair<int,int>> pecherasSelec);
    void pagar();
    void cancelar();
    int getCodigo() const;
    Estado getEstado() const;
    string getDia() const;
    string getHoraInicio() const;
    string getLugar() const;
};
