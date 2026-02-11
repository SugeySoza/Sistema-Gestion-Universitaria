#ifndef LISTA_PROFESORES_H
#define LISTA_PROFESORES_H
#include <string>
#include "NodoProfesor.h"      // nodo de la lista enlazada
class Profesor;                // Forward declaration

using namespace std;

class ListaProfesores
{
private:
    NodoProfesor* cabeza;      // primer nodo de la lista

public:
    ListaProfesores();         // inicializa la lista vacía
    ~ListaProfesores();        // libera nodos y Profesores
    bool insertar(Profesor* p); // Inserta un profesor; rechaza duplicados por id
    Profesor* buscarPorId(const string& id) const; // Busca un profesor por su identificador
    bool eliminarPorId(const string& id); // Elimina manejando primero/último/intermedio
    void imprimir() const;     // recorre e imprime la lista
    NodoProfesor* getCabeza() const; // acceso al inicio
};
#endif
