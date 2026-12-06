#ifndef EVENTO_H
#define EVENTO_H

class Evento {
private:
    int id;
    int turno;
    int moduloId;
    int amenazaId;

public:
    Evento(int id, int turno, int moduloId, int amenazaId);

    bool operator<(const Evento& otro) const;

    // Getters
    int getId() const;
    int getTurno() const;
    int getModuloId() const;
    int getAmenazaId() const;
};

#endif