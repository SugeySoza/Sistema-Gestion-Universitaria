#include <iostream>
#include <string>
#include "cabeceras/SistemaUniversidad.h"

using namespace std;

int main()
{
    SistemaUniversidad sistema("../data"); // carpeta de archivos
    sistema.cargarTodo();               // Carga datos al iniciar
    int opcion;
    do {
        cout << "\n=== SISTEMA DE GESTION UNIVERSITARIA ===\n";
        cout << "1. Registrar estudiante\n";
        cout << "2. Registrar profesor\n";
        cout << "3. Registrar curso\n";
        cout << "4. Asignar curso a horario\n";
        cout << "5. Mostrar personas\n";
        cout << "6. Mostrar cursos\n";
        cout << "7. Mostrar horario\n";
        cout << "8. Eliminar estudiante\n";
        cout << "9. Eliminar profesor\n";
        cout << "10. Eliminar curso\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();
        string id, nombre, carrera, depto, codigo;
        int dia, franja;
        switch (opcion)
        {
            case 1:
                cout << "ID: ";
                getline(cin, id);
                cout << "Nombre: ";
                getline(cin, nombre);
                cout << "Carrera: ";
                getline(cin, carrera);
                if (!sistema.registrarEstudiante(id, nombre, carrera))
                    cout << "Error: estudiante duplicado.\n";
                break;

            case 2:
                cout << "ID: ";
                getline(cin, id);
                cout << "Nombre: ";
                getline(cin, nombre);
                cout << "Departamento: ";
                getline(cin, depto);
                if (!sistema.registrarProfesor(id, nombre, depto))
                    cout << "Error: profesor duplicado.\n";
                break;

            case 3:
                cout << "Código del curso: ";
                getline(cin, codigo);
                cout << "Nombre del curso: ";
                getline(cin, nombre);
                cout << "ID del profesor: ";
                getline(cin, id);
                if (!sistema.registrarCurso(codigo, nombre, id))
                    cout << "Error: profesor inexistente o curso duplicado.\n";
                break;

            case 4:
                cout << "Código del curso: ";
                getline(cin, codigo);
                cout << "Día (0-4): ";
                cin >> dia;
                cout << "Franja (0-7): ";
                cin >> franja;
                cin.ignore();
                if (!sistema.asignarCursoHorario(codigo, dia, franja))
                    cout << "Error: conflicto o datos inválidos.\n";
                break;

            case 5:
                sistema.imprimirPersonas();
                break;

            case 6:
                sistema.imprimirCursos();
                break;

            case 7:
                sistema.imprimirHorario();
                break;

            case 8:
                cout << "ID del estudiante: ";
                getline(cin, id);
                if (!sistema.eliminarEstudiante(id))
                    cout << "No se pudo eliminar.\n";
                break;

            case 9:
                cout << "ID del profesor: ";
                getline(cin, id);
                if (!sistema.eliminarProfesor(id))
                    cout << "No se pudo eliminar (tiene cursos asignados).\n";
                break;

            case 10:
                cout << "Código del curso: ";
                getline(cin, codigo);
                if (!sistema.eliminarCurso(codigo))
                    cout << "No se pudo eliminar.\n";
                break;

            case 0:
                sistema.guardarTodo(); // Guarda antes de salir
                cout << "Datos guardados. Saliendo del programa\n";
                break;

            default:
                cout << "Opción inválida.\n";
        }

    } while (opcion != 0);

    return 0;
}
