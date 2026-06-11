#include "canchas.h"

CanchaFutbol::CanchaFutbol(int id, Predio* predio, float precioBase, float precioLuces, bool conLuces)
    : id(id), predio(predio), precioBase(precioBase), precioLuces(precioLuces), conLuces(conLuces), estado(DISPONIBLE) {}

float CanchaFutbol::calcularPrecio() const {
    return precioBase + (conLuces ? precioLuces : 0);
}

void CanchaFutbol::cambiarEstado(Estado nuevoEstado) { estado = nuevoEstado; }

bool CanchaFutbol::estaDisponible() const { return estado == DISPONIBLE; }

void CanchaFutbol::actualizarPrecioBase(float nuevoPrecio) { precioBase = nuevoPrecio; }

void CanchaFutbol::actualizarPrecioLuces(float nuevoPrecio) { precioLuces = nuevoPrecio; }

int CanchaFutbol::getId() const { return id; }
Predio* CanchaFutbol::getPredio() const { return predio; }
Estado CanchaFutbol::getEstado() const { return estado; }

