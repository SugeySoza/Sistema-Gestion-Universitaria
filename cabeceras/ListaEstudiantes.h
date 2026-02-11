#ifndef LISTA_ESTUDIANTES_H
#define LISTA_ESTUDIANTES_H
#include <string>
#include "NodoEstudiante.h"    // nodo de la lista enlazada
class Estudiante;

using namespace std;

class ListaEstudiantes
{
private:
    NodoEstudiante* cabeza;    // primer nodo de la lista, nullptr si está vacía

public:
    ListaEstudiantes();        // inicializa la lista vacía
    ~ListaEstudiantes();       // libera nodos y estudiantes
    bool insertar(Estudiante* e); // inserta un estudiante; rechaza duplicados por id
    Estudiante* buscarPorId(const string& id) const; // busca un estudiante por su identificador
    bool eliminarPorId(const string& id); // Elimina manejando casos: primero, último e intermedio
    void imprimir() const;     // recorre e imprime la lista
    NodoEstudiante* getCabeza() const; // Acceso al inicio (persistencia/recorridos)
};
#endif
