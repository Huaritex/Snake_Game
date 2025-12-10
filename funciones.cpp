#include "prototipos.h"

static struct termios termiosAntiguo, termiosNuevo;

void inicializarTablero(char tablero[ALTO][ANCHO]) {
    for (int i = 0; i < ALTO; i++) {
        for (int j = 0; j < ANCHO; j++) {
            if (i == 0 || i == ALTO - 1 || j == 0 || j == ANCHO - 1) {
                tablero[i][j] = '#';  // Bordes
            } else {
                tablero[i][j] = ' ';  // Espacio vacío
            }
        }
    }
}

// Dibuja el tablero completo en la consola
void dibujarTablero(const char tablero[ALTO][ANCHO], int puntaje, int nivel) {
    posicionarCursor(0, 0);
    
    cout << "╔═══════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                         *** SNAKE DE COMBATE ***                              ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════════════════════╝\n";
    cout << "  PUNTAJE: " << puntaje << "  |  NIVEL: " << nivel << "  |  [W/A/S/D] para mover  |  [ESC] para salir\n\n";
    
    for (int i = 0; i < ALTO; i++) {
        cout << "  ";
        for (int j = 0; j < ANCHO; j++) {
            cout << tablero[i][j];
        }
        cout << "\n";
    }
    
    cout << "\n  LEYENDA: O = Serpiente  |  $ = Comida  |  X = Obstaculo  |  # = Muro\n";
}

void inicializarSerpiente(vector<Point> &serpiente) {
    serpiente.clear();
    Point cabeza;
    cabeza.x = ANCHO / 2;
    cabeza.y = ALTO / 2;
    
    // Agregar dos segmentos más
    Point seg1 = {cabeza.x - 1, cabeza.y};
    Point seg2 = {cabeza.x - 2, cabeza.y};
    serpiente.push_back(seg2);
    serpiente.push_back(seg1);
    serpiente.push_back(cabeza);
}

// Mueve la serpiente en la dirección actual (agrega nueva cabeza)
void moverSerpiente(vector<Point> &serpiente, char direccion) {
    Point nuevaCabeza = serpiente.back();  // Última posición es la cabeza
    
    switch (direccion) {
        case 'w': nuevaCabeza.y--; break;  // Arriba
        case 's': nuevaCabeza.y++; break;  // Abajo
        case 'a': nuevaCabeza.x--; break;  // Izquierda
        case 'd': nuevaCabeza.x++; break;  // Derecha
    }
    
    serpiente.push_back(nuevaCabeza);  // Agregar nueva cabeza
}

// Dibuja la serpiente en el tablero usando el vector
void dibujarSerpiente(char tablero[ALTO][ANCHO], const vector<Point> &serpiente) {
    for (int i = 0; i < serpiente.size(); i++) {
        int x = serpiente[i].x;
        int y = serpiente[i].y;
        
        if (y >= 0 && y < ALTO && x >= 0 && x < ANCHO) {
            tablero[y][x] = 'O';
        }
    }
}

// Genera comida en una posición aleatoria vacía de la matriz
void generarComida(char tablero[ALTO][ANCHO], Point &comida, const vector<Point> &serpiente) {
    bool posicionValida = false;
    
    while (!posicionValida) {
        comida.x = rand() % (ANCHO - 2) + 1;
        comida.y = rand() % (ALTO - 2) + 1;
        
        // Verificar que no esté en la serpiente
        posicionValida = true;
        for (int i = 0; i < serpiente.size(); i++) {
            if (serpiente[i].x == comida.x && serpiente[i].y == comida.y) {
                posicionValida = false;
                break;
            }
        }
        
        // Verificar que el espacio esté vacío en la matriz
        if (posicionValida && tablero[comida.y][comida.x] != ' ') {
            posicionValida = false;
        }
    }
}

// Genera un obstáculo en posición aleatoria (elemento de acción)
void generarObstaculo(char tablero[ALTO][ANCHO], vector<Point> &obstaculos, const vector<Point> &serpiente, const Point &comida) {
    Point obstaculo;
    bool posicionValida = false;
    
    while (!posicionValida) {
        obstaculo.x = rand() % (ANCHO - 2) + 1;
        obstaculo.y = rand() % (ALTO - 2) + 1;
        
        posicionValida = true;
        
        // Verificar que no esté en la serpiente
        for (int i = 0; i < serpiente.size(); i++) {
            if (serpiente[i].x == obstaculo.x && serpiente[i].y == obstaculo.y) {
                posicionValida = false;
                break;
            }
        }
        
        // Verificar que no esté en la comida
        if (obstaculo.x == comida.x && obstaculo.y == comida.y) {
            posicionValida = false;
        }
        
        // Verificar que no esté en otro obstáculo
        for (int i = 0; i < obstaculos.size(); i++) {
            if (obstaculos[i].x == obstaculo.x && obstaculos[i].y == obstaculo.y) {
                posicionValida = false;
                break;
            }
        }
        
        // Verificar que el espacio esté vacío en la matriz
        if (posicionValida && tablero[obstaculo.y][obstaculo.x] != ' ') {
            posicionValida = false;
        }
    }
    
    obstaculos.push_back(obstaculo);
}

// Dibuja los obstáculos en la matriz
void dibujarObstaculos(char tablero[ALTO][ANCHO], const vector<Point> &obstaculos) {
    for (int i = 0; i < obstaculos.size(); i++) {
        int x = obstaculos[i].x;
        int y = obstaculos[i].y;
        
        if (y >= 0 && y < ALTO && x >= 0 && x < ANCHO) {
            tablero[y][x] = 'X';
        }
    }
}

// Verifica colisiones: pared, cuerpo propio u obstáculos (usando matriz y vector)
bool verificarColision(const vector<Point> &serpiente, const char tablero[ALTO][ANCHO]) {
    Point cabeza = serpiente.back();
    
    // Colisión con paredes (verificar en matriz)
    if (cabeza.x <= 0 || cabeza.x >= ANCHO - 1 || cabeza.y <= 0 || cabeza.y >= ALTO - 1) {
        return true;
    }
    
    // Colisión con obstáculos (verificar en matriz)
    if (tablero[cabeza.y][cabeza.x] == 'X') {
        return true;
    }
    
    // Colisión con el propio cuerpo (verificar en vector)
    for (int i = 0; i < serpiente.size() - 1; i++) {
        if (serpiente[i].x == cabeza.x && serpiente[i].y == cabeza.y) {
            return true;
        }
    }
    
    return false;
}

// Verifica si la serpiente comió la comida
bool comerComida(const vector<Point> &serpiente, const Point &comida) {
    Point cabeza = serpiente.back();
    return (cabeza.x == comida.x && cabeza.y == comida.y);
}

// Actualiza la dirección según la tecla presionada (evita giros de 180°)
void actualizarDireccion(char &direccion, char &direccionAnterior) {
    char tecla = getch();
    
    // Ignorar si no se presionó ninguna tecla
    if (tecla == 0) return; 
    
    tecla = tolower(tecla);
    
    // Evitar giros de 180 grados - solo actualizar si es una dirección válida
    if (tecla == 'w' && direccionAnterior != 's') {
        direccion = 'w';
    } else if (tecla == 's' && direccionAnterior != 'w') {
        direccion = 's';
    } else if (tecla == 'a' && direccionAnterior != 'd') {
        direccion = 'a';
    } else if (tecla == 'd' && direccionAnterior != 'a') {
        direccion = 'd';
    } else if (tecla == 27 || tecla == 'q') {
        // Salir del juego con ESC o 'q'
        restaurarTerminal();
        exit(0);
    }
    // Ignorar cualquier otra tecla
}

// Configura el terminal para entrada sin buffer
void configurarTerminal() {
    tcgetattr(STDIN_FILENO, &termiosAntiguo);
    termiosNuevo = termiosAntiguo;
    termiosNuevo.c_lflag &= ~(ICANON | ECHO);
    termiosNuevo.c_cc[VMIN] = 0;   // No esperar caracteres
    termiosNuevo.c_cc[VTIME] = 0;  // No esperar tiempo
    tcsetattr(STDIN_FILENO, TCSANOW, &termiosNuevo);
}

// Restaura la configuración original del terminal
void restaurarTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &termiosAntiguo);
    cout << "\033[?25h";  // Mostrar cursor
    cout.flush();
}

// Verifica si hay una tecla presionada (equivalente a kbhit de Windows)
int kbhit() {
    int bytesWaiting;
    ioctl(STDIN_FILENO, FIONREAD, &bytesWaiting);
    return bytesWaiting;
}

// Lee un carácter sin esperar Enter (equivalente a getch de Windows)
char getch() {
    char buf = 0;
    if (read(STDIN_FILENO, &buf, 1) < 0) {
        return 0;
    }
    return buf;
}

// Oculta el cursor de la consola
void ocultarCursor() {
    cout << "\033[?25l";  // Código ANSI para ocultar cursor
    cout.flush();
}

// Posiciona el cursor en coordenadas específicas
void posicionarCursor(int x, int y) {
    cout << "\033[" << y << ";" << x << "H";  // Código ANSI para posicionar cursor
    cout.flush();
}

// Muestra el menú inicial del juego
void mostrarMenuInicial() {
    limpiarPantalla();
    cout << "\n\n";
    cout << "  ┌────────────────────────────────────────────────────────────────────────┐\n";
    cout << "  │  INSTRUCCIONES:                                                        │\n";
    cout << "  │                                                                        │\n";
    cout << "  │  • Usa W/A/S/D para mover la serpiente                                 │\n";
    cout << "  │  • Come la comida ($) para crecer y sumar puntos                       │\n";
    cout << "  │  • Evita los obstáculos (X) que aparecen aleatoriamente                │\n";
    cout << "  │  • No choques contra las paredes (#) ni contra ti mismo                │\n";
    cout << "  │  • Cada 5 comidas subes de nivel y aumenta la dificultad               │\n";
    cout << "  │  • Presiona ESC para salir en cualquier momento                        │\n";
    cout << "  │                                                                        │\n";
    cout << "  └────────────────────────────────────────────────────────────────────────┘\n\n";
    cout << "  Presiona cualquier tecla para comenzar...";
    cout.flush();
    
    // Temporalmente configurar para espera bloqueante
    struct termios temp;
    tcgetattr(STDIN_FILENO, &temp);
    temp.c_cc[VMIN] = 1;  // Esperar al menos 1 carácter
    temp.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &temp);
    
    char c;
    read(STDIN_FILENO, &c, 1);
    
    // Restaurar modo no bloqueante
    temp.c_cc[VMIN] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &temp);
    
    limpiarPantalla();
}

// Muestra la pantalla de Game Over
void mostrarGameOver(int puntaje, int nivel) {
    limpiarPantalla();
    cout << "\n\n\n";
    cout << "  ┌────────────────────────────────────────────────────────────────────────┐\n";
    cout << "  │                      ESTADISTICAS FINALES                              │\n";
    cout << "  │                                                                        │\n";
    cout << "  │                      Puntaje Final: " << puntaje << " puntos           │\n";
    cout << "  │                      Nivel Alcanzado: " << nivel << "                  │\n";
    cout << "  │                                                                        │\n";
    cout << "  └────────────────────────────────────────────────────────────────────────┘\n\n";
    cout << "  ¡Gracias por jugar Snake de Combate!\n\n";
    cout << "  Presiona cualquier tecla para salir...";
    cout.flush();
    
    // Temporalmente configurar para espera bloqueante
    struct termios temp;
    tcgetattr(STDIN_FILENO, &temp);
    temp.c_cc[VMIN] = 1;  // Esperar al menos 1 carácter
    temp.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &temp);
    
    char c;
    read(STDIN_FILENO, &c, 1);
}

// Limpia la pantalla de la consola
void limpiarPantalla() {
    cout << "\033[2J\033[1;1H";  // Código ANSI para limpiar pantalla
    cout.flush();
}