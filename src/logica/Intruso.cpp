
#include "Intruso.h"
#include "Dijkstra.h"
Intruso::Intruso(int id, int moduloId)
    : Amenaza(id, moduloId),
      danio(10),
      velocidad(1.0) {
}

std::string Intruso::actuar() {
    if (!estaActiva()) {
        return "El intruso esta inactivo.";
    }

    return "El intruso esta acechando en el modulo "
        + std::to_string(obtenerModuloId()) + ".";
}

bool Intruso::moverA(int nuevoModulo) {
    if (!estaActiva()) {
        return false;
    }

    if (nuevoModulo < 0 || nuevoModulo == moduloId) {
        return false;
    }

    moduloId = nuevoModulo;

    return true;
}
bool Intruso::avanzarHacia(const Nave& nave, int destino) {

    if (!estaActiva()) {
        return false;
    }

    // Calcular la ruta desde la posición actual
    std::vector<int> ruta = Dijkstra::encontrarRuta(
        nave.obtenerConexiones(),
        obtenerModuloId(),
        destino
    );

    // Comprobar que exista una ruta
    if (ruta.size() < 2) {
        return false;
    }

    // Avanzar solamente a la siguiente sala
    return moverA(ruta[1]);
}
int Intruso::obtenerDanio() const {
    return danio;
}

float Intruso::obtenerVelocidad() const {
    return velocidad;
}
