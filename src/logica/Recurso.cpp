#include "Recurso.h"
#include <utility>
using namespace std;

Recurso::Recurso(string nombre, int maximo, float consumoPorSegundo)
    : nombre_(move(nombre)), actual_(maximo), maximo_(maximo),
      consumoPorSegundo_(consumoPorSegundo) {}

Recurso& Recurso::operator-=(int cantidad) {
    actual_ -= cantidad;
    if (actual_ < 0) actual_ = 0;
    return *this;
}

Recurso& Recurso::operator+=(int cantidad) {
    actual_ += cantidad;
    if (actual_ > maximo_) actual_ = maximo_;
    return *this;
}

void Recurso::actualizar(float dt) {
    acumulado_ += consumoPorSegundo_ * dt;
    int perdida = static_cast<int>(acumulado_);
    if (perdida > 0) {
        *this -= perdida;
        acumulado_ -= perdida;
    }
}

ostream& operator<<(ostream& os, const Recurso& r) {
    return os << r.nombre_ << ": " << r.actual_ << "/" << r.maximo_;
}