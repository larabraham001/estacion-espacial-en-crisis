#pragma once
#include <SFML/Graphics.hpp>   // sf::RenderWindow, la ventana del juego

enum class Estado { Menu, Jugando, Victoria, Derrota }; // Pantallas del juego

class Juego
{
    private:
        void procesarEventos();
        void actualizar();
        void dibujar();

        sf::RenderWindow ventana;
        sf::CircleShape jugador;
        Estado estado;      // En qué pantalla estamos
    
    public:
        Juego();          // crea la ventana
        void ejecutar();  // el ciclo del juego
};