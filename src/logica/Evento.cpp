#include "Evento.h"

Evento::Evento(int id, int turno, int moduloId, int amenazaId)
    : id(id),
      turno(turno),
      moduloId(moduloId),
      amenazaId(amenazaId) {
}
int Evento::getId() const {
    return id;
}

int Evento::getTurno() const {
    return turno;
}

int Evento::getModuloId() const {
    return moduloId;
}

int Evento::getAmenazaId() const {
    return amenazaId;
}
bool Evento::operator<(const Evento& otro) const {
    if (turno != otro.turno) {
        return turno > otro.turno;
    }

    return id > otro.id;
}