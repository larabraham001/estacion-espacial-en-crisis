
#include "Dijkstra.h"

#include <queue>
#include <vector>
#include <limits>
#include <functional>
#include <algorithm>

std::vector<int> Dijkstra::encontrarRuta(
    const std::vector<std::vector<Conexion>>& grafo,
    int origen,
    int destino)
{
    int cantidad = grafo.size();

    // Validar las salas de origen y destino
    if (origen < 0 || destino < 0 ||
        origen >= cantidad || destino >= cantidad)
    {
        return {};
    }

    const int INF = std::numeric_limits<int>::max();

    std::vector<int> distancias(cantidad, INF);
    std::vector<int> anteriores(cantidad, -1);

    // Cola de prioridad: primero sale la menor distancia
    using Nodo = std::pair<int, int>;
    std::priority_queue<
        Nodo,
        std::vector<Nodo>,
        std::greater<Nodo>
    > pendientes;

    distancias[origen] = 0;
    pendientes.push({0, origen});

    while (!pendientes.empty())
    {
        int distanciaActual = pendientes.top().first;
        int salaActual = pendientes.top().second;
        pendientes.pop();

        if (distanciaActual != distancias[salaActual])
            continue;

        if (salaActual == destino)
            break;

        for (const Conexion& conexion : grafo[salaActual])
        {
            if (conexion.distancia < 0)
                return {};

            int nuevaDistancia =
                distanciaActual + conexion.distancia;

            if (nuevaDistancia < distancias[conexion.destino])
            {
                distancias[conexion.destino] = nuevaDistancia;
                anteriores[conexion.destino] = salaActual;

                pendientes.push({
                    nuevaDistancia,
                    conexion.destino
                });
            }
        }
    }

    // Si no existe una ruta
    if (distancias[destino] == INF)
        return {};

    // Reconstruir la ruta
    std::vector<int> ruta;

    for (int sala = destino; sala != -1;
         sala = anteriores[sala])
    {
        ruta.push_back(sala);
    }

    std::reverse(ruta.begin(), ruta.end());

    return ruta;
}
