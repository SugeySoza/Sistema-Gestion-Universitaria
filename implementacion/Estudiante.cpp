#include "../cabeceras/Estudiante.h"

using namespace std;

Estudiante::Estudiante(const string& id_, const string& nombre_, const string& carrera_): Persona(id_, nombre_), carrera(carrera_)
{}

Estudiante::~Estudiante() = default;

const string& Estudiante::getCarrera() const { return carrera; }

string Estudiante::tipo() const { return "ESTUDIANTE"; }

string Estudiante::serializar() const
{
    // id|nombre|carrera
    return id + "|" + nombreCompleto + "|" + carrera;
}
