#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <ostream>

struct Objeto {
    std::string id;
    std::string nombre;
    int cantidad = 1;
    int pesoUnitario = 1;
};

namespace IdObjeto {
    inline const std::string LLAVE_INGLESA  = "llave_inglesa";
    inline const std::string KIT_REPARACION = "kit_reparacion";
    inline const std::string CABLE          = "cable";
    inline const std::string BATERIA        = "bateria";
    inline const std::string TARJETA_ACCESO = "tarjeta_acceso";
}

class Inventario {
public:
    explicit Inventario(int capacidadMax = 10);

    bool agregar(const Objeto& objeto);
    bool usar(const std::string& id, int cantidad = 1);
    bool tiene(const std::string& id, int cantidad = 1) const;
    int cantidadDe(const std::string& id) const;

    std::vector<std::string> mostrar() const;

    int pesoActual() const { return pesoActual_; }
    int capacidadMax() const { return capacidadMax_; }
    int espacioLibre() const { return capacidadMax_ - pesoActual_; }

    friend std::ostream& operator<<(std::ostream& os, const Inventario& inv);

private:
    std::unordered_map<std::string, Objeto> objetos_;
    int capacidadMax_;
    int pesoActual_ = 0;
};