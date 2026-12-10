#pragma once

#include "logica/Pila.hpp"
#include "logica/Mapa.h"
#include "logica/Recurso.h"
#include "logica/Inventario.h"
#include "logica/Reparacion.h"
#include "logica/GestorEventos.h"
#include "logica/Puntuaciones.hpp"
#include "logica/Intruso.h"
#include "logica/FugaDeGas.h"

#include <SFML/Graphics.hpp>   // sf::RenderWindow, la ventana del juego

#include <string>
#include <vector>

class Juego
{
    private:
        void procesarEventos();
        void actualizar();
        void dibujar();
        void prepararPartida();   // crea todo desde cero (sirve también para reiniciar)
        void dibujarMapa();

        sf::RenderWindow ventana;
        void irA(Estado nuevo);      // vacía la pila y deja solo esa pantalla
        void apilar(Estado nuevo);   // pone una pantalla encima (pausa, ayuda)
        void volver();               // quita la de arriba y regresa a la anterior

        int salaEnPunto(sf::Vector2f punto);   // qué sala está bajo ese punto (-1 si ninguna)

        Pila pila;     // la pantalla actual es pila.top()

        void dibujarTexto(const std::string& contenido, unsigned int tamano,
                  float x, float y, sf::Color color = sf::Color::White);

        sf::Font fuente;

        sf::Clock reloj;

        Nave nave;
        std::vector<sf::Vector2f> posiciones;   // dónde se dibuja cada sala (mismo orden que en la nave)
        int salaActual;
        int turno;
        Recurso oxigeno;
        Inventario inventario;
        Reparacion reparacion;
        GestorEventos gestor;

        void cargarAyuda();                         // lee ayuda.txt
        std::vector<std::string> lineasAyuda;       // una cadena por cada línea del archivo

        Puntuaciones records;
        int puntosPartida;
        void terminarPartida(bool gano);

        std::vector<std::string> sistemaEnSala;   // id del sistema de cada sala ("" si no hay)
        std::vector<Objeto> objetoEnSala;         // objeto que hay en cada sala
        std::vector<bool> hayObjeto;              // true si el objeto sigue ahí
        std::string mensaje;                      // aviso en pantalla
        float tiempoMensaje;                      // segundos que le quedan al aviso

        void recogerObjeto();
        void repararSala();

        Intruso* intruso;            // apunta al intruso (el dueño del objeto es el gestor)
        void turnoDelIntruso();      // lo mueve y revisa si te atrapó

        std::vector<int> idsFugas;          // ids de las fugas que ya aparecieron
        void procesarEventosDelTurno();     // crea fugas programadas y aplica su daño
        void sellarFuga();                  // desactiva la fuga de la sala actual

        std::string nombreJugador;     // lo que el jugador va escribiendo
        void guardarPuntaje();         // guarda nombre + puntos y pasa a Victoria

        sf::Texture texAstronauta, texAlien, texLlave, texCable, texBateria, texFondo, texFuga, texReparar;
        void cargarImagenes();
        bool dibujarImagen(const sf::Texture& tex, sf::Vector2f centro, float tamano);
        const sf::Texture& texturaDeObjeto(const std::string& id);
        void dibujarFondo(sf::Color velo = sf::Color(0, 0, 0, 120));   // imagen + velo encima
        void dibujarAnillo(sf::Vector2f centro, float radio, sf::Color color);   // aro de color con relleno suave
    public:
        Juego();          // crea la ventana
        void ejecutar();  // el ciclo del juego
};