#include "Reparacion.h"
#include <queue>
using namespace std;

bool Reparacion::agregarSistema(const Sistema& sistema) {
    if (sistemas_.count(sistema.id)) return false;
    sistemas_[sistema.id] = sistema;
    dependencias_[sistema.id];
    dependientes_[sistema.id];
    return true;
}

bool Reparacion::agregarDependencia(const string& idSistema, const string& idDependencia) {
    if (!sistemas_.count(idSistema) || !sistemas_.count(idDependencia)) return false;
    if (idSistema == idDependencia) return false;
    dependencias_[idSistema].push_back(idDependencia);
    dependientes_[idDependencia].push_back(idSistema);
    return true;
}

bool Reparacion::ordenReparacion(vector<string>& orden) const {
    orden.clear();
    unordered_map<string, int> gradoEntrada;
    queue<string> cola;

    for (const auto& par : sistemas_) {
        int g = static_cast<int>(dependencias_.at(par.first).size());
        gradoEntrada[par.first] = g;
        if (g == 0) cola.push(par.first);
    }

    while (!cola.empty()) {
        string actual = cola.front();
        cola.pop();
        orden.push_back(actual);
        for (const auto& siguiente : dependientes_.at(actual))
            if (--gradoEntrada[siguiente] == 0) cola.push(siguiente);
    }
    return orden.size() == sistemas_.size();
}

bool Reparacion::puedeReparar(const string& id, const Inventario& inv) const {
    auto it = sistemas_.find(id);
    if (it == sistemas_.end() || it->second.reparado) return false;
    for (const auto& dep : dependencias_.at(id))
        if (!sistemas_.at(dep).reparado) return false;
    for (const auto& req : it->second.requisitos)
        if (!inv.tiene(req.first, req.second)) return false;
    return true;
}

ResultadoReparacion Reparacion::reparar(const string& id, Inventario& inv) {
    auto it = sistemas_.find(id);
    if (it == sistemas_.end()) return ResultadoReparacion::SistemaNoExiste;
    if (it->second.reparado) return ResultadoReparacion::YaReparado;

    for (const auto& dep : dependencias_.at(id))
        if (!sistemas_.at(dep).reparado) return ResultadoReparacion::FaltanDependencias;
    for (const auto& req : it->second.requisitos)
        if (!inv.tiene(req.first, req.second)) return ResultadoReparacion::FaltanObjetos;

    for (const auto& req : it->second.requisitos) inv.usar(req.first, req.second);
    it->second.reparado = true;
    return ResultadoReparacion::Exito;
}

bool Reparacion::todoReparado() const {
    for (const auto& par : sistemas_)
        if (!par.second.reparado) return false;
    return true;
}

const Sistema* Reparacion::obtener(const string& id) const {
    auto it = sistemas_.find(id);
    return it == sistemas_.end() ? nullptr : &it->second;
}

vector<string> Reparacion::mostrar() const {
    vector<string> lineas;
    for (const auto& par : sistemas_)
        lineas.push_back(par.second.nombre + (par.second.reparado ? " [REPARADO]" : " [DANADO]"));
    return lineas;
}