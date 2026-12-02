#include "Juego.hpp"
#include <optional>

using namespace sf;
using namespace std;

Juego::Juego() : ventana(VideoMode({800, 600}), "Estacion Espacial en Crisis"), 
                 estado(Estado::Menu)
{
    ventana.setFramerateLimit(60);
    jugador.setRadius(20.f);
    jugador.setFillColor(Color::Green);
    jugador.setPosition({390.f, 290.f});
}

void Juego::procesarEventos()
{
    while (const optional evento = ventana.pollEvent())
    {
        if (evento->is<Event::Closed>())
            ventana.close();

        if (const auto* tecla = evento->getIf<Event::KeyPressed>())
        {
            switch (estado)
            {
                case Estado::Menu:
                    if (tecla->code == Keyboard::Key::Enter)
                        estado = Estado::Jugando;
                    else if (tecla->code == Keyboard::Key::Escape)
                        ventana.close();
                    break;

                case Estado::Jugando:
                    if (tecla->code == Keyboard::Key::Escape)
                        estado = Estado::Menu;
                    else if (tecla->code == Keyboard::Key::V)
                        estado = Estado::Victoria;   // temporal, para probar
                    else if (tecla->code == Keyboard::Key::D)
                        estado = Estado::Derrota;    // temporal, para probar
                    break;

                case Estado::Victoria:
                case Estado::Derrota:
                    if (tecla->code == Keyboard::Key::Enter)
                        estado = Estado::Menu;
                    break;
            }
        }
    }
}

void Juego::actualizar()
{

}

void Juego::dibujar()
{
    switch (estado)
    {
        case Estado::Menu:
            ventana.clear(Color(20, 20, 40));
            break;
        case Estado::Jugando:
            ventana.clear(Color(10, 40, 20));
            ventana.draw(jugador);
            break;
        case Estado::Victoria:
            ventana.clear(Color(20, 80, 20));
            break;
        case Estado::Derrota:
            ventana.clear(Color(80, 20, 20));
            break;
    }
    ventana.display();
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