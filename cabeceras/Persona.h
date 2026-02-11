#ifndef PERSONA_H
#define PERSONA_H
#include <string>

using namespace std;

class Persona
{
protected:
    string id;           // id (cédula o carné)
    string nombreCompleto; // Nombre de la persona

public:
    Persona(const string& id_, const string& nombre_);
    // Constructor base
    virtual ~Persona();
    const string& getId() const;             //  identificador
    const string& getNombreCompleto() const; //  nombre
    void setNombreCompleto(const string& n); // modifica el nombre
    // polimorfismo obligatorio
    virtual string tipo() const = 0;         // hace la clase abstracta
    virtual string serializar() const = 0;   // persistencia en texto
};
#endif
