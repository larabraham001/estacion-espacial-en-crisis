#ifndef MAPA_H
#define MAPA_H

#include <vector>
#include <string>

struct Sala
{
    int id;
    std::string nombre;

    bool tieneEvento = false;
    bool sabotajeActivo = false;
    bool visitada = false;
};

class Nave
{
private:
    std::vector<Sala> salas;
    std::vector<std::vector<int>> conexiones;

public:
    void agregarSala(std::string nombre);

    void conectar(int a, int b);

    void mostrarMapa();

    void mostrarMovimientos(int salaActual);

    bool esVecina(int origen, int destino);

    std::string obtenerNombre(int id);

    int cantidadSalas();
};

#endif