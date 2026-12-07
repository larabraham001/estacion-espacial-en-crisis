#include "Mapa.h"
#include <iostream>

using namespace std;

void Nave::agregarSala(string nombre, int med)
{
    Sala nueva;

    nueva.id = salas.size();
    nueva.nombre = nombre;
    nueva.medidaHabitacion = med;

    salas.push_back(nueva);
    conexiones.push_back({});
}

void Nave::conectar(int a, int b, int dis)
{
    conexiones[a].push_back({b, dis});
    conexiones[b].push_back({a, dis});
}

void Nave::mostrarMapa()
{
    cout << "\n=== MAPA DE LA NAVE ===\n";

    for(size_t i = 0; i < salas.size(); i++)
    {
        cout << salas[i].nombre << " conecta con: ";

        for(const Conexion& conexion : conexiones[i])
        {
            cout << salas[conexion.destino].nombre
                 << "(" << conexion.distancia << "m) ";
        }

        cout << endl;
    }
}

void Nave::mostrarMovimientos(int salaActual)
{
    cout << "\nEstas en: "
         << salas[salaActual].nombre
         << endl;

    cout << "\nPuedes ir a:\n";

    for(const Conexion& conexion : conexiones[salaActual])
    {
        cout << conexion.destino
             << " - "
             << salas[conexion.destino].nombre
             << " Distancia: "
             << conexion.distancia
             << "m"
             << endl;
    }
}

bool Nave::esVecina(int origen, int destino){
    for(const Conexion& conexion : conexiones[origen]){
        if(conexion.destino == destino){
            return true;
        }
    }

    return false;
}

string Nave::obtenerNombre(int id)
{
    return salas[id].nombre;
}

int Nave::cantidadSalas()
{
    return salas.size();
}
const std::vector<std::vector<Conexion>>& Nave::obtenerConexiones() const
{
    return conexiones;
}
int main()


/*int main()
{
    Nave nave;

    nave.agregarSala("Puente", 50);
    nave.agregarSala("Cafeteria", 80);
    nave.agregarSala("Reactor", 40);
    nave.agregarSala("Laboratorio", 60);
    nave.agregarSala("Motores", 70);
    nave.agregarSala("Seguridad", 30);

    nave.conectar(0, 1, 10);
    nave.conectar(1, 2, 35);
    nave.conectar(1, 3, 20);
    nave.conectar(2, 5, 30);
    nave.conectar(3, 5, 20);
    nave.conectar(5, 4, 15);

    nave.mostrarMapa();

    int posicionJugador = 0;
    int destino;

    while(true)
    {
        nave.mostrarMovimientos(posicionJugador);

        cout << "\nDestino (-1 para salir): ";
        cin >> destino;

        if(destino == -1)
            break;

        if(destino >= nave.cantidadSalas() || destino < 0)
        {
            cout << "\nSala inexistente\n";
            continue;
        }

        if(nave.esVecina(posicionJugador, destino))
        {
            posicionJugador = destino;

            cout << "\nTe moviste a "
                 << nave.obtenerNombre(posicionJugador)
                 << endl;
        }
        else
        {
            cout << "\nNo existe conexion.\n";
        }
    }

    return 0;
}*/