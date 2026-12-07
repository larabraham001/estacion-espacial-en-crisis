
#ifndef INTRUSO_H
#define INTRUSO_H

#include "Amenaza.h"
#include "Mapa.h"
#include <string>
#include <vector>

class Intruso : public Amenaza {
private:
    int danio;
    float velocidad;

public:
    Intruso(int id, int moduloId);
    std::string actuar() override;
    bool moverA(int nuevoModulo);
    bool avanzarHacia(const Nave& nave,int destino);
    int obtenerDanio() const;
    float obtenerVelocidad() const;
};

#endif
