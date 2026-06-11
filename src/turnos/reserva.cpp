#include "reserva.h"

using namespace std;

Reserva::Reserva(int codigoReserva, Predio* predio, CanchaFutbol* cancha, BloqueHorario bloque)
    : codigoReserva(codigoReserva), precio(0), estado(DISPONIBLE),
      predio(predio), cancha(cancha), bloque(bloque) {}

bool Reserva::reservarCancha() {
    if (!cancha->estaDisponible()) {
        return false;
    }
    predio->cambiarEstadoCancha(cancha, RESERVADO);
    estado = RESERVADO;
    return true;
}

float Reserva::calcularTotal(list<pair<int,int>> botinesSelec, list<pair<int,int>> pecherasSelec) {
    precio = predio->calcularPrecioCancha(cancha) + predio->calcularSubPrecio(botinesSelec, pecherasSelec);
    return precio;
}

void Reserva::pagar() {
    if (estado == RESERVADO) {
        estado = PAGADO;
        predio->cambiarEstadoCancha(cancha, PAGADO);
    }
}

void Reserva::cancelar() {
    predio->cambiarEstadoCancha(cancha, DISPONIBLE);
    estado = CANCELADO;
}

int Reserva::getCodigo() const { return codigoReserva; }
Estado Reserva::getEstado() const { return estado; }
string Reserva::getDia() const { return bloque.getDia(); }
string Reserva::getHoraInicio() const { return bloque.getHoraInicio(); }
string Reserva::getLugar() const { return predio->getNombre(); }
