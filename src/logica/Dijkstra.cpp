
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
    int cantidad = static_cast<int>(grafo.size());

    // Validar las salas de origen y destino
    if (origen < 0 || destino < 0 ||
        origen >= cantidad || destino >= cantidad)
    {
        return {};
    }

    const long long INF = std::numeric_limits<long long>::max();

    std::vector<long long> distancias(cantidad, INF);
    std::vector<int> anteriores(cantidad, -1);

    // Cola de prioridad: primero sale la menor distancia
    using Nodo = std::pair<long long, int>;

    std::priority_queue<
        Nodo,
        std::vector<Nodo>,
        std::greater<Nodo>
    > pendientes;

    distancias[origen] = 0;
    pendientes.push({0, origen});

    while (!pendientes.empty())
    {
        long long distanciaActual = pendientes.top().first;
        int salaActual = pendientes.top().second;
        pendientes.pop();

        if (distanciaActual != distancias[salaActual])
            continue;

        if (salaActual == destino)
            break;

        for (const Conexion& conexion : grafo[salaActual])
        {
            // Validar destino de la conexión
            if (conexion.destino < 0 ||
                conexion.destino >= cantidad)
            {
                return {};
            }

            // Dijkstra no admite pesos negativos
            if (conexion.distancia < 0)
                return {};

            // Evitar desbordamiento
            if (distanciaActual >
                INF - conexion.distancia)
            {
                return {};
            }

            long long nuevaDistancia =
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
