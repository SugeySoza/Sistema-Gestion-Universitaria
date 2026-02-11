#ifndef CURSO_H
#define CURSO_H              // evita doble inclusión
#include <string>            // Uso de string
class Profesor;              // para poder usar Profesor*

using namespace std;

class Curso
{
private:
    string codigo;      // Código único del curso
    string nombre;      // Nombre del curso
    Profesor* profesorAsignado; // Agregación: referencia a un Profesor

public:
    Curso(const string& codigo_, const string& nombre_, Profesor* prof_);
    // Constructor: inicializa los datos del curso
    ~Curso();                // Destructor para no liberar al Profesor
    const string& getCodigo() const;   // lectura del código
    const string& getNombre() const;   // lectura del  nombre
    Profesor* getProfesorAsignado() const;  // acceso al profesor asignado
    string serializar() const; //  texto: codigo|nombre|idProfesor
};
#endif

