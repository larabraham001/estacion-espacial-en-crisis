#pragma once
#include <SFML/Graphics.hpp>   // sf::RenderWindow, la ventana del juego
#include <string>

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
        void dibujarTexto(const std::string& contenido, unsigned int tamano,
                  float x, float y, sf::Color color = sf::Color::White);

        sf::Font fuente;
    
    public:
        Juego();          // crea la ventana
        void ejecutar();  // el ciclo del juego
};