#include "Juego.hpp"
#include <optional>

using namespace sf;
using namespace std;

void Juego::procesarEventos()
{
    while (const optional evento = ventana.pollEvent())
    {
        if (evento->is<Event::Closed>())
            ventana.close();
    }
}

void Juego::actualizar()
{

}

void Juego::dibujar()
{
    ventana.clear(Color(20, 20, 40));
    ventana.draw(jugador);
    ventana.display();
}

Juego::Juego() : ventana(VideoMode({800, 600}), "Estacion Espacial en Crisis")
{
    ventana.setFramerateLimit(60);
    jugador.setRadius(20.f);
    jugador.setFillColor(Color::Green);
    jugador.setPosition({390.f, 290.f});
}

void Juego::ejecutar()
{
    while (ventana.isOpen())
    {
        procesarEventos();
        actualizar();
        dibujar();
    }
}