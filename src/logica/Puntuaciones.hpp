#pragma once
#include <string>

const int MAX_PUNTUACIONES = 5;
const int LARGO_NOMBRE = 16;

struct Puntuacion
{
    char nombre[LARGO_NOMBRE];   // arreglo fijo, sin punteros
    int puntos;
};

class Puntuaciones
{
    public:
        Puntuaciones();
        void agregar(const std::string& nombre, int puntos);   // mantiene el top ordenado
        bool cargar(const std::string& ruta);                  // lee el .dat
        bool guardar(const std::string& ruta) const;           // escribe el .dat
        int cantidad() const;
        const Puntuacion& obtener(int indice) const;

    private:
        Puntuacion datos[MAX_PUNTUACIONES];
        int total;                                             // cuántas hay guardadas
};