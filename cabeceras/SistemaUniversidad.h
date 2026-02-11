#ifndef SISTEMA_UNIVERSIDAD_H
#define SISTEMA_UNIVERSIDAD_H
#include <string>
#include "ListaEstudiantes.h"
#include "ListaProfesores.h"
#include "ListaCursos.h"
#include "HorarioSemanal.h"

using namespace std;

class SistemaUniversidad
{
private:
    ListaEstudiantes estudiantes;
    ListaProfesores profesores;
    ListaCursos cursos;
    HorarioSemanal horario;
    string rutaDatos;

public:
    explicit SistemaUniversidad(const string& carpetaDatos = "../data");
    // Personas
    bool registrarEstudiante(const string& id, const string& nombre, const string& carrera);
    bool registrarProfesor(const string& id, const string& nombre, const string& depto);
    bool eliminarEstudiante(const string& id);
    bool eliminarProfesor(const string& id);
    // Cursos
    bool registrarCurso(const string& codigo, const string& nombre, const string& idProfesor);
    bool eliminarCurso(const string& codigo);
    // Horario
    bool asignarCursoHorario(const string& codigoCurso, int dia, int franja);
    bool liberarSlotHorario(int dia, int franja);
    // Consultas
    void imprimirPersonas() const;
    void imprimirCursos() const;
    void imprimirHorario() const;
    // Persistencia
    void cargarTodo();
    void guardarTodo() const;
    // Ayuda
    bool profesorTieneCursos(const string& idProfesor) const;
};
#endif
