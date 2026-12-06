#pragma once
#include "logica/Pila.hpp"
#include <SFML/Graphics.hpp>   // sf::RenderWindow, la ventana del juego
#include <string>


class Juego
{
    private:
        void procesarEventos();
        void actualizar();
        void dibujar();

        sf::RenderWindow ventana;
        sf::CircleShape jugador;
        void irA(Estado nuevo);      // vacía la pila y deja solo esa pantalla
        void apilar(Estado nuevo);   // pone una pantalla encima (pausa, ayuda)
        void volver();               // quita la de arriba y regresa a la anterior

        Pila pila;     // la pantalla actual es pila.top()

        void dibujarTexto(const std::string& contenido, unsigned int tamano,
                  float x, float y, sf::Color color = sf::Color::White);

        sf::Font fuente;
    
    public:
        Juego();          // crea la ventana
        void ejecutar();  // el ciclo del juego
};