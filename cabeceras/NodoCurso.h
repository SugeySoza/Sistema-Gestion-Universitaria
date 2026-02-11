#ifndef NODO_CURSO_H
#define NODO_CURSO_H

class Curso;

struct NodoCurso
{
    Curso* curso;              // puntero al curso almacenado
    NodoCurso* siguiente;      // enlace al siguiente nodo de la lista
    NodoCurso(Curso* curso_,NodoCurso* siguiente_ = nullptr): curso(curso_), siguiente(siguiente_)
    {}
};
#endif
