#pragma once
#include "Inventario.h"
#include <string>
#include <vector>
#include <utility>
#include <unordered_map>

struct Sistema {
    std::string id;
    std::string nombre;
    bool reparado = false;
    std::vector<std::pair<std::string, int>> requisitos;
};

enum class ResultadoReparacion {
    Exito,
    SistemaNoExiste,
    YaReparado,
    FaltanDependencias,
    FaltanObjetos
};

class Reparacion {
public:
    bool agregarSistema(const Sistema& sistema);
    bool agregarDependencia(const std::string& idSistema, const std::string& idDependencia);

    bool ordenReparacion(std::vector<std::string>& orden) const;

    bool puedeReparar(const std::string& id, const Inventario& inv) const;
    ResultadoReparacion reparar(const std::string& id, Inventario& inv);

    bool todoReparado() const;
    const Sistema* obtener(const std::string& id) const;
    std::vector<std::string> mostrar() const;

private:
    std::unordered_map<std::string, Sistema> sistemas_;
    std::unordered_map<std::string, std::vector<std::string>> dependencias_;
    std::unordered_map<std::string, std::vector<std::string>> dependientes_;
};