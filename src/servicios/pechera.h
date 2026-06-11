#pragma once
#include <string>
#include "servicioAdicional.h"

using namespace std;

class Pechera : public ServicioAdicional {
private:
    int id;
    float precio;
    int stock;
    string color;
public:
    Pechera(int id, float precio, int stock, string color);
    float calcularSubtotal(int cantidad) override;
    bool controlDeStock(int cantidad) override;
    void agregarStock(int cantidad) override;
    void eliminarStock(int cantidad) override;
    int getId() const;
    float getPrecio() const;
    int getStock() const;
    string getColor() const;
};
