
#ifndef INTRUSO_H
#define INTRUSO_H

#include "Amenaza.h"
#include <string>

class Intruso : public Amenaza {
private:
    int danio;
    float velocidad;

public:
    Intruso(int id, int moduloId);

    std::string actuar() override;

    int obtenerDanio() const;
    float obtenerVelocidad() const;
};

#endif
