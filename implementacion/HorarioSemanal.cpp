#include "../cabeceras/HorarioSemanal.h"
#include "../cabeceras/Curso.h"
#include <iostream>

using namespace std;

HorarioSemanal::HorarioSemanal(int dias_, int franjas_) : dias(dias_), franjas(franjas_), matriz(nullptr)
{
    inicializar();
}

HorarioSemanal::HorarioSemanal(const HorarioSemanal& otros) : dias(0), franjas(0), matriz(nullptr)
{
    copiarDesde(otros);
}

HorarioSemanal& HorarioSemanal::operator=(const HorarioSemanal& otros)
{
    if (this != &otros)
    {
        liberar();
        copiarDesde(otros);
    }
    return *this;
}

HorarioSemanal::~HorarioSemanal()
{
    liberar();
}

void HorarioSemanal::inicializar()
{
    if (dias <= 0) dias = 5;
    if (franjas <= 0) franjas = 8;
    matriz = new Curso**[dias];
    for (int indiceDia = 0; indiceDia < dias; ++indiceDia)
    {
        matriz[indiceDia] = new Curso*[franjas];
        for (int indiceFranja = 0; indiceFranja < franjas; ++indiceFranja)
        {
            matriz[indiceDia][indiceFranja] = nullptr;
        }
    }
}

void HorarioSemanal::liberar()
{
    if (!matriz) return;
    for (int indiceDia = 0; indiceDia < dias; ++indiceDia)
    {
        delete[] matriz[indiceDia];
    }
    delete[] matriz;
    matriz = nullptr;
    dias = 0;
    franjas = 0;
}

void HorarioSemanal::copiarDesde(const HorarioSemanal& otros)
{
    dias = otros.dias;
    franjas = otros.franjas;
    matriz = nullptr;
    inicializar();
    for (int indiceDia = 0; indiceDia < dias; ++indiceDia)
    {
        for (int indiceFranja = 0; indiceFranja < franjas; ++indiceFranja)
        {
            matriz[indiceDia][indiceFranja] = otros.matriz[indiceDia][indiceFranja];
            // Copia de punteros asociación: no se duplican Cursos, solo referencias
        }
    }
}

int HorarioSemanal::getDias() const { return dias; }
int HorarioSemanal::getFranjas() const { return franjas; }

bool HorarioSemanal::asignar(int dia, int franja, Curso* cursoAsignado)
{
    if (dia < 0 || dia >= dias || franja < 0 || franja >= franjas) return false;
    if (matriz[dia][franja] != nullptr) return false; // conflicto
    matriz[dia][franja] = cursoAsignado;
    return true;
}

Curso* HorarioSemanal::obtener(int dia, int franja) const
{
    if (dia < 0 || dia >= dias || franja < 0 || franja >= franjas) return nullptr;
    return matriz[dia][franja];
}

bool HorarioSemanal::liberarSlot(int dia, int franja)
{
    if (dia < 0 || dia >= dias || franja < 0 || franja >= franjas) return false;
    if (matriz[dia][franja] == nullptr) return false;
    matriz[dia][franja] = nullptr;
    return true;
}

void HorarioSemanal::limpiarTodo()
{
    for (int indiceDia = 0; indiceDia < dias; ++indiceDia)
    {
        for (int indiceFranja = 0; indiceFranja < franjas; ++indiceFranja)
        {
            matriz[indiceDia][indiceFranja] = nullptr;
        }
    }
}

void HorarioSemanal::imprimir() const
{
    cout << "\n---------- HORARIO (" << dias << " dias x " << franjas << " franjas) ----------\n";
    cout << "Dia/Franja:";
    for (int indiceFranja = 0; indiceFranja < franjas; ++indiceFranja)
    {
        cout << "\tF" << indiceFranja;
    }
    cout << "\n";
    for (int indiceDia = 0; indiceDia < dias; ++indiceDia)
    {
        cout << "D" << indiceDia << "\t\t";

        for (int indiceFranja = 0; indiceFranja < franjas; ++indiceFranja)
        {
            Curso* cursoEnSlot = matriz[indiceDia][indiceFranja];
            if (cursoEnSlot) cout << cursoEnSlot->getCodigo();
            else cout << "-";
            if (indiceFranja < franjas - 1) cout << "\t";
        }
        cout << "\n";
    }
}

string HorarioSemanal::serializarSlot(int dia, int franja) const
{
    Curso* cursoEnSlot = obtener(dia, franja);
    if (!cursoEnSlot) return "";
    return to_string(dia) + "|" + to_string(franja) + "|" + cursoEnSlot->getCodigo();
}
