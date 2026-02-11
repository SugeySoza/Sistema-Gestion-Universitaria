#include "../cabeceras/Persona.h"

using namespace std;

Persona::Persona(const string& id_, const string& nombre_) : id(id_), nombreCompleto(nombre_)
{}

Persona::~Persona() = default;

const string& Persona::getId() const
{
    return id;
}

const string& Persona::getNombreCompleto() const
{
    return nombreCompleto;
}

void Persona::setNombreCompleto(const string& nuevoNombreCompleto)
{
    nombreCompleto = nuevoNombreCompleto;
}
