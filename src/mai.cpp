#include <iostream>
#include <fstream>
#include <sstream>
#include <list>
#include <vector>
#include <string>
#include <cstdlib>
#include <FL/Fl.H>

#include "predio/predio.h"
#include "canchas/canchas.h"
#include "gui/ventanaPrincipal.h"

using namespace std;

list<vector<string>> leerArchivo(const string& ruta) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        cerr << "Error: no se pudo abrir " << ruta << endl;
        exit(1);
    }
    list<vector<string>> registros;
    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty() || linea[0] == '#') continue;
        vector<string> campos;
        stringstream ss(linea);
        string campo;
        while (getline(ss, campo, ';')) {
            campos.push_back(campo);
        }
        registros.push_back(campos);
    }
    return registros;
}

list<Predio> cargarPredios(const string& ruta) {
    list<Predio> predios;
    for (vector<string>& c : leerArchivo(ruta)) {
        predios.emplace_back(stoi(c[0]), c[1], c[2], c[3]);
    }
    if (predios.empty()) {
        cerr << "Error: " << ruta << " no contiene ningun predio" << endl;
        exit(1);
    }
    return predios;
}

void cargarBotines(const string& ruta, list<Predio>& predios) {
    for (vector<string>& c : leerArchivo(ruta)) {
        for (Predio& predio : predios) {
            predio.agregarBotin(Botin(stoi(c[0]), stof(c[1]), stoi(c[2])));
        }
    }
}

void cargarPecheras(const string& ruta, list<Predio>& predios) {
    for (vector<string>& c : leerArchivo(ruta)) {
        for (Predio& predio : predios) {
            predio.agregarPechera(Pechera(stoi(c[0]), stof(c[1]), stoi(c[2]), c[3]));
        }
    }
}

Predio* buscarPredio(list<Predio>& predios, int id) {
    for (Predio& predio : predios) {
        if (predio.getId() == id) return &predio;
    }
    return nullptr;
}

list<CanchaFutbol> cargarCanchas(const string& ruta, list<Predio>& predios) {
    list<CanchaFutbol> canchas;
    for (vector<string>& c : leerArchivo(ruta)) {
        Predio* predio = buscarPredio(predios, stoi(c[1]));
        if (predio == nullptr) {
            cerr << "Error: la cancha " << c[0]
                 << " referencia un predio inexistente (" << c[1] << ")" << endl;
            exit(1);
        }
        canchas.emplace_back(stoi(c[0]), predio, stof(c[2]), stof(c[3]), stoi(c[4]) == 1);
    }
    return canchas;
}

int main() {
    list<Predio> predios = cargarPredios("data/predio.txt");
    cargarBotines("data/botines.txt", predios);
    cargarPecheras("data/pecheras.txt", predios);
    list<CanchaFutbol> canchas = cargarCanchas("data/canchas.txt", predios);

    VentanaPrincipal ventana(predios, canchas);
    ventana.show();
    return Fl::run();
}
