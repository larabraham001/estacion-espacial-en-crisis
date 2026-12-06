
#ifndef GESTOR_EVENTOS_H
#define GESTOR_EVENTOS_H

#include "Amenaza.h"
#include <vector>
#include <memory>
#include <queue>
#include "Evento.h"

class GestorEventos {
private:
//es nuestro contenedor de amenazaaas, unique:nos permite almacenar 
//objetos de amenaza y administra su memoria.
std::vector<std::unique_ptr<Amenaza>> amenazas;
std::priority_queue<Evento> eventos;

public:
    void registrarAmenaza(std::unique_ptr<Amenaza> amenaza);
    Amenaza* buscarAmenaza(int id);
    bool desactivarAmenaza(int id);
    int contarAmenazasActivas() const;
    int contarAmenazas() const;
    //metodos para abraham

    //agg un evento a la cola
    void programarEvento(const Evento& evento);

    //verifica si hay eventos en la colaa
    bool hayEventos() const;

    // Obtiene y retira el evento prioritario si ya llego su turno.
    bool obtenerEventoDelTurno(int turnoActual, Evento& evento);
};

#endif
