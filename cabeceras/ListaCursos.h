#ifndef LISTA_CURSOS_H
#define LISTA_CURSOS_H
#include <string>
#include "NodoCurso.h"         // nodo de la lista enlazada
class Curso;

using namespace std;

class ListaCursos
{
private:
    NodoCurso* cabeza;         // puntero al primer nodo de la lista

public:
    ListaCursos();             // inicializa la lista vacía, cabeza = nullptr
    ~ListaCursos();            // libera nodos y cursos
    bool insertar(Curso* c);   // inserta al inicio; rechaza duplicados por código
    Curso* buscarPorCodigo(const string& cod) const; // busca un curso por su código
    bool eliminarPorCodigo(const string& cod); // elimina curso y nodo
    void imprimir() const;     // recorre e imprime la lista
    NodoCurso* getCabeza() const; // acceso al inicio
};
#endif
