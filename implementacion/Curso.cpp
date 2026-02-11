#include "../cabeceras/Curso.h"
#include "../cabeceras/Profesor.h"

using namespace std;

Curso::Curso(const string& codigo_, const string& nombre_, Profesor* prof_): codigo(codigo_), nombre(nombre_), profesorAsignado(prof_)
{}
Curso::~Curso() = default;
const string& Curso::getCodigo() const { return codigo; }
const string& Curso::getNombre() const { return nombre; }
Profesor* Curso::getProfesorAsignado() const { return profesorAsignado; }

string Curso::serializar() const
{
    // codigo|nombre|idProfesor
    string idProf = (profesorAsignado ? profesorAsignado->getId() : "");
    return codigo + "|" + nombre + "|" + idProf;
}
