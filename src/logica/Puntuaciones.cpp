#include "Puntuaciones.hpp"
#include <fstream>
#include <cstring>  // strncpy: copia texto a un arreglo de char

Puntuaciones::Puntuaciones()
{
    total = 0;
}

void Puntuaciones::agregar(const std::string &nombre, int puntos)
{
    Puntuacion nueva;
    strncpy(nueva.nombre, nombre.c_str(), LARGO_NOMBRE - 1);
    nueva.nombre[LARGO_NOMBRE - 1] = '\0';
    nueva.puntos = puntos;
    
    int pos;
    if (total < MAX_PUNTUACIONES)
    {
        pos = total;
        total++;
    }
    else if (puntos > datos[total - 1].puntos)
        pos = total - 1;
    else
        return;

    datos[pos] = nueva;
    
    while (pos > 0 && datos[pos].puntos > datos[pos - 1].puntos)
    {
        Puntuacion aux = datos[pos];
        datos[pos] = datos[pos - 1];
        datos[pos - 1] = aux;
        pos--;
    }
}

bool Puntuaciones::guardar(const std::string &ruta) const
{
    std::ofstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open())
        return false;
    
    archivo.write(reinterpret_cast<const char*>(&total), sizeof(total));
    for (int i = 0; i < total; i++)
        archivo.write(reinterpret_cast<const char*>(&datos[i]), sizeof(Puntuacion));

    archivo.close();
    return true;
}

bool Puntuaciones::cargar(const std::string &ruta)
{
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open())
        return false;
    
    int leidos = 0;
    archivo.read(reinterpret_cast<char*>(&leidos), sizeof(leidos));
    if (!archivo || leidos < 0 || leidos > MAX_PUNTUACIONES)
    {
        total = 0;
        return false;
    }

    for (int i = 0; i < leidos; i++)
        archivo.read(reinterpret_cast<char*>(&datos[i]), sizeof(Puntuacion));

    bool ok = static_cast<bool>(archivo);   // true si no hubo errores al leer
    archivo.close();
    total = ok ? leidos : 0;
    return ok;    
}

int Puntuaciones::cantidad() const
{
    return total;
}

const Puntuacion& Puntuaciones::obtener(int indice) const
{
    return datos[indice];
}