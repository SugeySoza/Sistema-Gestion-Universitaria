#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H
#include "Persona.h"          // estudiante hereda de Persona
#include <string>

using namespace std;

// Herencia pública
class Estudiante : public Persona
{
private:
    string carrera;      // Carrera del estudiante
public:
    Estudiante(const string& id_, const string& nombre_, const string& carrera_); // Constructor: inicializa Persona y carrera
    ~Estudiante() override;   // Destructor, polimorfismo
    const string& getCarrera() const; // lectura a la carrera
    string tipo() const override;      // implementación polimórfica
    string serializar() const override;// texto para persistencia
};
#endif
