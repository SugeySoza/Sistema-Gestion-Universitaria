#ifndef ARCHIVO_UTIL_H
#define ARCHIVO_UTIL_H
#include <string>

using namespace std;

/*
 * Contiene funciones para el manejo y validación de líneas leídas desde los archivos de texto.
 * Estas funciones no lanzan excepciones y devuelven booleanos para indicar si el formato de la línea es válido o no.
 * Se utilizan al cargar información desde archivos usando getline y stringstream como parte del requerimiento solicitado.
 */
namespace ArchivoUtil
{
    /*
     * Dividir en 3 partes
     * Divide una línea de texto en exactamente 3 partes, utilizando un carácter separador.
     * linea  Línea completa leída del archivo.
     * sep    Carácter separador (por ejemplo '|').
     * primero      Primer campo extraído.
     * segundo      Segundo campo extraído.
     * tercero      Tercer campo extraído.
     *
     * true  Si la línea contiene exactamente 3 campos.
     * false Si el formato es incorrecto (faltan o sobran campos).
     */
    bool dividirEn3(const string& linea, char sep,string& primero, string& segundo, string& tercero);

    /*
     * Dividir en 2 partes
     * Divide una línea de texto en exactamente 2 partes, utilizando un carácter separador.
     * linea  Línea completa leída del archivo.
     * sep    Carácter separador (por ejemplo '|').
     * primero      Primer campo extraído.
     * segundo      Segundo campo extraído.
     * true  Si la línea contiene exactamente 2 campos.
     * false Si el formato es incorrecto.
     */
    bool dividirEn2(const string& linea, char sep,string& a, string& b);
}
#endif
