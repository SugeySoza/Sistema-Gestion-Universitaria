
#include "../cabeceras/ListaProfesores.h"
#include "../cabeceras/Profesor.h"
#include <iostream>

using namespace std;

ListaProfesores::ListaProfesores() : cabeza(nullptr)
{}

ListaProfesores::~ListaProfesores()
{
    NodoProfesor* nodoActual = cabeza;
    while (nodoActual)
    {
        NodoProfesor* nodoSiguiente = nodoActual->siguiente;
        delete nodoActual->profesor;   // libera Profesor
        delete nodoActual;         // libera nodo
        nodoActual = nodoSiguiente;
    }
    cabeza = nullptr;
}

bool ListaProfesores::insertar(Profesor* profesorNuevo)
{
    if (!profesorNuevo) return false;
    if (buscarPorId(profesorNuevo->getId()) != nullptr)
        return false; // duplicado
    cabeza = new NodoProfesor(profesorNuevo, cabeza);
    return true;
}

Profesor* ListaProfesores::buscarPorId(const string& id) const
{
    NodoProfesor* nodoActual = cabeza;
    while (nodoActual)
    {
        if (nodoActual->profesor && nodoActual->profesor->getId() == id)
        {
            return nodoActual->profesor;
        }
        nodoActual = nodoActual->siguiente;
    }
    return nullptr;
}

bool ListaProfesores::eliminarPorId(const string& id)
{
    NodoProfesor* nodoActual = cabeza;
    NodoProfesor* nodoAnterior = nullptr;
    while (nodoActual)
    {
        if (nodoActual->profesor && nodoActual->profesor->getId() == id)
        {
            if (nodoAnterior == nullptr)
            {
                // elimina el primero
                cabeza = nodoActual->siguiente;
            }
            else
                {
                // elimina intermedio o último
                nodoAnterior->siguiente = nodoActual->siguiente;
            }
            delete nodoActual->profesor;
            delete nodoActual;
            return true;
        }
        nodoAnterior = nodoActual;
        nodoActual = nodoActual->siguiente;
    }
    return false;
}

void ListaProfesores::imprimir() const
{
    cout << "\n---------- PROFESORES ----------\n";
    if (!cabeza)
    {
        cout << "(sin registros)\n";
        return;
    }
    NodoProfesor* nodoActual = cabeza;
    while (nodoActual)
    {
        Profesor* profesorActual = nodoActual->profesor;
        if (profesorActual)
        {
            cout << "- " << profesorActual->getId() << " | " << profesorActual->getNombreCompleto() << " | " << profesorActual->getDepartamento() << "\n";
        }
        nodoActual = nodoActual->siguiente;
    }
}

NodoProfesor* ListaProfesores::getCabeza() const
{
    return cabeza;
}
