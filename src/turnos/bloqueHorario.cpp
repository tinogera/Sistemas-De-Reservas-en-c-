#include "bloqueHorario.h"

using namespace std;

BloqueHorario::BloqueHorario(string dia, string horaInicio, string horaFin)
    : dia(dia), horaInicio(horaInicio), horaFin(horaFin) {}

string BloqueHorario::getDia() const { return dia; }
string BloqueHorario::getHoraInicio() const { return horaInicio; }
string BloqueHorario::getHoraFin() const { return horaFin; }
