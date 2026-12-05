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