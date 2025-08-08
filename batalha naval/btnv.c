#include <stdio.h>

int tabuleiro[10][10] = {0}; // Tabuleiro com navios
int tabuleiroJogador[10][10] = {0}; // Tabuleiro visível ao jogador
int naviosRestantes = 12; // Total de partes de navios

// Navios
int navioVertical[3][2] = {{1, 1}, {2, 1}, {3, 1}};
int navioHorizontal[3][2] = {{0, 3}, {0, 4}, {0, 5}};
int navioDiagonal[3][2] = {{2, 2}, {3, 3}, {4, 4}};
int navioDiagonal2[3][2] = {{4, 0}, {3, 1}, {2, 2}};

void posicionarNavios() {
    for (int i = 0; i < 3; i++) {
        tabuleiro[navioVertical[i][0]][navioVertical[i][1]] = 1;
        tabuleiro[navioHorizontal[i][0]][navioHorizontal[i][1]] = 1;
        tabuleiro[navioDiagonal[i][0]][navioDiagonal[i][1]] = 1;
        tabuleiro[navioDiagonal2[i][0]][navioDiagonal2[i][1]] = 1;
    }
}

void exibirTabuleiroJogador() {
    printf("\nTabuleiro do Jogador (10x10):\n");
    printf("   ");
    for (int i = 0; i < 10; i++) printf("%d ", i);
    printf("\n");

    for (int i = 0; i < 10; i++) {
        printf("%2d ", i);
        for (int j = 0; j < 10; j++) {
            if (tabuleiroJogador[i][j] == 0) printf(". ");
            else if (tabuleiroJogador[i][j] == 1) printf("X ");
            else if (tabuleiroJogador[i][j] == 2) printf("O ");
        }
        printf("\n");
    }
}

void realizarAtaque() {
    int linha, coluna;
    printf("\nDigite a linha (0-9): ");
    scanf("%d", &linha);
    printf("Digite a coluna (0-9): ");
    scanf("%d", &coluna);

    if (linha < 0 || linha >= 10 || coluna < 0 || coluna >= 10) {
        printf("Coordenadas inválidas!\n");
        return;
    }

    if (tabuleiroJogador[linha][coluna] != 0) {
        printf("Você já atacou essa posição!\n");
        return;
    }

    if (tabuleiro[linha][coluna] == 1) {
        printf("💥 Acertou um navio!\n");
        tabuleiroJogador[linha][coluna] = 1;
        naviosRestantes--;
    } else {
        printf("🌊 Água!\n");
        tabuleiroJogador[linha][coluna] = 2;
    }
}

int main() {
    printf("🚢 Batalha Naval - Tabuleiro 10x10\n");
    posicionarNavios();

    while (naviosRestantes > 0) {
        exibirTabuleiroJogador();
        realizarAtaque();
        printf("Navios restantes: %d\n", naviosRestantes);
    }

    printf("\n🎉 Parabéns! Você afundou todos os navios!\n");
    return 0;
}