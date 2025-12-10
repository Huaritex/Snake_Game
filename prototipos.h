#ifndef PROTOTIPOS_H
#define PROTOTIPOS_H

#include <iostream>
#include <vector>
#include <unistd.h>
#include <termios.h>
#include <cstdlib>
#include <ctime>
#include <sys/ioctl.h>
#include <fcntl.h>

using namespace std;

const int ANCHO = 40;
const int ALTO = 20;
const int VELOCIDAD_INICIAL = 150;
const int OBSTACULOS_MAXIMOS = 5;

struct Point {
    int x;
    int y;
};


// Inicializa el tablero con bordes y espacios vacíos
void inicializarTablero(char tablero[ALTO][ANCHO]);

// Dibuja el tablero completo en la consola
void dibujarTablero(const char tablero[ALTO][ANCHO], int puntaje, int nivel);

// Inicializa la serpiente en el centro del tablero
void inicializarSerpiente(vector<Point> &serpiente);

// Mueve la serpiente en la dirección actual (agrega nueva cabeza)
void moverSerpiente(vector<Point> &serpiente, char direccion);

// Dibuja la serpiente en el tablero usando el vector
void dibujarSerpiente(char tablero[ALTO][ANCHO], const vector<Point> &serpiente);

// Genera comida en una posición aleatoria vacía de la matriz
void generarComida(char tablero[ALTO][ANCHO], Point &comida, const vector<Point> &serpiente);

// Genera un obstáculo en posición aleatoria (elemento de acción)
void generarObstaculo(char tablero[ALTO][ANCHO], vector<Point> &obstaculos, const vector<Point> &serpiente, const Point &comida);

// Dibuja los obstáculos en la matriz
void dibujarObstaculos(char tablero[ALTO][ANCHO], const vector<Point> &obstaculos);

// Verifica colisiones: pared, cuerpo propio u obstáculos (usando matriz y vector)
bool verificarColision(const vector<Point> &serpiente, const char tablero[ALTO][ANCHO]);

// Verifica si la serpiente comió la comida
bool comerComida(const vector<Point> &serpiente, const Point &comida);

// Actualiza la dirección según la tecla presionada (evita giros de 180°)
void actualizarDireccion(char &direccion, char &direccionAnterior);

// Configura el terminal para entrada sin buffer
void configurarTerminal();

// Restaura la configuración original del terminal
void restaurarTerminal();

// Verifica si hay una tecla presionada (equivalente a kbhit)
int kbhit();

// Lee un carácter sin esperar Enter (equivalente a getch)
char getch();

// Oculta el cursor de la consola
void ocultarCursor();

// Posiciona el cursor en coordenadas específicas
void posicionarCursor(int x, int y);

// Muestra el menú inicial del juego
void mostrarMenuInicial();

// Muestra la pantalla de Game Over
void mostrarGameOver(int puntaje, int nivel);

// Limpia la pantalla de la consola
void limpiarPantalla();

#endif