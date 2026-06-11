#pragma once
#include <string>

using namespace std;

class BloqueHorario {
private:
    string dia;
    string horaInicio;
    string horaFin;
public:
    BloqueHorario(string dia, string horaInicio, string horaFin);
    string getDia() const;
    string getHoraInicio() const;
    string getHoraFin() const;
};
