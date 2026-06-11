#include "pechera.h"

using namespace std;

Pechera::Pechera(int id, float precio, int stock, string color)
    : id(id), precio(precio), stock(stock), color(color) {}

float Pechera::calcularSubtotal(int cantidad) {
    return precio * cantidad;
}

bool Pechera::controlDeStock(int cantidad) {
    return stock >= cantidad;
}

void Pechera::agregarStock(int cantidad) {
    stock += cantidad;
}

void Pechera::eliminarStock(int cantidad) {
    if (controlDeStock(cantidad)) {
        stock -= cantidad;
    }
}

int Pechera::getId() const { return id; }
float Pechera::getPrecio() const { return precio; }
int Pechera::getStock() const { return stock; }
string Pechera::getColor() const { return color; }
