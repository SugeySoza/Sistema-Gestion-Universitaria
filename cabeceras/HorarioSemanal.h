#ifndef HORARIO_SEMANAL_H
#define HORARIO_SEMANAL_H
#include <string>

using namespace std;

class Curso;   // Se usan punteros a Curso (asociación)

class HorarioSemanal
{
private:
    int dias;                       // Cantidad de días del horario
    int franjas;                    // Cantidad de franjas horarias por día
    Curso*** matriz;                // Matriz dinámica: matriz[dia][franja] guarda Curso*
    void inicializar();             // Reserva memoria e inicializa a nullptr
    void liberar();                 // Libera la memoria dinámica de la matriz
    void copiarDesde(const HorarioSemanal& otroHorario);

public:
    HorarioSemanal(int dias_ = 5, int franjas_ = 8);
    // Construye y reserva la matriz dinámica
    // Regla de tres: maneja memoria dinámica (new/delete)
    HorarioSemanal(const HorarioSemanal& otroHorario);
    HorarioSemanal& operator=(const HorarioSemanal& otroHorario);
    ~HorarioSemanal();              // Libera la matriz (no borra cursos)
    int getDias() const;
    int getFranjas() const;
    bool asignar(int dia, int franja, Curso* cursoAsignado);
    // Valida rango y conflicto (slot ocupado)
    Curso* obtener(int dia, int franja) const;
    // Retorna nullptr si está fuera de rango
    bool liberarSlot(int dia, int franja);
    // Vacía un slot validando rango y estado
    void limpiarTodo();             // Pone toda la matriz en nullptr (no libera memoria)
    void imprimir() const;          // Muestra el horario en consola
    // Convierte un slot en texto: dia|franja|codigoCurso
    string serializarSlot(int dia, int franja) const;
};
#endif
