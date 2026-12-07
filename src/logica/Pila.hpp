#pragma once
#include "Estado.hpp"

const int CAPACIDAD_PILA = 10;   // suficiente para las pantallas que tendrá el juego

class Pila
{
    public:
        Pila();                         // constructor, crea una pila vacía
        void push(Estado e);            // agrega arriba
        void pop();                     // quita el de arriba
        Estado top() const;             // el de arriba, sin quitarlo
        bool empty() const;             // true si no hay nada
        bool full() const;              // true si ya no cabe nada
        int size() const;               // cuantos hay

    private:
        Estado datos[CAPACIDAD_PILA];   // arreglo que guarda los elementos
        int cima;                       // posicion del tope; vale -1 si esta vacia
};