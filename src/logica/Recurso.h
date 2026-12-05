#pragma once
#include <string>
#include <ostream>

// Recurso limitado (oxigeno o energia) que baja con el tiempo.
class Recurso {
public:
    Recurso(std::string nombre = "Oxigeno", int maximo = 100, float consumoPorSegundo = 1.0f);

    Recurso& operator-=(int cantidad);   // gasta (nunca baja de 0)
    Recurso& operator+=(int cantidad);   // recarga (nunca pasa del maximo)

    void actualizar(float dt);           // el juego lo llama cada frame con el delta time

    bool agotado() const { return actual_ <= 0; }
    int actual() const { return actual_; }
    int maximo() const { return maximo_; }
    float porcentaje() const { return maximo_ > 0 ? static_cast<float>(actual_) / maximo_ : 0.f; }
    const std::string& nombre() const { return nombre_; }

    friend std::ostream& operator<<(std::ostream& os, const Recurso& r);

private:
    std::string nombre_;
    int actual_;
    int maximo_;
    float consumoPorSegundo_;
    float acumulado_ = 0.f;              // fraccion de consumo pendiente
};