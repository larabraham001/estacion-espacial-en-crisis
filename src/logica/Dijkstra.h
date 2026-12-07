
#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "Mapa.h"
#include <vector>

class Dijkstra
{
public:
    static std::vector<int> encontrarRuta(
        const std::vector<std::vector<Conexion>>& grafo,
        int origen,
        int destino
    );
};

#endif
