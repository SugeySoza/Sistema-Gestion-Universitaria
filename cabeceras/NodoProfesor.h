#ifndef NODO_PROFESOR_H
#define NODO_PROFESOR_H

class Profesor;

struct NodoProfesor
{
    Profesor* profesor;              // puntero al profesor almacenado
    NodoProfesor* siguiente;         // enlace al siguiente nodo de la lista

    NodoProfesor(Profesor* profesor_, NodoProfesor* siguiente_ = nullptr): profesor(profesor_), siguiente(siguiente_)
    {}
};
#endif
