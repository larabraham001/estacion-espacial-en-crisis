
#include "Intruso.h"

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

int Intruso::obtenerDanio() const {
    return danio;
}

float Intruso::obtenerVelocidad() const {
    return velocidad;
}
