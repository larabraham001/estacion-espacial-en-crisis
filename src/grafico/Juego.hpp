#pragma once
#include <SFML/Graphics.hpp>   // sf::RenderWindow, la ventana del juego

class Juego
{
    private:
        void procesarEventos();
        void actualizar();
        void dibujar();

        sf::RenderWindow ventana;
        // temporal: el círculo de prueba, lo quitamos más adelante
        sf::CircleShape jugador;
    
    public:
        Juego();          // crea la ventana
        void ejecutar();  // el ciclo del juego
};