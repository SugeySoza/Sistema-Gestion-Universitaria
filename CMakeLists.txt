cmake_minimum_required(VERSION 3.20)
project(SistemaGestionUniversitaria)

set(CMAKE_CXX_STANDARD 20)

add_executable(SistemaGestionUniversitaria
        main.cpp
        implementacion/ArchivoUtil.cpp
        implementacion/Persona.cpp
        implementacion/Estudiante.cpp
        implementacion/Profesor.cpp
        implementacion/Curso.cpp
        implementacion/ListaEstudiantes.cpp
        implementacion/ListaProfesores.cpp
        implementacion/ListaCursos.cpp
        implementacion/HorarioSemanal.cpp
        implementacion/SistemaUniversidad.cpp
)

# Para poder hacer: #include "SistemaUniversidad.h" desde cualquier .cpp
target_include_directories(SistemaGestionUniversitaria PRIVATE cabeceras)