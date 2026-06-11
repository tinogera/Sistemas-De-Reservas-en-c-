#pragma once
#include "../enums.h"

using namespace std;

class Predio;

class CanchaFutbol {
private:
    int id;
    Predio* predio;
    float precioBase;
    float precioLuces;
    bool conLuces;
    Estado estado;
public:
    CanchaFutbol(int id, Predio* predio, float precioBase, float precioLuces, bool conLuces);
    float calcularPrecio() const;
    void cambiarEstado(Estado nuevoEstado);
    bool estaDisponible() const;
    void actualizarPrecioBase(float nuevoPrecio);
    void actualizarPrecioLuces(float nuevoPrecio);
    int getId() const;
    Predio* getPredio() const;
    Estado getEstado() const;
};
