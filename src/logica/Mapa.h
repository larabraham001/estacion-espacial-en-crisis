#ifndef MAPA_H
#define MAPA_H

#include <vector>
#include <string>

struct Sala
{
    int id;
    std::string nombre;
    int medidaHabitacion;

    bool tieneEvento = false;
    bool sabotajeActivo = false;
    bool visitada = false;
};

struct Conexion
{
    int destino;
    int distancia;
};

class Nave
{
private:
    std::vector<Sala> salas;
    std::vector<std::vector<Conexion>> conexiones;

public:
    void agregarSala(std::string nombre, int med);

    void conectar(int a, int b, int dis);

    void mostrarMapa();

    void mostrarMovimientos(int salaActual);

    bool esVecina(int origen, int destino);

    std::string obtenerNombre(int id);

    int cantidadSalas();
    const std::vector<std::vector<Conexion>>& obtenerConexiones() const;
};

#endif