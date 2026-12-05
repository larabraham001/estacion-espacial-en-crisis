#include <iostream>
#include "Mapa.h"

using namespace std;

int main()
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
}