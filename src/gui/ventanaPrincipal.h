#pragma once
#include <list>
#include <vector>
#include <utility>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Int_Input.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Spinner.H>
#include "../predio/predio.h"
#include "../canchas/canchas.h"
#include "../usuario/usuario.h"

using namespace std;

class VentanaPrincipal : public Fl_Window {
private:
    list<Predio>& predios;
    list<CanchaFutbol>& canchas;
    Usuario usuario;
    int proximoCodigo;
    vector<Predio*> prediosIndex;

    Fl_Group* grupoLogin;
    Fl_Int_Input* inputId;
    Fl_Input* inputNombre;
    Fl_Input* inputTelefono;

    Fl_Group* grupoPrincipal;
    Fl_Choice* choicePredio;
    Fl_Hold_Browser* browserCanchas;
    vector<CanchaFutbol*> canchasMostradas;
    Fl_Input* inputDia;
    Fl_Spinner* spinnerHora;
    Fl_Group* grupoServicios;
    vector<pair<int, Fl_Spinner*>> spinnersBotines;
    vector<pair<int, Fl_Spinner*>> spinnersPecheras;
    Fl_Hold_Browser* browserReservas;
    vector<int> codigosMostrados;

    Predio* predioActual();
    void ingresar();
    void confirmarReserva();
    void pagarSeleccionada();
    void cancelarSeleccionada();
    void refrescarCanchas();
    void refrescarServicios();
    void refrescarReservas();

    static void cbIngresar(Fl_Widget* w, void* v);
    static void cbPredio(Fl_Widget* w, void* v);
    static void cbConfirmar(Fl_Widget* w, void* v);
    static void cbPagar(Fl_Widget* w, void* v);
    static void cbCancelar(Fl_Widget* w, void* v);

public:
    VentanaPrincipal(list<Predio>& predios, list<CanchaFutbol>& canchas);
};
