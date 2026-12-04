
#ifndef GESTOR_EVENTOS_H
#define GESTOR_EVENTOS_H

#include "Amenaza.h"
#include <vector>
#include <memory>

class GestorEventos {
private:
//es nuestro contenedor de amenazaaas, unique:nos permite almacenar 
//objetos de amenaza y administra su memoria.
    std::vector<std::unique_ptr<Amenaza>> amenazas;

public:
    void registrarAmenaza(std::unique_ptr<Amenaza> amenaza);
    Amenaza* buscarAmenaza(int id);
    bool desactivarAmenaza(int id);
    int contarAmenazasActivas() const;
    int contarAmenazas() const;
};

#endif
