#include "FugaDeGas.h"
#include <string>

FugaDeGas :: FugaDeGas(int id, int moduloId) :
Amenaza(id,moduloId),
danioPorTurno(5){
}
std::string FugaDeGas::actuar() {

    if (!estaActiva()) {
        return "La fuga de gas esta desactivada.";
    }

    return "Fuga de gas activa en el modulo "
        + std::to_string(obtenerModuloId()) + ".";
}
int FugaDeGas::obtenerDanioPorTurno() const {
    return danioPorTurno;
}