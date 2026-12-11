#include "Inventario.h"
using namespace std;

Inventario::Inventario(int capacidadMax) : capacidadMax_(capacidadMax) {}

bool Inventario::agregar(const Objeto& objeto) {
    int pesoExtra = objeto.cantidad * objeto.pesoUnitario;
    if (objeto.cantidad <= 0 || pesoActual_ + pesoExtra > capacidadMax_) return false;

    Objeto* existente = objetos_.buscar(objeto.id);
    if (existente != nullptr)
        existente->cantidad += objeto.cantidad;
    else
        objetos_.insertar(objeto.id, objeto);

    pesoActual_ += pesoExtra;
    return true;
}

bool Inventario::usar(const string& id, int cantidad) {
    Objeto* obj = objetos_.buscar(id);
    if (obj == nullptr || cantidad <= 0 || obj->cantidad < cantidad) return false;

    pesoActual_ -= cantidad * obj->pesoUnitario;
    obj->cantidad -= cantidad;
    if (obj->cantidad == 0) objetos_.eliminar(id);
    return true;
}

bool Inventario::tiene(const string& id, int cantidad) const {
    return cantidadDe(id) >= cantidad;
}

int Inventario::cantidadDe(const string& id) const {
    const Objeto* obj = objetos_.buscar(id);
    return obj == nullptr ? 0 : obj->cantidad;
}

vector<string> Inventario::mostrar() const {
    vector<string> lineas;
    for (const string& clave : objetos_.claves()) {
        const Objeto* obj = objetos_.buscar(clave);
        lineas.push_back(obj->nombre + " x" + to_string(obj->cantidad));
    }
    return lineas;
}

ostream& operator<<(ostream& os, const Inventario& inv) {
    os << "Inventario (" << inv.pesoActual_ << "/" << inv.capacidadMax_ << ")" << endl;
    if (inv.objetos_.vacia()) os << "  (vacio)" << endl;
    for (const string& clave : inv.objetos_.claves()) {
        const Objeto* obj = inv.objetos_.buscar(clave);
        os << "  - " << obj->nombre << " x" << obj->cantidad << endl;
    }
    return os;
}