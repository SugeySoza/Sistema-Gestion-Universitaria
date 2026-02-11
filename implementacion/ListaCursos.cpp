#include "../cabeceras/ListaCursos.h"
#include "../cabeceras/Curso.h"
#include "../cabeceras/Profesor.h"
#include <iostream>

using namespace std;

ListaCursos::ListaCursos() : cabeza(nullptr)
{}

ListaCursos::~ListaCursos()
{
    NodoCurso* nodoActual = cabeza;
    while (nodoActual)
    {
        NodoCurso* nodosiguienteuiente = nodoActual->siguiente;
        delete nodoActual->curso;   // libera Curso
        delete nodoActual;         // libera nodo
        nodoActual = nodosiguienteuiente;
    }
    cabeza = nullptr;
}

bool ListaCursos::insertar(Curso* cursoNuevo)
{
    if (!cursoNuevo) return false;
    if (buscarPorCodigo(cursoNuevo->getCodigo()) != nullptr)
        return false; // duplicado
    cabeza = new NodoCurso(cursoNuevo, cabeza);
    return true;
}

Curso* ListaCursos::buscarPorCodigo(const string& codigoCurso) const
{
    NodoCurso* nodoActual = cabeza;
    while (nodoActual)
    {
        if (nodoActual->curso && nodoActual->curso->getCodigo() == codigoCurso)
        {
            return nodoActual->curso;
        }
        nodoActual = nodoActual->siguiente;
    }
    return nullptr;
}

bool ListaCursos::eliminarPorCodigo(const string& codigoCurso)
{
    NodoCurso* nodoActual = cabeza;
    NodoCurso* nodoAnterior = nullptr;
    while (nodoActual)
    {
        if (nodoActual->curso && nodoActual->curso->getCodigo() == codigoCurso)
        {
            if (nodoAnterior == nullptr)
            {
                // eliminar primero
                cabeza = nodoActual->siguiente;
            }
            else
            {
                // eliminar intermedio o último
                nodoAnterior->siguiente = nodoActual->siguiente;
            }
            delete nodoActual->curso;
            delete nodoActual;
            return true;
        }
        nodoAnterior = nodoActual;
        nodoActual = nodoActual->siguiente;
    }
    return false;
}

void ListaCursos::imprimir() const
{
    cout << "\n--------- CURSOS ----------\n";
    if (!cabeza)
    {
        cout << "(sin registros)\n";
        return;
    }
    NodoCurso* nodoActual = cabeza;
    while (nodoActual)
    {
        Curso* cursoActual = nodoActual->curso;
        if (cursoActual)
        {
            Profesor* profesorAsiguientenado = cursoActual->getProfesorAsignado();
            cout << "- " << cursoActual->getCodigo() << " | " << cursoActual->getNombre() << " | Prof: " << (profesorAsiguientenado ? profesorAsiguientenado->getId() : "(none)") << "\n";
        }
        nodoActual = nodoActual->siguiente;
    }
}

NodoCurso* ListaCursos::getCabeza() const
{
    return cabeza;
}
