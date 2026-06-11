#pragma once
#include <string>
#include <list>
#include "../turnos/reserva.h"

using namespace std;

class Usuario {
private:
    int id;
    string nombre;
    string telefono;
    list<Reserva> reservas;
public:
    Usuario(int id, string nombre, string telefono);
    void realizarReserva(Reserva reserva);
    void cancelarReserva(int codigoReserva);
    Reserva* buscarReserva(int codigoReserva);
    const list<Reserva>& getReservas() const;
    void verMisReservas() const;
};
