
#include "GestorEventos.h"
#include <utility>
void GestorEventos::registrarAmenaza(std::unique_ptr<Amenaza> amenaza) {
    if (amenaza != nullptr) {
        amenazas.push_back(std::move(amenaza));
    }
}
Amenaza* GestorEventos::buscarAmenaza(int id) {
    for (const auto& amenaza : amenazas) {
        if (amenaza->obtenerId() == id) {
            return amenaza.get();
        }
    }

    return nullptr;
}
bool GestorEventos::desactivarAmenaza(int id) {
    Amenaza* amenaza = buscarAmenaza(id);

    if (amenaza != nullptr) {
        amenaza->desactivar();
        return true;
    }

    return false;
}
int GestorEventos::contarAmenazasActivas() const {
    int contador = 0;

    for (const auto& amenaza : amenazas) {
        if (amenaza->estaActiva()) {
            contador++;
        }
    }

    return contador;
}
int GestorEventos::contarAmenazas() const {
    return static_cast<int>(amenazas.size());
}
void GestorEventos::programarEvento(const Evento& evento) {
    eventos.push(evento);
}
bool GestorEventos::hayEventos() const {
    return !eventos.empty();
}

bool GestorEventos::obtenerEventoDelTurno(int turnoActual, Evento& evento) {

    if (eventos.empty()) {
        return false;
    }

    if (eventos.top().getTurno() > turnoActual) {
        return false;
    }

    evento = eventos.top();
    eventos.pop();

    return true;
}
