#pragma once
// ============================================================
// TablaHash.hpp
// Tabla hash con encadenamiento (separate chaining).
// Guarda pares (clave -> valor), donde la clave es un string (el id).
// Se usara para el inventario (objetos por id) y los sistemas por id.
// ============================================================
#include <string>
#include <vector>
#include <list>
#include <cstddef>

template <typename V>
class TablaHash {
public:
    explicit TablaHash(std::size_t capacidadInicial = 16)
        : cubetas_(capacidadInicial < 4 ? 4 : capacidadInicial), n_(0) {}

    // Inserta un valor nuevo o actualiza uno existente.
    // Devuelve true si la clave era nueva.
    bool insertar(const std::string& clave, const V& valor) {
        if (V* existente = buscar(clave)) { *existente = valor; return false; }
        if (static_cast<double>(n_ + 1) / cubetas_.size() > 0.75)
            rehash(cubetas_.size() * 2);
        cubetas_[indice(clave)].push_back({clave, valor});
        ++n_;
        return true;
    }

    // Devuelve un puntero al valor, o nullptr si la clave no existe.
    V* buscar(const std::string& clave) {
        for (auto& nodo : cubetas_[indice(clave)])
            if (nodo.clave == clave) return &nodo.valor;
        return nullptr;
    }

    const V* buscar(const std::string& clave) const {
        for (const auto& nodo : cubetas_[indice(clave)])
            if (nodo.clave == clave) return &nodo.valor;
        return nullptr;
    }

    bool contiene(const std::string& clave) const { return buscar(clave) != nullptr; }

    // Elimina una clave. Devuelve true si existia.
    bool eliminar(const std::string& clave) {
        auto& lista = cubetas_[indice(clave)];
        for (auto it = lista.begin(); it != lista.end(); ++it) {
            if (it->clave == clave) { lista.erase(it); --n_; return true; }
        }
        return false;
    }

    std::size_t tamano() const { return n_; }
    bool vacia() const { return n_ == 0; }

    // Devuelve todas las claves (sirve para recorrer la tabla).
    std::vector<std::string> claves() const {
        std::vector<std::string> out;
        out.reserve(n_);
        for (const auto& lista : cubetas_)
            for (const auto& nodo : lista) out.push_back(nodo.clave);
        return out;
    }

private:
    struct Nodo { std::string clave; V valor; };
    std::vector<std::list<Nodo>> cubetas_;  // cada cubeta es una lista de nodos
    std::size_t n_;                         // cantidad de elementos guardados

    // Funcion hash djb2: convierte un string en un numero.
    static std::size_t hash(const std::string& s) {
        std::size_t h = 5381;
        for (unsigned char c : s) h = ((h << 5) + h) + c;
        return h;
    }

    // Decide en que cubeta cae una clave.
    std::size_t indice(const std::string& clave) const {
        return hash(clave) % cubetas_.size();
    }

    // Agranda la tabla y reacomoda todos los elementos.
    void rehash(std::size_t nuevaCap) {
        std::vector<std::list<Nodo>> viejas(nuevaCap);
        viejas.swap(cubetas_);
        for (auto& lista : viejas)
            for (auto& nodo : lista)
                cubetas_[indice(nodo.clave)].push_back(std::move(nodo));
    }
};