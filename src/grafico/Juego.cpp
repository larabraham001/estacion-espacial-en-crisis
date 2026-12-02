#include "Juego.hpp"
#include <optional>
#include <iostream>   // cerr, para mostrar errores en la terminal
#include <string>

using namespace sf;
using namespace std;

Juego::Juego() : ventana(VideoMode({800, 600}), "Estacion Espacial en Crisis"), 
                 estado(Estado::Menu)
{
    ventana.setFramerateLimit(60);
    jugador.setRadius(20.f);
    jugador.setFillColor(Color::Green);
    jugador.setPosition({390.f, 290.f});

    if (!fuente.openFromFile(string(RUTA_ASSETS) + "fuentes/DejaVuSans-Bold.ttf"))
    {
        cerr << "No se pudo cargar la fuente\n";
        ventana.close();   // sin fuente no seguimos; ejecutar() termina solo
    }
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
            dibujarTexto("ESTACION ESPACIAL EN CRISIS", 36, 120.f, 200.f);
            dibujarTexto("Presiona ENTER para jugar", 24, 240.f, 320.f);
            dibujarTexto("ESC para salir", 18, 330.f, 380.f, Color(150, 150, 150));
            break;
        
        case Estado::Jugando:
            ventana.clear(sf::Color(10, 40, 20));
            ventana.draw(jugador);
            dibujarTexto("JUGANDO", 20, 20.f, 20.f);
            dibujarTexto("ESC menu  |  V victoria  |  D derrota  (solo pruebas)", 16,
                         20.f, 560.f, sf::Color(150, 150, 150));
            break;

        case Estado::Victoria:
            ventana.clear(sf::Color(20, 80, 20));
            dibujarTexto("MISION CUMPLIDA", 48, 190.f, 200.f, sf::Color(180, 255, 180));
            dibujarTexto("La estacion esta a salvo", 24, 270.f, 300.f);
            dibujarTexto("ENTER para volver al menu", 20, 285.f, 400.f, sf::Color(200, 200, 200));
            break;

        case Estado::Derrota:
            ventana.clear(sf::Color(80, 20, 20));
            dibujarTexto("ESTACION PERDIDA", 48, 175.f, 200.f, sf::Color(255, 120, 120));
            dibujarTexto("El saboteador gano esta vez", 24, 250.f, 300.f);
            dibujarTexto("ENTER para volver al menu", 20, 285.f, 400.f, sf::Color(200, 200, 200));
            break;
    }
    
    ventana.display();
}

void Juego::dibujarTexto(const string& contenido, unsigned int tamano,
                         float x, float y, Color color)
{
    Text texto(fuente, contenido, tamano);
    texto.setFillColor(color);
    texto.setPosition({x, y});
    ventana.draw(texto);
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