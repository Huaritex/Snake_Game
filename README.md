# Snake de Combate 🐍

Juego de Snake clásico con obstáculos desarrollado en C++ para Linux.

## Características

- 🎮 Sistema de niveles progresivo
- 💥 Obstáculos dinámicos que aumentan la dificultad
- ⌨️ Controles intuitivos con teclas W/A/S/D
- 📊 Puntuación y sistema de niveles
- 🎨 Interfaz de consola con caracteres ASCII

## Compilación

```bash
g++ -o snake_linux main.cpp funciones.cpp -std=c++11
```

## Ejecución

```bash
./snake_linux
```

## Controles

- **W**: Mover arriba ⬆️
- **A**: Mover izquierda ⬅️
- **S**: Mover abajo ⬇️
- **D**: Mover derecha ➡️
- **ESC**: Salir del juego

## Reglas del Juego

- Come la comida ($) para crecer y sumar puntos
- Evita los obstáculos (X) que aparecen aleatoriamente
- No choques contra las paredes (#) ni contra ti mismo
- Cada 5 comidas subes de nivel y aumenta la dificultad

## Requisitos

- Sistema operativo Linux
- Compilador g++ con soporte para C++11
- Terminal compatible con códigos ANSI

## Estructura del Proyecto

- `main.cpp` - Punto de entrada del programa y lógica principal del juego
- `funciones.cpp` - Implementación de todas las funciones del juego
- `prototipos.h` - Declaraciones de funciones y estructuras de datos

## Autor

Desarrollado como proyecto de programación en C++ // Huaritex
