#ifndef PROFESOR_H
#define PROFESOR_H
#include "Persona.h"          // profesor hereda de Persona
#include <string>

using namespace std;

// herencia pública
class Profesor : public Persona
{
private:
    string departamento; // departamento al que pertenece el profesor
public:
    Profesor(const string& id_, const string& nombre_,const string& depto_);
    // inicializa Persona y departamento
    ~Profesor() override;
    const string& getDepartamento() const; //  departamento
    string tipo() const override;           // identificar tipo persona
    string serializar() const override;     // texto para persistencia
};

#endif
