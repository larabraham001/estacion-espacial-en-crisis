# Estación Espacial en Crisis

Proyecto final de Estructura de Datos II. Videojuego 2D en C++ con SFML 3.

## Institución
- Universidad Autónoma de Aguascalientes (UAA)
- Centro de Ciencias Básicas (CCBAS)
- Ingeniería en Sistemas Computacionales (ISC)
- 3er Semestre, grupo "B"

## Integrantes del Equipo
- Abraham Lara Eugenio | 572388
- Edgar Rodrigo Cruz Vega | 575440
- Kevin Daniel Martinez Hernandez | 573517
- Yarik Jefte Medina Herrera | 574679

## De qué trata
La estación espacial está dañada y un intruso ronda por sus salas. recorre el mapa, recoge objetos, repara los sistemas antes de que se agote el oxígeno y evita al intruso.

## Cómo se juega
- **Moverte:** clic izquierdo en una sala vecina (cada movimiento cuesta oxígeno).
- **E:** recoger el objeto de la sala.
- **R:** reparar el sistema de la sala (necesita sus objetos y que sus dependencias estén reparadas).
- **F:** sellar una fuga de gas en la sala.
- **ESC / P:** pausa. **H:** ayuda. **T:** mejores puntuaciones (desde el menú).
- **Ganas** al reparar todos los sistemas. **Pierdes** si se acaba el oxígeno o el intruso te alcanza.

## Estructuras de datos y archivos
- Grafo de salas con Dijkstra para que el intruso te persiga.
- Pila propia para los estados del juego.
- Cola de prioridad para los eventos programados.
- Tabla hash propia.
- Archivo de texto (`assets/ayuda.txt`) y archivo binario (`assets/puntuaciones.dat`, top 5; se crea al ganar).

## Compilar y ejecutar

### Requisitos
- CMake 3.16 o superior
- Compilador C++17 (Clang, GCC o Visual Studio)
- Git (SFML se descarga automáticamente al configurar)

### macOS / Linux
    cmake -S . -B build
    cmake --build build
    ./build/EstacionEnCrisis

### Windows (Visual Studio o Developer Prompt)
    cmake -S . -B build
    cmake --build build --config Release
    build\Release\EstacionEnCrisis.exe

La primera compilación tarda varios minutos porque descarga y compila SFML.

## Créditos

- **Fuente de texto:** [DejaVu Sans](https://dejavu-fonts.github.io/), con licencia libre
  (derivada de la licencia de Bitstream Vera). El texto completo de la licencia está en
  `assets/fuentes/`.
- **Biblioteca gráfica:** [SFML 3](https://www.sfml-dev.org/), descargada automáticamente
  por CMake.