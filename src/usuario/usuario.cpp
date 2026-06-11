#include "usuario.h"
#include <iostream>

using namespace std;

Usuario::Usuario(int id, string nombre, string telefono)
    : id(id), nombre(nombre), telefono(telefono) {}

void Usuario::realizarReserva(Reserva reserva) {
    if (reserva.reservarCancha()) {
        reservas.push_back(reserva);
    }
}

void Usuario::cancelarReserva(int codigoReserva) {
    for (Reserva& reserva : reservas) {
        if (reserva.getCodigo() == codigoReserva) {
            reserva.cancelar();
            return;
        }
    }
}

void Usuario::verMisReservas() const {
    for (const Reserva& reserva : reservas) {
        cout << "Reserva #" << reserva.getCodigo()
             << " - Dia: " << reserva.getDia()
             << " - Hora: " << reserva.getHoraInicio()
             << " - Lugar: " << reserva.getLugar()
             << endl;
    }
}

Reserva* Usuario::buscarReserva(int codigoReserva) {
    for (Reserva& reserva : reservas) {
        if (reserva.getCodigo() == codigoReserva) {
            return &reserva;
        }
    }
    return nullptr;
}

const list<Reserva>& Usuario::getReservas() const {
    return reservas;
}
