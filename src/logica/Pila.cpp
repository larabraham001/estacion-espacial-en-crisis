#include "Pila.hpp"
#include <iostream>   // std::cerr, para mostrar errores

Pila::Pila() : cima(-1) {}

void Pila::push(Estado e)
{
    if (full())
    {
        std::cerr << "Error: pila llena, no se puede apilar\n";
        return;
    }
    datos[++cima] = e;
}

void Pila::pop()
{
    if (empty())
    {
        std::cerr << "Error: pila vacia, no se puede desapilar\n";
        return;
    }
    --cima;
}

Estado Pila::top() const
{
    if (empty())
    {
        std::cerr << "Error: pila vacia, no hay tope\n";
        return Estado::Menu; // valor por defecto
    }
    return datos[cima];
}

bool Pila::empty() const
{
    return cima == -1;
}

bool Pila::full() const
{
    return cima == CAPACIDAD_PILA - 1;
}

int Pila::size() const
{
    return cima + 1;
}