#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define FILAS 8
#define COLUMNAS 8
#define MINAS 10

typedef struct {
    int tablero[FILAS][COLUMNAS];      // 0-8: cantidad de minas adyacentes, -1: mina
    int revelado[FILAS][COLUMNAS];     // 0: oculto, 1: revelado, 2: bandera
} Juego;

void inicializar_juego(Juego *juego) {
    // Inicializar tableros
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            juego->tablero[i][j] = 0;
            juego->revelado[i][j] = 0;
        }
    }
    
    // Colocar minas aleatoriamente
    int minas_colocadas = 0;
    srand(time(NULL));
    while (minas_colocadas < MINAS) {
        int fila = rand() % FILAS;
        int col = rand() % COLUMNAS;
        
        if (juego->tablero[fila][col] != -1) {
            juego->tablero[fila][col] = -1;
            minas_colocadas++;
        }
    }
    
    // Calcular números alrededor de minas
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (juego->tablero[i][j] != -1) {
                int count = 0;
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        int ni = i + di;
                        int nj = j + dj;
                        if (ni >= 0 && ni < FILAS && nj >= 0 && nj < COLUMNAS) {
                            if (juego->tablero[ni][nj] == -1) {
                                count++;
                            }
                        }
                    }
                }
                juego->tablero[i][j] = count;
            }
        }
    }
}

void mostrar_tablero(Juego *juego, int mostrar_minas) {
    printf("\n   ");
    for (int j = 0; j < COLUMNAS; j++) {
        printf("%d ", j + 1);
    }
    printf("\n");
    
    for (int i = 0; i < FILAS; i++) {
        printf(" %d ", i + 1);
        for (int j = 0; j < COLUMNAS; j++) {
            if (juego->revelado[i][j] == 2) {
                printf("🚩 ");
            } else if (!juego->revelado[i][j]) {
                printf("■ ");
            } else if (mostrar_minas && juego->tablero[i][j] == -1) {
                printf("✱ ");
            } else if (juego->tablero[i][j] == 0) {
                printf("  ");
            } else {
                printf("%d ", juego->tablero[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void revelar_casilla(Juego *juego, int fila, int col, int *gameover) {
    if (fila < 0 || fila >= FILAS || col < 0 || col >= COLUMNAS) return;
    if (juego->revelado[fila][col]) return;
    
    juego->revelado[fila][col] = 1;
    
    // Si es una mina, gameover
    if (juego->tablero[fila][col] == -1) {
        *gameover = 1;
        return;
    }
    
    // Si no hay minas adyacentes, revelar recursivamente
    if (juego->tablero[fila][col] == 0) {
        for (int di = -1; di <= 1; di++) {
            for (int dj = -1; dj <= 1; dj++) {
                revelar_casilla(juego, fila + di, col + dj, gameover);
            }
        }
    }
}

void colocar_bandera(Juego *juego, int fila, int col) {
    if (fila < 0 || fila >= FILAS || col < 0 || col >= COLUMNAS) {
        printf("Posición inválida.\n");
        return;
    }
    
    if (!juego->revelado[fila][col]) {
        if (juego->revelado[fila][col] == 2) {
            juego->revelado[fila][col] = 0;
            printf("Bandera removida.\n");
        } else {
            juego->revelado[fila][col] = 2;
            printf("Bandera colocada.\n");
        }
    } else {
        printf("No puedes colocar bandera en una casilla revelada.\n");
    }
}

int verificar_victoria(Juego *juego) {
    int casillas_ocultas = 0;
    int banderas_correctas = 0;
    
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (!juego->revelado[i][j]) {
                casillas_ocultas++;
            }
            if (juego->revelado[i][j] == 2 && juego->tablero[i][j] == -1) {
                banderas_correctas++;
            }
        }
    }
    
    return casillas_ocultas == MINAS && banderas_correctas == MINAS;
}

int main() {
    Juego juego;
    int gameover = 0;
    int victoria = 0;
    
    printf("╔════════════════════════════════╗\n");
    printf("║       BUSCAMINAS EN C          ║\n");
    printf("║    Tablero: %d x %d (Minas: %d)     ║\n", FILAS, COLUMNAS, MINAS);
    printf("╚════════════════════════════════╝\n\n");
    
    inicializar_juego(&juego);
    
    printf("Controles:\n");
    printf("  r <fila> <columna> - Revelar casilla\n");
    printf("  b <fila> <columna> - Colocar/quitar bandera\n");
    printf("  s                  - Salir\n");
    printf("  a                  - Abandonar y ver solución\n\n");
    
    while (!gameover && !victoria) {
        mostrar_tablero(&juego, 0);
        
        char comando;
        int fila, col;
        
        printf("Ingresa comando: ");
        if (scanf(" %c", &comando) != 1) continue;
        
        switch (comando) {
            case 'r': {
                if (scanf("%d %d", &fila, &col) != 2) continue;
                fila--; col--;
                if (fila < 0 || fila >= FILAS || col < 0 || col >= COLUMNAS) {
                    printf("Posición inválida.\n");
                } else {
                    revelar_casilla(&juego, fila, col, &gameover);
                    victoria = verificar_victoria(&juego);
                }
                break;
            }
            case 'b': {
                if (scanf("%d %d", &fila, &col) != 2) continue;
                fila--; col--;
                colocar_bandera(&juego, fila, col);
                break;
            }
            case 's': {
                printf("¡Hasta luego!\n");
                return 0;
            }
            case 'a': {
                printf("\n¡Juego abandonado! Solución:\n");
                mostrar_tablero(&juego, 1);
                return 0;
            }
            default:
                printf("Comando inválido.\n");
        }
    }
    
    if (gameover) {
        printf("\n💣 ¡GAME OVER! ¡Tocaste una mina!\n\n");
        mostrar_tablero(&juego, 1);
    } else if (victoria) {
        printf("\n✓ ¡VICTORIA! ¡Desminaste todo el tablero!\n\n");
        mostrar_tablero(&juego, 1);
    }
    
    return 0;
}
