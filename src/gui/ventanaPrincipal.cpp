#include "ventanaPrincipal.h"
#include <string>
#include <cstdlib>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <FL/fl_ask.H>
#include "../turnos/reserva.h"
#include "../turnos/bloqueHorario.h"

using namespace std;

static string estadoATexto(Estado estado) {
    switch (estado) {
        case DISPONIBLE: return "DISPONIBLE";
        case RESERVADO: return "RESERVADO";
        case PAGADO: return "PAGADO";
        case CANCELADO: return "CANCELADO";
    }
    return "";
}

VentanaPrincipal::VentanaPrincipal(list<Predio>& predios, list<CanchaFutbol>& canchas)
    : Fl_Window(720, 520, "Sistema de Reservas"),
      predios(predios), canchas(canchas), usuario(0, "", ""), proximoCodigo(100) {

    grupoLogin = new Fl_Group(0, 0, 720, 520);
    inputId = new Fl_Int_Input(290, 160, 180, 30, "Id:");
    inputNombre = new Fl_Input(290, 210, 180, 30, "Nombre:");
    inputTelefono = new Fl_Input(290, 260, 180, 30, "Telefono:");
    Fl_Button* botonIngresar = new Fl_Button(290, 320, 180, 35, "Ingresar");
    botonIngresar->callback(cbIngresar, this);
    grupoLogin->end();

    grupoPrincipal = new Fl_Group(0, 0, 720, 520);
    Fl_Tabs* tabs = new Fl_Tabs(10, 10, 700, 500);

    Fl_Group* tabReserva = new Fl_Group(10, 35, 700, 475, "Nueva reserva");
    choicePredio = new Fl_Choice(120, 60, 240, 25, "Predio:");
    for (Predio& predio : predios) {
        prediosIndex.push_back(&predio);
        choicePredio->add(predio.getNombre().c_str());
    }
    choicePredio->value(0);
    choicePredio->callback(cbPredio, this);

    browserCanchas = new Fl_Hold_Browser(120, 100, 240, 150, "Canchas:");
    inputDia = new Fl_Input(120, 280, 140, 25, "Dia:");
    spinnerHora = new Fl_Spinner(330, 280, 60, 25, "Hora:");
    spinnerHora->minimum(0);
    spinnerHora->maximum(23);
    spinnerHora->value(18);
    spinnerHora->format("%.0f");

    grupoServicios = new Fl_Group(400, 60, 300, 340, "Servicios:");
    grupoServicios->align(FL_ALIGN_TOP_LEFT);
    grupoServicios->end();

    Fl_Button* botonConfirmar = new Fl_Button(120, 330, 240, 35, "Confirmar reserva");
    botonConfirmar->callback(cbConfirmar, this);
    tabReserva->end();

    Fl_Group* tabMisReservas = new Fl_Group(10, 35, 700, 475, "Mis reservas");
    browserReservas = new Fl_Hold_Browser(30, 60, 520, 380);
    Fl_Button* botonPagar = new Fl_Button(570, 60, 120, 30, "Pagar");
    botonPagar->callback(cbPagar, this);
    Fl_Button* botonCancelar = new Fl_Button(570, 100, 120, 30, "Cancelar");
    botonCancelar->callback(cbCancelar, this);
    tabMisReservas->end();

    tabs->end();
    grupoPrincipal->end();
    grupoPrincipal->hide();
    end();
}

Predio* VentanaPrincipal::predioActual() {
    return prediosIndex[choicePredio->value()];
}

void VentanaPrincipal::ingresar() {
    string idTexto = inputId->value();
    string nombre = inputNombre->value();
    string telefono = inputTelefono->value();
    if (idTexto.empty() || nombre.empty() || telefono.empty()) {
        fl_alert("Complete todos los campos.");
        return;
    }
    usuario = Usuario(atoi(idTexto.c_str()), nombre, telefono);
    grupoLogin->hide();
    grupoPrincipal->show();
    refrescarCanchas();
    refrescarServicios();
    refrescarReservas();
}

void VentanaPrincipal::refrescarCanchas() {
    browserCanchas->clear();
    canchasMostradas.clear();
    Predio* predio = predioActual();
    for (CanchaFutbol* cancha : predio->obtenerCanchasDisponibles(canchas)) {
        if (cancha->getPredio() == predio) {
            string texto = "Cancha " + to_string(cancha->getId()) +
                           " - $" + to_string((int)predio->calcularPrecioCancha(cancha));
            browserCanchas->add(texto.c_str());
            canchasMostradas.push_back(cancha);
        }
    }
}

void VentanaPrincipal::refrescarServicios() {
    Predio* predio = predioActual();
    grupoServicios->clear();
    spinnersBotines.clear();
    spinnersPecheras.clear();
    grupoServicios->begin();
    int y = grupoServicios->y() + 10;
    for (const pair<int,string>& servicio : predio->listarBotines()) {
        Fl_Box* etiqueta = new Fl_Box(405, y, 215, 22);
        etiqueta->copy_label(servicio.second.c_str());
        etiqueta->align(FL_ALIGN_INSIDE | FL_ALIGN_LEFT);
        Fl_Spinner* spinner = new Fl_Spinner(625, y, 65, 22);
        spinner->minimum(0);
        spinner->maximum(99);
        spinner->value(0);
        spinner->format("%.0f");
        spinnersBotines.push_back({servicio.first, spinner});
        y += 30;
    }
    for (const pair<int,string>& servicio : predio->listarPecheras()) {
        Fl_Box* etiqueta = new Fl_Box(405, y, 215, 22);
        etiqueta->copy_label(servicio.second.c_str());
        etiqueta->align(FL_ALIGN_INSIDE | FL_ALIGN_LEFT);
        Fl_Spinner* spinner = new Fl_Spinner(625, y, 65, 22);
        spinner->minimum(0);
        spinner->maximum(99);
        spinner->value(0);
        spinner->format("%.0f");
        spinnersPecheras.push_back({servicio.first, spinner});
        y += 30;
    }
    grupoServicios->end();
    grupoServicios->redraw();
    redraw();
}

void VentanaPrincipal::refrescarReservas() {
    browserReservas->clear();
    codigosMostrados.clear();
    for (const Reserva& reserva : usuario.getReservas()) {
        string texto = "#" + to_string(reserva.getCodigo()) +
                       " - " + reserva.getDia() +
                       " " + reserva.getHoraInicio() +
                       " - " + reserva.getLugar() +
                       " - " + estadoATexto(reserva.getEstado());
        browserReservas->add(texto.c_str());
        codigosMostrados.push_back(reserva.getCodigo());
    }
}

void VentanaPrincipal::confirmarReserva() {
    int fila = browserCanchas->value();
    string dia = inputDia->value();
    if (fila == 0) {
        fl_alert("Seleccione una cancha.");
        return;
    }
    if (dia.empty()) {
        fl_alert("Ingrese el dia.");
        return;
    }
    Predio* predio = predioActual();
    CanchaFutbol* cancha = canchasMostradas[fila - 1];

    list<pair<int,int>> botinesSelec;
    for (pair<int, Fl_Spinner*>& seleccion : spinnersBotines) {
        int cantidad = (int)seleccion.second->value();
        if (cantidad == 0) continue;
        if (!predio->hayStockBotin(seleccion.first, cantidad)) {
            fl_alert("No hay stock suficiente del botin %d.", seleccion.first);
            return;
        }
        botinesSelec.push_back({seleccion.first, cantidad});
    }
    list<pair<int,int>> pecherasSelec;
    for (pair<int, Fl_Spinner*>& seleccion : spinnersPecheras) {
        int cantidad = (int)seleccion.second->value();
        if (cantidad == 0) continue;
        if (!predio->hayStockPechera(seleccion.first, cantidad)) {
            fl_alert("No hay stock suficiente de la pechera %d.", seleccion.first);
            return;
        }
        pecherasSelec.push_back({seleccion.first, cantidad});
    }

    int hora = (int)spinnerHora->value();
    BloqueHorario bloque(dia, to_string(hora) + ":00", to_string((hora + 1) % 24) + ":00");
    Reserva reserva(proximoCodigo, predio, cancha, bloque);
    float total = reserva.calcularTotal(botinesSelec, pecherasSelec);
    usuario.realizarReserva(reserva);

    for (const pair<int,int>& seleccion : botinesSelec) {
        predio->sacarStockBotines(seleccion.first, seleccion.second);
    }
    for (const pair<int,int>& seleccion : pecherasSelec) {
        predio->sacarStockPecheras(seleccion.first, seleccion.second);
    }

    fl_message("Reserva #%d confirmada en %s.\nTotal: $%d",
               proximoCodigo, predio->getNombre().c_str(), (int)total);
    proximoCodigo++;
    inputDia->value("");
    refrescarCanchas();
    refrescarServicios();
    refrescarReservas();
}

void VentanaPrincipal::pagarSeleccionada() {
    int fila = browserReservas->value();
    if (fila == 0) {
        fl_alert("Seleccione una reserva.");
        return;
    }
    Reserva* reserva = usuario.buscarReserva(codigosMostrados[fila - 1]);
    if (reserva == nullptr) return;
    Estado estadoPrevio = reserva->getEstado();
    reserva->pagar();
    if (estadoPrevio == RESERVADO) {
        fl_message("Reserva #%d pagada.", reserva->getCodigo());
    } else {
        fl_alert("La reserva debe estar en estado RESERVADO para pagarse.");
    }
    refrescarReservas();
}

void VentanaPrincipal::cancelarSeleccionada() {
    int fila = browserReservas->value();
    if (fila == 0) {
        fl_alert("Seleccione una reserva.");
        return;
    }
    int codigo = codigosMostrados[fila - 1];
    usuario.cancelarReserva(codigo);
    fl_message("Reserva #%d cancelada.", codigo);
    refrescarReservas();
    refrescarCanchas();
}

void VentanaPrincipal::cbIngresar(Fl_Widget*, void* v) {
    ((VentanaPrincipal*)v)->ingresar();
}

void VentanaPrincipal::cbPredio(Fl_Widget*, void* v) {
    VentanaPrincipal* ventana = (VentanaPrincipal*)v;
    ventana->refrescarCanchas();
    ventana->refrescarServicios();
}

void VentanaPrincipal::cbConfirmar(Fl_Widget*, void* v) {
    ((VentanaPrincipal*)v)->confirmarReserva();
}

void VentanaPrincipal::cbPagar(Fl_Widget*, void* v) {
    ((VentanaPrincipal*)v)->pagarSeleccionada();
}

void VentanaPrincipal::cbCancelar(Fl_Widget*, void* v) {
    ((VentanaPrincipal*)v)->cancelarSeleccionada();
}
