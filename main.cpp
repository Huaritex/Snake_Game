
#include "prototipos.h"

int main() {
    srand(time(0));  // Inicializar semilla aleatoria
    configurarTerminal();  
    ocultarCursor();
    
    mostrarMenuInicial();
    
    // Variables del juego
    char tablero[ALTO][ANCHO];
    vector<Point> serpiente;
    vector<Point> obstaculos;
    Point comida;
    char direccion = 'd';  
    char direccionAnterior = 'd';
    int puntaje = 0;
    int nivel = 1;
    int velocidad = VELOCIDAD_INICIAL;
    int comidaParaNivel = 5;
    int comidasEnNivel = 0;
    
    // Inicialización del juego
    inicializarTablero(tablero);
    inicializarSerpiente(serpiente);
    generarComida(tablero, comida, serpiente);
    
    // Generar obstáculos iniciales
    for (int i = 0; i < 2; i++) {
        generarObstaculo(tablero, obstaculos, serpiente, comida);
    }
    
    // Bucle principal del juego
    bool juegoActivo = true;
    while (juegoActivo) {
        // Capturar entrada del usuario
        if (kbhit()) {
            actualizarDireccion(direccion, direccionAnterior);
        }
        
        // Mover serpiente (agregar nueva cabeza)
        moverSerpiente(serpiente, direccion);
        direccionAnterior = direccion;
        
        // Verificar colisiones ANTES de actualizar el tablero
        Point cabeza = serpiente.back();
        
        // Verificar colisión con paredes
        if (cabeza.x <= 0 || cabeza.x >= ANCHO - 1 || cabeza.y <= 0 || cabeza.y >= ALTO - 1) {
            juegoActivo = false;
            break;
        }
        
        // Verificar colisión con obstáculos
        bool colisionObstaculo = false;
        for (int i = 0; i < obstaculos.size(); i++) {
            if (cabeza.x == obstaculos[i].x && cabeza.y == obstaculos[i].y) {
                colisionObstaculo = true;
                break;
            }
        }
        if (colisionObstaculo) {
            juegoActivo = false;
            break;
        }
        
        // Verificar colisión con el propio cuerpo
        for (int i = 0; i < serpiente.size() - 1; i++) {
            if (serpiente[i].x == cabeza.x && serpiente[i].y == cabeza.y) {
                juegoActivo = false;
                break;
            }
        }
        if (!juegoActivo) break;
        
        // Verificar si comió la comida
        if (comerComida(serpiente, comida)) {
            puntaje += 10;
            comidasEnNivel++;
            
            // Subir de nivel cada 5 comidas
            if (comidasEnNivel >= comidaParaNivel) {
                nivel++;
                comidasEnNivel = 0;
                velocidad = max(50, velocidad - 20);  // Aumentar velocidad
                
                // Agregar más obstáculos
                if (obstaculos.size() < OBSTACULOS_MAXIMOS) {
                    generarObstaculo(tablero, obstaculos, serpiente, comida);
                }
            }
            
            generarComida(tablero, comida, serpiente);
            
            // Ocasionalmente generar nuevos obstáculos
            if (rand() % 3 == 0 && obstaculos.size() < OBSTACULOS_MAXIMOS) {
                generarObstaculo(tablero, obstaculos, serpiente, comida);
            }
        } else {
            // Si no comió, eliminar la cola (movimiento normal)
            serpiente.erase(serpiente.begin());
        }
        
        // Limpiar y preparar tablero para dibujado
        inicializarTablero(tablero);
        dibujarObstaculos(tablero, obstaculos);
        tablero[comida.y][comida.x] = '$';
        dibujarSerpiente(tablero, serpiente);
        dibujarTablero(tablero, puntaje, nivel);
        
        usleep(velocidad * 1000);  // usleep usa microsegundos (1ms = 1000µs)
    }
    
    // Mostrar pantalla de Game Over
    mostrarGameOver(puntaje, nivel);
    
    // Restaurar terminal antes de salir
    restaurarTerminal();
    
    return 0;
}