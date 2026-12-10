#include "Juego.hpp"
#include <optional>   // optional, para pollEvent() y getIf() (SFML)
#include <iostream>   // cerr, para mostrar errores en la terminal
#include <string>
#include <fstream>   // ifstream, para leer archivos de texto
#include <memory>    // unique_ptr y make_unique (punteros inteligentes)

using namespace sf;
using namespace std;

Juego::Juego() : ventana(VideoMode({800, 600}), "Estacion Espacial en Crisis", Style::Titlebar | Style::Close)
{
    ventana.setFramerateLimit(60);

    if (!fuente.openFromFile(string(RUTA_ASSETS) + "fuentes/DejaVuSans-Bold.ttf"))
    {
        cerr << "No se pudo cargar la fuente\n";
        ventana.close();   // sin fuente no seguimos; ejecutar() termina solo
    }
    cargarImagenes();       // lee las imagenes de assets/imagenes
    cargarAyuda();          // lee assets/ayuda.txt
    puntosPartida = 0;
    records.cargar(string(RUTA_ASSETS) + "puntuaciones.dat");

    pila.push(Estado::Menu);

    tiempoMensaje = 0.f;
    intruso = nullptr;
    prepararPartida();
}

void Juego::cargarImagenes()
{
    string ruta = string(RUTA_ASSETS) + "imagenes/";
    if (!texFondo.loadFromFile(ruta + "fondo.png")) cerr << "Falta fondo.png\n";
    if (!texAstronauta.loadFromFile(ruta + "astronauta.png")) cerr << "Falta astronauta.png\n";
    if (!texAlien.loadFromFile(ruta + "alien.png")) cerr << "Falta alien.png\n";
    if (!texLlave.loadFromFile(ruta + "llave.png")) cerr << "Falta llave.png\n";
    if (!texCable.loadFromFile(ruta + "cable.png")) cerr << "Falta cable.png\n";
    if (!texBateria.loadFromFile(ruta + "bateria.png")) cerr << "Falta bateria.png\n";
    if (!texFuga.loadFromFile(ruta + "fuga.png")) cerr << "Falta fuga.png\n";
    if (!texReparar.loadFromFile(ruta + "reparar.png")) cerr << "Falta reparar.png\n";

        // suaviza las imagenes al escalarlas
    for (Texture* t : {&texFondo, &texAstronauta, &texAlien, &texLlave, &texCable, &texBateria, &texFuga, &texReparar})
    {
        t->setSmooth(true);
        if (!t->generateMipmap())  // true si se pudieron crear
            cerr << "No se pudo generar mipmap de una imagen\n";
    }
}

// Dibuja la imagen centrada en 'centro' con ese alto. Devuelve false si no se cargó.
bool Juego::dibujarImagen(const Texture& tex, Vector2f centro, float tamano)
{
    if (tex.getSize().x == 0)
        return false;                          // no hay imagen: el que llama dibuja una figura simple

    Sprite sprite(tex);
    sprite.setOrigin(Vector2f(tex.getSize()) / 2.f);
    float escala = tamano / static_cast<float>(tex.getSize().y);
    sprite.setScale({escala, escala});
    sprite.setPosition(centro);
    ventana.draw(sprite);
    return true;
}

void Juego::dibujarFondo(Color velo)
{
    Sprite fondo(texFondo);
    fondo.setScale({800.f / texFondo.getSize().x, 600.f / texFondo.getSize().y});   // ajusta a la ventana
    ventana.draw(fondo);

    RectangleShape capa({800.f, 600.f});    // el velo oscuro encima del fondo
    capa.setFillColor(velo);
    ventana.draw(capa);
}

const Texture& Juego::texturaDeObjeto(const string& id)
{
    if (id == IdObjeto::LLAVE_INGLESA)
        return texLlave;
    if (id == IdObjeto::CABLE)
        return texCable;
    return texBateria;
}

void Juego::cargarAyuda()
{
    lineasAyuda.clear();

    ifstream archivo(string(RUTA_ASSETS) + "ayuda.txt");
    if (!archivo.is_open())                      // verificamos que sí abrió
    {
        cerr << "No se pudo abrir ayuda.txt\n";
        lineasAyuda.push_back("No se encontro el archivo de ayuda.");
        return;
    }

    string linea;
    while (getline(archivo, linea))              // lee una línea a la vez
    {
        lineasAyuda.push_back(linea);
    }

    archivo.close();                             // cerramos el archivo
}

int Juego::salaEnPunto(Vector2f punto)
{
    for (int i = 0; i < nave.cantidadSalas(); i++)
    {
        float dx = punto.x - posiciones[i].x;
        float dy = punto.y - posiciones[i].y;
        if (dx * dx + dy * dy <= 25.f * 25.f)   // ¿cae dentro del círculo de radio 25?
            return i;
    }
    return -1;   // el clic no cayó en ninguna sala
}

void Juego::prepararPartida()
{
    // Yarik
    nave = Nave();     // vacía todo, así el reinicio funciona

    nave.agregarSala("Puente", 50);
    nave.agregarSala("Cafeteria", 80);
    nave.agregarSala("Reactor", 40);
    nave.agregarSala("Laboratorio", 60);
    nave.agregarSala("Motores", 70);
    nave.agregarSala("Seguridad", 30);
    nave.agregarSala("Enfermeria", 45);
    nave.agregarSala("Almacen", 55);

    nave.conectar(0, 1, 10);
    nave.conectar(1, 2, 35);
    nave.conectar(1, 3, 20);
    nave.conectar(2, 5, 30);
    nave.conectar(3, 5, 20);
    nave.conectar(5, 4, 15);
    nave.conectar(0, 6, 25);
    nave.conectar(6, 3, 20);
    nave.conectar(4, 7, 20);
    nave.conectar(7, 3, 30);

    posiciones = { {100.f, 300.f}, {250.f, 300.f}, {400.f, 150.f},
                   {400.f, 450.f}, {700.f, 300.f}, {550.f, 300.f},
                   {250.f, 500.f}, {650.f, 450.f} };
    salaActual = 0;
    turno = 0;
    oxigeno = Recurso("Oxigeno", 100, 0.4f);

    inventario = Inventario(10);
    reparacion = Reparacion();
    sistemaEnSala.assign(nave.cantidadSalas(), "");
    objetoEnSala.assign(nave.cantidadSalas(), Objeto());
    hayObjeto.assign(nave.cantidadSalas(), false);

    // objetos en las salas
    objetoEnSala[0] = Objeto{IdObjeto::LLAVE_INGLESA, "Llave inglesa", 1, 2};
    objetoEnSala[1] = Objeto{IdObjeto::CABLE, "Cable", 1, 1};
    objetoEnSala[3] = Objeto{IdObjeto::BATERIA, "Bateria", 1, 2};
    hayObjeto[0] = hayObjeto[1] = hayObjeto[3] = true;

    // sistemas por reparar
    Sistema reactor;
    reactor.id = "reactor";
    reactor.nombre = "Reactor";
    reactor.requisitos = { {IdObjeto::LLAVE_INGLESA, 1}, {IdObjeto::CABLE, 1} };
    reparacion.agregarSistema(reactor);

    Sistema motores;
    motores.id = "motores";
    motores.nombre = "Motores";
    motores.requisitos = { {IdObjeto::BATERIA, 1} };
    reparacion.agregarSistema(motores);

    reparacion.agregarDependencia("motores", "reactor");   // motores necesita el reactor

    sistemaEnSala[2] = "reactor";   // sala 2 = Reactor
    sistemaEnSala[4] = "motores";   // sala 4 = Motores

    gestor = GestorEventos();                 // vacía las amenazas de la partida anterior
    unique_ptr<Intruso> nuevo = make_unique<Intruso>(1, 5);   // id 1, empieza en Seguridad (sala 5)
    intruso = nuevo.get();                    // guardamos la dirección para usarlo
    gestor.registrarAmenaza(std::move(nuevo));     // el gestor se vuelve su dueño
    
    idsFugas.clear();
    // Evento(id, turno en que ocurre, sala, id de la amenaza que aparece)
    gestor.programarEvento(Evento(1, 4, 1, 2));    // turno 4: fuga en Cafeteria
    gestor.programarEvento(Evento(2, 8, 3, 3));    // turno 8: fuga en Laboratorio
    gestor.programarEvento(Evento(3, 12, 2, 4));   // turno 12: fuga en Reactor

    reloj.restart();
}

void Juego::dibujarMapa()
{
    // 1) líneas entre salas vecinas
    for (int i = 0; i < nave.cantidadSalas(); i++)
        for (int j = i + 1; j < nave.cantidadSalas(); j++)
            if (nave.esVecina(i, j))
            {
                Vertex linea[] = { {posiciones[i], Color(120, 120, 160)},
                                   {posiciones[j], Color(120, 120, 160)} };
                ventana.draw(linea, 2, PrimitiveType::Lines);
            }

    // 2) un círculo por sala, la actual en verde
    for (int i = 0; i < nave.cantidadSalas(); i++)
    {
        CircleShape sala(25.f);
        sala.setOrigin({25.f, 25.f});               // el centro es el punto de dibujo
        sala.setPosition(posiciones[i]);
        if (intruso != nullptr && intruso->estaActiva() && intruso->obtenerModuloId() == i)
            sala.setFillColor(Color(200, 40, 40));      // sala del intruso: roja
        else if (i == salaActual)
            sala.setFillColor(Color::Green);
        else if (nave.esVecina(salaActual, i))
            sala.setFillColor(Color(130, 130, 190));    // vecina: se puede ir
        else
            sala.setFillColor(Color(80, 80, 110));
        ventana.draw(sala);
        if (i == salaActual)
            dibujarImagen(texAstronauta, posiciones[i], 56.f);

        if (hayObjeto[i])
        {
            Vector2f p(posiciones[i].x + 22.f, posiciones[i].y - 22.f);
            dibujarAnillo(p, 18.f, Color::Green);                         // ← nueva
            if (!dibujarImagen(texturaDeObjeto(objetoEnSala[i].id), p, 28.f))
            {
                CircleShape marca(6.f);
                marca.setFillColor(Color::Yellow);
                marca.setPosition({posiciones[i].x + 12.f, posiciones[i].y - 24.f});
                ventana.draw(marca);
            }
        }

        if (!sistemaEnSala[i].empty())
        {
            const Sistema* s = reparacion.obtener(sistemaEnSala[i]);
            if (s != nullptr && !s->reparado)
            {
                Vector2f p(posiciones[i].x - 22.f, posiciones[i].y - 22.f);
                if (!dibujarImagen(texReparar, p, 28.f))
                {
                    CircleShape marca(6.f);
                    marca.setFillColor(Color::Red);
                    marca.setPosition({posiciones[i].x - 18.f, posiciones[i].y - 24.f});
                    ventana.draw(marca);
                }
            }
        }

        dibujarTexto(nave.obtenerNombre(i), 14, posiciones[i].x - 30.f, posiciones[i].y + 30.f);
    }

    if (intruso != nullptr && intruso->estaActiva())
    {
        Vector2f p = posiciones[intruso->obtenerModuloId()];
        if (!dibujarImagen(texAlien, p, 50.f))
        {
            CircleShape marca(12.f);
            marca.setOrigin({12.f, 12.f});
            marca.setFillColor(Color::Red);
            marca.setPosition(p);
            ventana.draw(marca);
        }
    }

        for (int id : idsFugas)
    {
        Amenaza* amenaza = gestor.buscarAmenaza(id);
        if (amenaza != nullptr && amenaza->estaActiva())
        {
            Vector2f sala = posiciones[amenaza->obtenerModuloId()];
            Vector2f p(sala.x + 22.f, sala.y + 18.f);
            dibujarAnillo(p, 22.f, Color(255, 150, 0));
            if (!dibujarImagen(texFuga, p, 34.f))
            {
                CircleShape marca(8.f);
                marca.setFillColor(Color(255, 150, 0));
                marca.setPosition({sala.x - 8.f, sala.y + 8.f});
                ventana.draw(marca);
            }
        }
    }
}

void Juego::irA(Estado nuevo)
{
    while (!pila.empty())   // vaciar pila
        pila.pop();
    pila.push(nuevo);
}

void Juego::apilar(Estado nuevo)
{
    pila.push(nuevo);
}

void Juego::volver()
{
    if (pila.size() > 1)    // nunca dejamos la pila vacía
        pila.pop();
}

void Juego::procesarEventos()
{
    Estado estadoInicial = pila.top();   // para ignorar la letra con la que se ganó

    while (const optional evento = ventana.pollEvent())
    {
        if (evento->is<Event::Closed>())
            ventana.close();

        if (const auto* tecla = evento->getIf<Event::KeyPressed>())
        {
            switch (pila.top())
            {
                case Estado::Menu:
                    if (tecla->code == Keyboard::Key::Enter)
                    {   
                        prepararPartida();
                        irA(Estado::Jugando);
                    }
                    else if (tecla->code == Keyboard::Key::H)
                        apilar(Estado::Ayuda);
                    else if (tecla->code == Keyboard::Key::Escape)
                        ventana.close();
                    else if (tecla->code == Keyboard::Key::T)
                        apilar(Estado::Records);
                    break;

                case Estado::Jugando:
                    if (tecla->code == Keyboard::Key::Escape || tecla->code == Keyboard::Key::P)
                        apilar(Estado::Pausa);
                    else if (tecla->code == Keyboard::Key::E)
                        recogerObjeto();
                    else if (tecla->code == Keyboard::Key::R)
                        repararSala();
                    else if (tecla->code == Keyboard::Key::F)
                        sellarFuga();
                    break;
                
                case Estado::Pausa:
                    if (tecla->code == Keyboard::Key::Escape || tecla->code == Keyboard::Key::P)
                        volver();
                    else if (tecla->code == Keyboard::Key::H)
                        apilar(Estado::Ayuda);
                    else if (tecla->code == Keyboard::Key::M)
                        irA(Estado::Menu);
                    break;
                case Estado::Ayuda:
                    if (tecla->code == Keyboard::Key::Escape || tecla->code == Keyboard::Key::H)
                        volver();
                    break;
                case Estado::Records:
                    if (tecla->code == Keyboard::Key::Escape || tecla->code == Keyboard::Key::T)
                        volver();
                    break;
                
                case Estado::Nombre:
                    if (tecla->code == Keyboard::Key::Enter)
                        guardarPuntaje();
                    else if (tecla->code == Keyboard::Key::Backspace && !nombreJugador.empty())
                        nombreJugador.pop_back();
                    break;

                case Estado::Victoria:
                case Estado::Derrota:
                    if (tecla->code == Keyboard::Key::Enter)
                        irA(Estado::Menu);
                    break;
            }
        }

        if (const auto* texto = evento->getIf<Event::TextEntered>())
        {
            if (pila.top() == Estado::Nombre && estadoInicial == Estado::Nombre)
            {
                // solo letras, números y símbolos normales (códigos 32 a 126)
                if (texto->unicode >= 32 && texto->unicode < 127
                    && static_cast<int>(nombreJugador.size()) < LARGO_NOMBRE - 1)
                    nombreJugador.push_back(static_cast<char>(texto->unicode));
            }
        }

        if (const auto* clic = evento->getIf<Event::MouseButtonPressed>())
        {
            if (pila.top() == Estado::Jugando && clic->button == Mouse::Button::Left)
            {
                int destino = salaEnPunto(Vector2f(clic->position));
                if (destino != -1 && nave.esVecina(salaActual, destino))
                {
                    salaActual = destino;
                    turno++;
                    oxigeno -= 5;      // moverse cuesta oxígeno (usa el operador -= de Roy)
                    procesarEventosDelTurno();
                    turnoDelIntruso();
                }
            }
        }
    }
}

void Juego::actualizar()
{
    float dt = reloj.restart().asSeconds();   // segundos desde el cuadro anterior
    if (tiempoMensaje > 0.f)
        tiempoMensaje -= dt;
    if (pila.top() != Estado::Jugando)
        return;                               // en menú o pausa el oxígeno no baja

    oxigeno.actualizar(dt);
    if (oxigeno.agotado())
        terminarPartida(false);
}

void Juego::dibujar()
{
    switch (pila.top())
    {
        case Estado::Menu:
            dibujarFondo(Color(0, 0, 20, 100));
            dibujarTexto("ESTACION ESPACIAL EN CRISIS", 36, 120.f, 200.f);
            dibujarTexto("Presiona ENTER para jugar", 24, 240.f, 320.f);
            dibujarTexto("H para ayuda", 18, 340.f, 350.f, Color(150, 150, 150));
            dibujarTexto("T para records", 18, 330.f, 380.f, Color(150, 150, 150));
            dibujarTexto("ESC para salir", 18, 330.f, 410.f, Color(150, 150, 150));
            break;
        
        case Estado::Jugando:
        {
            dibujarFondo(Color(0, 0, 0, 120));
            dibujarMapa();
            dibujarTexto("Sala: " + nave.obtenerNombre(salaActual), 20, 20.f, 20.f);
            dibujarTexto("Turno: " + to_string(turno), 20, 20.f, 50.f);
            dibujarTexto("Oxigeno: " + to_string(oxigeno.actual()) + "/" + to_string(oxigeno.maximo()), 20, 20.f, 80.f);
            dibujarTexto("E recoger | R reparar | F sellar fuga | ESC pausa", 16, 20.f, 560.f, Color(150, 150, 150));
            dibujarTexto("Inventario:", 18, 600.f, 20.f);
            vector<string> items = inventario.mostrar();
            for (size_t i = 0; i < items.size(); i++)
                dibujarTexto(items[i], 16, 600.f, 46.f + i * 22.f);

            if (tiempoMensaje > 0.f)
                dibujarTexto(mensaje, 20, 20.f, 520.f, Color::Yellow);
            break;
        }
        case Estado::Pausa:
        {
            dibujarFondo(Color(0, 0, 0, 120));
            dibujarMapa();                              // la partida se sigue viendo
            RectangleShape velo({800.f, 600.f});
            velo.setFillColor(Color(0, 0, 0, 160));     // negro, algo transparente
            ventana.draw(velo);
            dibujarTexto("PAUSA", 48, 320.f, 180.f);
            dibujarTexto("ESC/P continuar  |  H ayuda  |  M menu", 20, 190.f, 300.f);
            break;
        }

        case Estado::Ayuda:
            dibujarFondo(Color(0, 0, 0, 210));
            dibujarTexto("AYUDA", 36, 320.f, 20.f);
            for (size_t i = 0; i < lineasAyuda.size(); i++)
                dibujarTexto(lineasAyuda[i], 18, 60.f, 90.f + i * 26.f);
            dibujarTexto("H / ESC para volver", 16, 300.f, 560.f, Color(150, 150, 150));
            break;

        case Estado::Victoria:
        {
            dibujarFondo(Color(0, 60, 0, 140));
            dibujarTexto("MISION CUMPLIDA", 48, 190.f, 200.f, Color(180, 255, 180));
            dibujarTexto("La estacion esta a salvo", 24, 270.f, 300.f);
            dibujarTexto("ENTER para volver al menu", 20, 285.f, 400.f, Color(200, 200, 200));
            dibujarTexto("Puntos: " + to_string(puntosPartida), 24, 330.f, 350.f);
            break;
        }
        case Estado::Derrota:
        {
            dibujarFondo(Color(80, 0, 0, 140));
            dibujarTexto("ESTACION PERDIDA", 48, 175.f, 200.f, Color(255, 120, 120));
            dibujarTexto("El saboteador gano esta vez", 24, 250.f, 300.f);
            dibujarTexto("ENTER para volver al menu", 20, 285.f, 400.f, Color(200, 200, 200));
            break;
        }
        case Estado::Records:
            dibujarFondo(Color(0, 0, 0, 170));
            dibujarTexto("MEJORES PUNTUACIONES", 32, 200.f, 50.f);
            if (records.cantidad() == 0)
                dibujarTexto("Aun no hay puntuaciones", 20, 260.f, 200.f, Color(150, 150, 150));
            for (int i = 0; i < records.cantidad(); i++)
            {
                string linea = to_string(i + 1) + ". " + records.obtener(i).nombre +
                            "   " + to_string(records.obtener(i).puntos);
                dibujarTexto(linea, 24, 250.f, 140.f + i * 50.f);
            }
            dibujarTexto("ESC / T para volver", 16, 300.f, 560.f, Color(150, 150, 150));
            break;
        
        case Estado::Nombre:
            dibujarFondo(Color(0, 60, 0, 140));
            dibujarTexto("MISION CUMPLIDA", 48, 190.f, 120.f, Color(180, 255, 180));
            dibujarTexto("Puntos: " + to_string(puntosPartida), 28, 320.f, 220.f);
            dibujarTexto("Escribe tu nombre:", 24, 280.f, 300.f);
            dibujarTexto(nombreJugador + "_", 32, 280.f, 340.f, Color::Yellow);
            dibujarTexto("ENTER para guardar", 18, 310.f, 440.f, Color(200, 200, 200));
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

void Juego::terminarPartida(bool gano)
{
    if (gano)
    {
        puntosPartida = oxigeno.actual() * 10 - turno * 2;
        if (puntosPartida < 0)
            puntosPartida = 0;
        nombreJugador.clear();        // empieza con el nombre vacío
        irA(Estado::Nombre);          // primero pedimos el nombre
    }
    else
    {
        irA(Estado::Derrota);
    }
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

void Juego::recogerObjeto()
{
    if (!hayObjeto[salaActual])
    {
        mensaje = "No hay nada que recoger aqui";
    }
    else if (inventario.agregar(objetoEnSala[salaActual]))
    {
        mensaje = "Recogiste: " + objetoEnSala[salaActual].nombre;
        hayObjeto[salaActual] = false;
    }
    else
    {
        mensaje = "Inventario lleno";
    }
    tiempoMensaje = 3.f;
}

void Juego::repararSala()
{
    string id = sistemaEnSala[salaActual];
    if (id.empty())
    {
        mensaje = "No hay nada que reparar aqui";
        tiempoMensaje = 3.f;
        return;
    }

    switch (reparacion.reparar(id, inventario))
    {
        case ResultadoReparacion::Exito:
            mensaje = "Sistema reparado";
            if (reparacion.todoReparado())
                terminarPartida(true);
            break;
        case ResultadoReparacion::YaReparado:
            mensaje = "Ya estaba reparado";
            break;
        case ResultadoReparacion::FaltanDependencias:
            mensaje = "Primero repara otro sistema";
            break;
        case ResultadoReparacion::FaltanObjetos:
            mensaje = "Te faltan objetos";
            break;
        case ResultadoReparacion::SistemaNoExiste:
            break;
    }
    tiempoMensaje = 3.f;
}

void Juego::turnoDelIntruso()
{
    if (intruso == nullptr || !intruso->estaActiva())
        return;

    if (turno % 3 == 0)                        // se mueve cada 3 turnos tuyos
        intruso->avanzarHacia(nave, salaActual);

    if (intruso->obtenerModuloId() == salaActual)
    {
        mensaje = "El intruso te atrapo";
        tiempoMensaje = 3.f;
        terminarPartida(false);
    }
}

void Juego::procesarEventosDelTurno()
{
    // 1) eventos que ya tocan: aparecen fugas
    Evento evento(0, 0, 0, 0);
    while (gestor.obtenerEventoDelTurno(turno, evento))
    {
        gestor.registrarAmenaza(make_unique<FugaDeGas>(evento.getAmenazaId(),
                                                       evento.getModuloId()));
        idsFugas.push_back(evento.getAmenazaId());
        mensaje = "Fuga de gas en " + nave.obtenerNombre(evento.getModuloId());
        tiempoMensaje = 3.f;
    }

    // 2) daño de las fugas activas en la sala donde estás
    for (int id : idsFugas)
    {
        Amenaza* amenaza = gestor.buscarAmenaza(id);
        if (amenaza != nullptr && amenaza->estaActiva()
            && amenaza->obtenerModuloId() == salaActual)
        {
            FugaDeGas* fuga = dynamic_cast<FugaDeGas*>(amenaza);
            if (fuga != nullptr)
            {
                oxigeno -= fuga->obtenerDanioPorTurno();
                mensaje = "Fuga de gas: pierdes oxigeno";
                tiempoMensaje = 3.f;
            }
        }
    }
}

void Juego::sellarFuga()
{
    for (int id : idsFugas)
    {
        Amenaza* amenaza = gestor.buscarAmenaza(id);
        if (amenaza != nullptr && amenaza->estaActiva()
            && amenaza->obtenerModuloId() == salaActual)
        {
            gestor.desactivarAmenaza(id);
            mensaje = "Fuga sellada";
            tiempoMensaje = 3.f;
            return;
        }
    }
    mensaje = "No hay fugas aqui";
    tiempoMensaje = 3.f;
}

void Juego::guardarPuntaje()
{
    string nombre = nombreJugador;
    if (nombre.empty())
        nombre = "JUGADOR";           // si no escribió nada
    records.agregar(nombre, puntosPartida);
    if (!records.guardar(string(RUTA_ASSETS) + "puntuaciones.dat"))
        cerr << "No se pudo guardar puntuaciones.dat\n";
    irA(Estado::Victoria);
}

void Juego::dibujarAnillo(Vector2f centro, float radio, Color color)
{
    CircleShape halo(radio);
    halo.setOrigin({radio, radio});                              // centrado en 'centro'
    halo.setPosition(centro);
    halo.setFillColor(Color(color.r, color.g, color.b, 90));     // color translúcido, igual que el del alien
    ventana.draw(halo);
}