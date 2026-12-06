
#ifndef FUGA_DE_GAS_H
#define FUGA_DE_GAS_H

#include "Amenaza.h"
#include <string>

class FugaDeGas : public Amenaza {
private:
    int danioPorTurno;

public:
    FugaDeGas(int id, int moduloId);

    std::string actuar() override;

    int obtenerDanioPorTurno() const;
};

#endif
