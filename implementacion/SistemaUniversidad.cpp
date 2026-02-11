#include "../cabeceras/SistemaUniversidad.h"
#include "../cabeceras/Estudiante.h"
#include "../cabeceras/Profesor.h"
#include "../cabeceras/Curso.h"
#include "../cabeceras/ArchivoUtil.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

static string unirRuta(const string& rutaBase, const string& nombreArchivo)
{
    if (rutaBase.empty())
        return nombreArchivo;
    char ultimoCaracter = rutaBase[rutaBase.size() - 1];
    if (ultimoCaracter == '/' || ultimoCaracter == '\\')
        return rutaBase + nombreArchivo;
    return rutaBase + "/" + nombreArchivo;
}

SistemaUniversidad::SistemaUniversidad(const string& carpetaDatos)
    : estudiantes(), profesores(), cursos(), horario(5, 8), rutaDatos(carpetaDatos)
{}

bool SistemaUniversidad::registrarEstudiante(const string& id, const string& nombre, const string& carrera)
{
    if (id.empty() || nombre.empty()) return false;
    Estudiante* estudianteNuevo = new Estudiante(id, nombre, carrera);
    if (!estudiantes.insertar(estudianteNuevo))
    {
        delete estudianteNuevo;
        return false;
    }
    return true;
}

bool SistemaUniversidad::registrarProfesor(const string& id, const string& nombre, const string& depto)
{
    if (id.empty() || nombre.empty()) return false;
    Profesor* profesorNuevo = new Profesor(id, nombre, depto);
    if (!profesores.insertar(profesorNuevo))
    {
        delete profesorNuevo;
        return false;
    }
    return true;
}

bool SistemaUniversidad::eliminarEstudiante(const string& id)
{
    return estudiantes.eliminarPorId(id);
}

bool SistemaUniversidad::profesorTieneCursos(const string& idProfesor) const
{
    NodoCurso* nodoActual = cursos.getCabeza();
    while (nodoActual)
    {
        Curso* cursoActual = nodoActual->curso;
        if (cursoActual && cursoActual->getProfesorAsignado() && cursoActual->getProfesorAsignado()->getId() == idProfesor)
        {
            return true;
        }
        nodoActual = nodoActual->siguiente;
    }
    return false;
}

bool SistemaUniversidad::eliminarProfesor(const string& id)
{
    // No permitir eliminar si tiene cursos asignados
    if (profesorTieneCursos(id)) return false;
    return profesores.eliminarPorId(id);
}

bool SistemaUniversidad::registrarCurso(const string& codigo, const string& nombre, const string& idProfesor)
{
    if (codigo.empty() || nombre.empty() || idProfesor.empty()) return false;
    Profesor* profesorAsignado = profesores.buscarPorId(idProfesor);
    if (!profesorAsignado) return false; // Regla: curso no existe sin profesor
    Curso* cursoNuevo = new Curso(codigo, nombre, profesorAsignado);
    if (!cursos.insertar(cursoNuevo))
    {
        delete cursoNuevo;
        return false;
    }
    return true;
}

bool SistemaUniversidad::eliminarCurso(const string& codigo)
{
    // Liberar del horario cualquier referencia al curso eliminado
    for (int indiceDia = 0; indiceDia < horario.getDias(); ++indiceDia)
    {
        for (int indiceFranja = 0; indiceFranja < horario.getFranjas(); ++indiceFranja)
        {
            Curso* cursoEnSlot = horario.obtener(indiceDia, indiceFranja);

            if (cursoEnSlot && cursoEnSlot->getCodigo() == codigo)
            {
                horario.liberarSlot(indiceDia, indiceFranja);
            }
        }
    }

    return cursos.eliminarPorCodigo(codigo);
}

bool SistemaUniversidad::asignarCursoHorario(const string& codigoCurso, int dia, int franja)
{
    Curso* cursoEncontrado = cursos.buscarPorCodigo(codigoCurso);
    if (!cursoEncontrado) return false;
    return horario.asignar(dia, franja, cursoEncontrado);
}

bool SistemaUniversidad::liberarSlotHorario(int dia, int franja)
{
    return horario.liberarSlot(dia, franja);
}

void SistemaUniversidad::imprimirPersonas() const
{
    estudiantes.imprimir();
    profesores.imprimir();
}

void SistemaUniversidad::imprimirCursos() const
{
    cursos.imprimir();
}

void SistemaUniversidad::imprimirHorario() const
{
    horario.imprimir();
}

void SistemaUniversidad::cargarTodo()
{
    // Profesores
    {
        ifstream archivoProfesores(unirRuta(rutaDatos, "profesores.txt"));
        if (archivoProfesores.is_open())
        {
            string linea;
            while (getline(archivoProfesores, linea))
            {
                string idProfesor, nombreProfesor, departamentoProfesor;
                if (!ArchivoUtil::dividirEn3(linea, '|', idProfesor, nombreProfesor, departamentoProfesor))
                    continue;
                if (idProfesor.empty() || nombreProfesor.empty())
                    continue;
                registrarProfesor(idProfesor, nombreProfesor, departamentoProfesor);
            }
        }
    }
    // Estudiantes
    {
        ifstream archivoEstudiantes(unirRuta(rutaDatos, "estudiantes.txt"));
        if (archivoEstudiantes.is_open())
        {
            string linea;
            while (getline(archivoEstudiantes, linea))
            {
                string idEstudiante, nombreEstudiante, carreraEstudiante;
                if (!ArchivoUtil::dividirEn3(linea, '|', idEstudiante, nombreEstudiante, carreraEstudiante))
                    continue;
                if (idEstudiante.empty() || nombreEstudiante.empty())
                    continue;
                registrarEstudiante(idEstudiante, nombreEstudiante, carreraEstudiante);
            }
        }
    }
    // Cursos
    {
        ifstream archivoCursos(unirRuta(rutaDatos, "cursos.txt"));
        if (archivoCursos.is_open())
        {
            string linea;
            while (getline(archivoCursos, linea))
            {
                string codigoCurso, nombreCurso, idProfesor;
                if (!ArchivoUtil::dividirEn3(linea, '|', codigoCurso, nombreCurso, idProfesor))
                    continue;
                if (codigoCurso.empty() || nombreCurso.empty() || idProfesor.empty())
                    continue;
                // Validar profesor existente
                if (!profesores.buscarPorId(idProfesor))
                    continue;
                registrarCurso(codigoCurso, nombreCurso, idProfesor);
            }
        }
    }

    // Horario
    {
        ifstream archivoHorario(unirRuta(rutaDatos, "horario.txt"));
        if (archivoHorario.is_open())
        {
            string linea;
            while (getline(archivoHorario, linea))
            {
                string textoDia, textoFranja, codigoCurso;
                if (!ArchivoUtil::dividirEn3(linea, '|', textoDia, textoFranja, codigoCurso))
                    continue;
                if (textoDia.empty() || textoFranja.empty() || codigoCurso.empty())
                    continue;
                int numeroDia = -1;
                int numeroFranja = -1;

                {
                    stringstream convertidorDia(textoDia);
                    convertidorDia >> numeroDia;
                }
                {
                    stringstream convertidorFranja(textoFranja);
                    convertidorFranja >> numeroFranja;
                }
                // Valida rango/conflicto/existencia internamente
                asignarCursoHorario(codigoCurso, numeroDia, numeroFranja);
            }
        }
    }
}

void SistemaUniversidad::guardarTodo() const
{
    // Profesores
    {
        ofstream archivoProfesores(unirRuta(rutaDatos, "profesores.txt"));
        NodoProfesor* nodoActual = profesores.getCabeza();
        while (nodoActual)
        {
            if (nodoActual->profesor)
                archivoProfesores << nodoActual->profesor->serializar() << "\n";
            nodoActual = nodoActual->siguiente;
        }
    }
    // Estudiantes
    {
        ofstream archivoEstudiantes(unirRuta(rutaDatos, "estudiantes.txt"));
        NodoEstudiante* nodoActual = estudiantes.getCabeza();
        while (nodoActual)
        {
            if (nodoActual->estudiante)
                archivoEstudiantes << nodoActual->estudiante->serializar() << "\n";
            nodoActual = nodoActual->siguiente;
        }
    }
    // Cursos
    {
        ofstream archivoCursos(unirRuta(rutaDatos, "cursos.txt"));
        NodoCurso* nodoActual = cursos.getCabeza();
        while (nodoActual)
        {
            if (nodoActual->curso)
                archivoCursos << nodoActual->curso->serializar() << "\n";
            nodoActual = nodoActual->siguiente;
        }
    }
    // Horario: solo slots ocupados
    {
        ofstream archivoHorario(unirRuta(rutaDatos, "horario.txt"));
        for (int indiceDia = 0; indiceDia < horario.getDias(); ++indiceDia)
        {
            for (int indiceFranja = 0; indiceFranja < horario.getFranjas(); ++indiceFranja)
            {
                string textoSlot = horario.serializarSlot(indiceDia, indiceFranja);
                if (!textoSlot.empty())
                    archivoHorario << textoSlot << "\n";
            }
        }
    }
}
