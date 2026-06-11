#pragma once
#include <string>
#include <list>
#include <utility>
#include "../enums.h"
#include "../canchas/canchas.h"
#include "../servicios/botin.h"
#include "../servicios/pechera.h"

using namespace std;

class Predio {
private:
    int id;
    string nombre;
    string direccion;
    string telefono;
    list<Botin> botines;
    list<Pechera> pecheras;
public:
    Predio(int id, string nombre, string direccion, string telefono);
    list<CanchaFutbol*> obtenerCanchasDisponibles(list<CanchaFutbol>& canchas);
    float calcularPrecioCancha(CanchaFutbol* cancha);
    void cambiarEstadoCancha(CanchaFutbol* cancha, Estado nuevoEstado);
    void agregarBotin(Botin botin);
    void agregarPechera(Pechera pechera);
    void agregarStockBotines(int id, int cantidad);
    void sacarStockBotines(int id, int cantidad);
    void agregarStockPecheras(int id, int cantidad);
    void sacarStockPecheras(int id, int cantidad);
    float calcularSubPrecio(list<pair<int,int>> botinesSelec, list<pair<int,int>> pecherasSelec);
    bool hayStockBotin(int id, int cantidad);
    bool hayStockPechera(int id, int cantidad);
    list<pair<int,string>> listarBotines() const;
    list<pair<int,string>> listarPecheras() const;
    int getId() const;
    string getNombre() const;
    string getDireccion() const;
    string getTelefono() const;
};
