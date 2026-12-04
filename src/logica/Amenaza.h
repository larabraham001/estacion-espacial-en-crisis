#ifndef AMENAZA_H
#define AMENAZA_H

#include <string>

class Amenaza{
protected:
    int id;
    int moduloId;
    bool activa;
public:
Amenaza(int id, int moduloId);
virtual ~Amenaza();
virtual std :: string actuar()=0;
int obtenerId() const;
int obtenerModuloId() const;
bool estaActiva() const;
void desactivar();
};
#endif