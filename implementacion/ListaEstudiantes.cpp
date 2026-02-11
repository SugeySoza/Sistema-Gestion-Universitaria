#include "../cabeceras/ListaEstudiantes.h"
#include "../cabeceras/Estudiante.h"
#include <iostream>

using namespace std;

ListaEstudiantes::ListaEstudiantes() : cabeza(nullptr)
{}

ListaEstudiantes::~ListaEstudiantes()
{
    NodoEstudiante* nodoActual = cabeza;
    while (nodoActual)
    {
        NodoEstudiante* nodoSiguiente = nodoActual->siguiente;
        delete nodoActual->estudiante;   // libera Estudiante
        delete nodoActual;         // libera nodo
        nodoActual = nodoSiguiente;
    }
    cabeza = nullptr;
}

bool ListaEstudiantes::insertar(Estudiante* estudianteNuevo)
{
    if (!estudianteNuevo) return false;
    if (buscarPorId(estudianteNuevo->getId()) != nullptr)
        return false; // duplicado
    // insertar al inicio
    cabeza = new NodoEstudiante(estudianteNuevo, cabeza);
    return true;
}

Estudiante* ListaEstudiantes::buscarPorId(const string& id) const
{
    NodoEstudiante* nodoActual = cabeza;
    while (nodoActual)
    {
        if (nodoActual->estudiante && nodoActual->estudiante->getId() == id)
        {
            return nodoActual->estudiante;
        }
        nodoActual = nodoActual->siguiente;
    }
    return nullptr;
}

bool ListaEstudiantes::eliminarPorId(const string& id)
{
    NodoEstudiante* nodoActual = cabeza;
    NodoEstudiante* nodoAnterior = nullptr;
    while (nodoActual)
    {
        if (nodoActual->estudiante && nodoActual->estudiante->getId() == id)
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
            delete nodoActual->estudiante;
            delete nodoActual;
            return true;
        }
        nodoAnterior = nodoActual;
        nodoActual = nodoActual->siguiente;
    }
    return false; // inexistente
}

void ListaEstudiantes::imprimir() const
{
    cout << "\n---------- ESTUDIANTES ----------\n";
    if (!cabeza)
    {
        cout << "(sin registros)\n";
        return;
    }
    NodoEstudiante* nodoActual = cabeza;
    while (nodoActual)
    {
        Estudiante* estudianteActual = nodoActual->estudiante;
        if (estudianteActual)
        {
            cout << "- " << estudianteActual->getId() << " | " << estudianteActual->getNombreCompleto() << " | " << estudianteActual->getCarrera() << "\n";
        }
        nodoActual = nodoActual->siguiente;
    }
}

NodoEstudiante* ListaEstudiantes::getCabeza() const
{
    return cabeza;
}
