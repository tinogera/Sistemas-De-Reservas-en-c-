#pragma once

using namespace std;

class ServicioAdicional {
public:
    virtual float calcularSubtotal(int cantidad) = 0;
    virtual bool controlDeStock(int cantidad) = 0;
    virtual void agregarStock(int cantidad) = 0;
    virtual void eliminarStock(int cantidad) = 0;
    virtual ~ServicioAdicional() = default;
};
