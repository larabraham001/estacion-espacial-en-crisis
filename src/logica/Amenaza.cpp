#include "Amenaza.h"
Amenaza::Amenaza(int id, int moduloId):
id(id), moduloId(moduloId),activa(true){
}

Amenaza :: ~Amenaza(){

}

int Amenaza :: obtenerId() const{
    return id;
}

int Amenaza :: obtenerModuloId() const{
    return moduloId;
}

bool Amenaza :: estaActiva () const{
    return activa;
}

void Amenaza :: desactivar(){
    activa = false;
}
