#include "botin.h"

using namespace std;

Botin::Botin(int id, float precio, int stock)
    : id(id), precio(precio), stock(stock) {}

float Botin::calcularSubtotal(int cantidad) {
    return precio * cantidad;
}

bool Botin::controlDeStock(int cantidad) {
    return stock >= cantidad;
}

void Botin::agregarStock(int cantidad) {
    stock += cantidad;
}

void Botin::eliminarStock(int cantidad) {
    if (controlDeStock(cantidad)) {
        stock -= cantidad;
    }
}

int Botin::getId() const { return id; }
float Botin::getPrecio() const { return precio; }
int Botin::getStock() const { return stock; }
