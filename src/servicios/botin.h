#pragma once
#include "servicioAdicional.h"

using namespace std;

class Botin : public ServicioAdicional {
private:
    int id;
    float precio;
    int stock;
public:
    Botin(int id, float precio, int stock);
    float calcularSubtotal(int cantidad) override;
    bool controlDeStock(int cantidad) override;
    void agregarStock(int cantidad) override;
    void eliminarStock(int cantidad) override;
    int getId() const;
    float getPrecio() const;
    int getStock() const;
};
