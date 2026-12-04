#include "Mapa.h"
#include <iostream>

using namespace std;

void Nave::agregarSala(string nombre)
{
    Sala nueva;

    nueva.id = salas.size();
    nueva.nombre = nombre;

    salas.push_back(nueva);
    conexiones.push_back({});
}

void Nave::conectar(int a, int b)
{
    conexiones[a].push_back(b);
    conexiones[b].push_back(a);
}

void Nave::mostrarMapa()
{
    cout << "\n=== MAPA DE LA NAVE ===\n";

    for(size_t i = 0; i < salas.size(); i++)
    {
        cout << salas[i].nombre << " conecta con: ";

        for(int vecino : conexiones[i])
        {
            cout << salas[vecino].nombre << " ";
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

    for(int vecino : conexiones[salaActual])
    {
        cout << vecino
             << " - "
             << salas[vecino].nombre
             << endl;
    }
}

bool Nave::esVecina(int origen, int destino)
{
    for(int vecino : conexiones[origen])
    {
        if(vecino == destino)
            return true;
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