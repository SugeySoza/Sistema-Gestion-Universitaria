#include "../cabeceras/Profesor.h"

using namespace std;

Profesor::Profesor(const string& id_, const string& nombre_, const string& depto_) : Persona(id_, nombre_), departamento(depto_)
{}

Profesor::~Profesor() = default;

const string& Profesor::getDepartamento() const { return departamento; }

string Profesor::tipo() const { return "PROFESOR"; }

string Profesor::serializar() const
{
    // id|nombre|departamento
    return id + "|" + nombreCompleto + "|" + departamento;
}
