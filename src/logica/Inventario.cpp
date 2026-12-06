#include "Inventario.h"
using namespace std;

Inventario::Inventario(int capacidadMax) : capacidadMax_(capacidadMax) {}

bool Inventario::agregar(const Objeto& objeto) {
    int pesoExtra = objeto.cantidad * objeto.pesoUnitario;
    if (objeto.cantidad <= 0 || pesoActual_ + pesoExtra > capacidadMax_) return false;

    auto it = objetos_.find(objeto.id);
    if (it != objetos_.end()) it->second.cantidad += objeto.cantidad;
    else objetos_[objeto.id] = objeto;

    pesoActual_ += pesoExtra;
    return true;
}

bool Inventario::usar(const string& id, int cantidad) {
    auto it = objetos_.find(id);
    if (it == objetos_.end() || cantidad <= 0 || it->second.cantidad < cantidad) return false;

    pesoActual_ -= cantidad * it->second.pesoUnitario;
    it->second.cantidad -= cantidad;
    if (it->second.cantidad == 0) objetos_.erase(it);
    return true;
}

bool Inventario::tiene(const string& id, int cantidad) const {
    return cantidadDe(id) >= cantidad;
}

int Inventario::cantidadDe(const string& id) const {
    auto it = objetos_.find(id);
    return it == objetos_.end() ? 0 : it->second.cantidad;
}

vector<string> Inventario::mostrar() const {
    vector<string> lineas;
    for (const auto& par : objetos_)
        lineas.push_back(par.second.nombre + " x" + to_string(par.second.cantidad));
    return lineas;
}

ostream& operator<<(ostream& os, const Inventario& inv) {
    os << "Inventario (" << inv.pesoActual_ << "/" << inv.capacidadMax_ << ")" << endl;
    if (inv.objetos_.empty()) os << "  (vacio)" << endl;
    for (const auto& par : inv.objetos_)
        os << "  - " << par.second.nombre << " x" << par.second.cantidad << endl;
    return os;
}