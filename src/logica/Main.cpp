#include <iostream>
#include "Mapa.h"

using namespace std;

int main()
{
    Nave nave;

    nave.agregarSala("Puente");
    nave.agregarSala("Cafeteria");
    nave.agregarSala("Reactor");
    nave.agregarSala("Laboratorio");
    nave.agregarSala("Motores");
    nave.agregarSala("Seguridad");

    nave.conectar(0,1);
    nave.conectar(1,2);
    nave.conectar(1,3);
    nave.conectar(2,5);
    nave.conectar(3,5);
    nave.conectar(5,4);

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

        if(destino >= nave.cantidadSalas())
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