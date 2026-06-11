#include "predio.h"

using namespace std;

Predio::Predio(int id, string nombre, string direccion, string telefono)
    : id(id), nombre(nombre), direccion(direccion), telefono(telefono) {}

list<CanchaFutbol*> Predio::obtenerCanchasDisponibles(list<CanchaFutbol>& canchas) {
    list<CanchaFutbol*> disponibles;
    for (CanchaFutbol& cancha : canchas) {
        if (cancha.estaDisponible()) {
            disponibles.push_back(&cancha);
        }
    }
    return disponibles;
}

float Predio::calcularPrecioCancha(CanchaFutbol* cancha) {
    return cancha->calcularPrecio();
}

void Predio::cambiarEstadoCancha(CanchaFutbol* cancha, Estado nuevoEstado) {
    cancha->cambiarEstado(nuevoEstado);
}

void Predio::agregarBotin(Botin botin) {
    botines.push_back(botin);
}

void Predio::agregarPechera(Pechera pechera) {
    pecheras.push_back(pechera);
}

void Predio::agregarStockBotines(int id, int cantidad) {
    for (Botin& botin : botines) {
        if (botin.getId() == id) {
            botin.agregarStock(cantidad);
            return;
        }
    }
}

void Predio::sacarStockBotines(int id, int cantidad) {
    for (Botin& botin : botines) {
        if (botin.getId() == id) {
            botin.eliminarStock(cantidad);
            return;
        }
    }
}

void Predio::agregarStockPecheras(int id, int cantidad) {
    for (Pechera& pechera : pecheras) {
        if (pechera.getId() == id) {
            pechera.agregarStock(cantidad);
            return;
        }
    }
}

void Predio::sacarStockPecheras(int id, int cantidad) {
    for (Pechera& pechera : pecheras) {
        if (pechera.getId() == id) {
            pechera.eliminarStock(cantidad);
            return;
        }
    }
}

float Predio::calcularSubPrecio(list<pair<int,int>> botinesSelec, list<pair<int,int>> pecherasSelec) {
    float subtotal = 0;
    for (const pair<int,int>& seleccion : botinesSelec) {
        for (Botin& botin : botines) {
            if (botin.getId() == seleccion.first && botin.controlDeStock(seleccion.second)) {
                subtotal += botin.calcularSubtotal(seleccion.second);
            }
        }
    }
    for (const pair<int,int>& seleccion : pecherasSelec) {
        for (Pechera& pechera : pecheras) {
            if (pechera.getId() == seleccion.first && pechera.controlDeStock(seleccion.second)) {
                subtotal += pechera.calcularSubtotal(seleccion.second);
            }
        }
    }
    return subtotal;
}

bool Predio::hayStockBotin(int id, int cantidad) {
    for (Botin& botin : botines) {
        if (botin.getId() == id) {
            return botin.controlDeStock(cantidad);
        }
    }
    return false;
}

bool Predio::hayStockPechera(int id, int cantidad) {
    for (Pechera& pechera : pecheras) {
        if (pechera.getId() == id) {
            return pechera.controlDeStock(cantidad);
        }
    }
    return false;
}

list<pair<int,string>> Predio::listarBotines() const {
    list<pair<int,string>> lista;
    for (const Botin& botin : botines) {
        lista.push_back({botin.getId(),
            "Botin " + to_string(botin.getId()) +
            " - $" + to_string((int)botin.getPrecio()) +
            " - stock: " + to_string(botin.getStock())});
    }
    return lista;
}

list<pair<int,string>> Predio::listarPecheras() const {
    list<pair<int,string>> lista;
    for (const Pechera& pechera : pecheras) {
        lista.push_back({pechera.getId(),
            "Pechera " + to_string(pechera.getId()) +
            " (" + pechera.getColor() + ")" +
            " - $" + to_string((int)pechera.getPrecio()) +
            " - stock: " + to_string(pechera.getStock())});
    }
    return lista;
}

int Predio::getId() const { return id; }
string Predio::getNombre() const { return nombre; }
string Predio::getDireccion() const { return direccion; }
string Predio::getTelefono() const { return telefono; }
