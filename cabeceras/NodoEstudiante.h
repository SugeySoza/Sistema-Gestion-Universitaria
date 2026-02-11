#ifndef NODO_ESTUDIANTE_H
#define NODO_ESTUDIANTE_H

class Estudiante;

struct NodoEstudiante
{
    Estudiante* estudiante;           // puntero al estudiante almacenado
    NodoEstudiante* siguiente;        // enlace al siguiente nodo de la lista
    NodoEstudiante(Estudiante* estudiante_,NodoEstudiante* siguiente_ = nullptr): estudiante(estudiante_), siguiente(siguiente_)
    {}
};
#endif
