#include <stdio.h>

// Tamanho do tabuleiro de xadrez
#define TAMANHO_TABULEIRO 8

// --- Protótipos das Funções ---
void inicializar_tabuleiro(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]);
void exibir_tabuleiro(const char* titulo, char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]);

// Funções de movimentação recursiva
void mover_bispo_recursivo(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int lin, int col, int passos_restantes);
void mover_torre_recursivo(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int lin, int col, int passos_restantes);
void mover_rainha_recursivo(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int lin, int col, int passos_restantes);

// Função de movimentação com loop e condições múltiplas
void mover_cavalo_loop(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int lin, int col);

// --- Funções de Implementação ---

/**
 * @brief Inicializa o tabuleiro com posicoes vazias e as pecas iniciais.
 * @param tabuleiro A matriz 8x8 que representa o tabuleiro.
 */
void inicializar_tabuleiro(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = '.'; // Ponto representa uma posicao vazia
        }
    }

    // Posicionamento inicial das pecas para a demonstracao
    tabuleiro[7][0] = 'B'; // Bispo na ultima linha, primeira coluna
    tabuleiro[7][7] = 'T'; // Torre na ultima linha, ultima coluna
    tabuleiro[7][4] = 'Q'; // Rainha na ultima linha, centro
    tabuleiro[6][6] = 'C'; // Cavalo em uma posicao onde pode se mover
}

/**
 * @brief Exibe o tabuleiro no console, com coordenadas.
 * @param titulo O titulo a ser exibido antes do tabuleiro.
 * @param tabuleiro A matriz 8x8 que representa o tabuleiro.
 */
void exibir_tabuleiro(const char* titulo, char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("%s\n", titulo);
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%d ", i);
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf("%c ", tabuleiro[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// --- Movimentacoes Recursivas ---

/**
 * @brief Move o bispo 5 casas na diagonal para cima e a direita, usando recursao.
 * @param tabuleiro O tabuleiro.
 * @param lin A linha atual da peca.
 * @param col A coluna atual da peca.
 * @param passos_restantes O numero de passos restantes para a peca mover.
 */
void mover_bispo_recursivo(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int lin, int col, int passos_restantes) {
    // Condicao de parada da recursao:
    // 1. Nao ha mais passos para mover.
    // 2. A peca saiu do tabuleiro.
    if (passos_restantes == 0 || lin < 0 || col >= TAMANHO_TABULEIRO) {
        return;
    }
    
    // Calcula a nova posicao
    int nova_lin = lin - 1;
    int nova_col = col + 1;

    // Remove a peca da posicao atual
    tabuleiro[lin][col] = '.';
    
    // Coloca a peca na nova posicao
    tabuleiro[nova_lin][nova_col] = 'B';
    exibir_tabuleiro("Bispo se movendo...", tabuleiro);
    
    // Chamada recursiva para mover o proximo passo
    mover_bispo_recursivo(tabuleiro, nova_lin, nova_col, passos_restantes - 1);
}

/**
 * @brief Move a torre 5 casas para a direita, usando recursao.
 * @param tabuleiro O tabuleiro.
 * @param lin A linha atual da peca.
 * @param col A coluna atual da peca.
 * @param passos_restantes O numero de passos restantes para a peca mover.
 */
void mover_torre_recursivo(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int lin, int col, int passos_restantes) {
    if (passos_restantes == 0 || col >= TAMANHO_TABULEIRO) {
        return;
    }
    
    int nova_col = col + 1;

    tabuleiro[lin][col] = '.';
    tabuleiro[lin][nova_col] = 'T';
    exibir_tabuleiro("Torre se movendo...", tabuleiro);
    
    mover_torre_recursivo(tabuleiro, lin, nova_col, passos_restantes - 1);
}

/**
 * @brief Move a rainha 8 casas para a esquerda, usando recursao.
 * @param tabuleiro O tabuleiro.
 * @param lin A linha atual da peca.
 * @param col A coluna atual da peca.
 * @param passos_restantes O numero de passos restantes para a peca mover.
 */
void mover_rainha_recursiva(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int lin, int col, int passos_restantes) {
    if (passos_restantes == 0 || col < 0) {
        return;
    }
    
    int nova_col = col - 1;
    
    tabuleiro[lin][col] = '.';
    tabuleiro[lin][nova_col] = 'Q';
    exibir_tabuleiro("Rainha se movendo...", tabuleiro);
    
    mover_rainha_recursiva(tabuleiro, lin, nova_col, passos_restantes - 1);
}

// --- Movimentacao com Loops e Condicoes Multiplas ---

/**
 * @brief Move o cavalo uma vez em L para cima e a direita, usando um loop.
 * Demonstra o uso de `continue` e `break`.
 * @param tabuleiro O tabuleiro.
 * @param lin A linha atual da peca.
 * @param col A coluna atual da peca.
 */
void mover_cavalo_loop(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int lin, int col) {
    // Definir todos os 8 possiveis movimentos de um cavalo
    int movimentos_lin[] = {-2, -2, -1, -1, 1, 1, 2, 2};
    int movimentos_col[] = {-1, 1, -2, 2, -2, 2, -1, 1};
    
    printf("Cavalo na posicao inicial (%d, %d).\n", lin, col);

    // Loop para tentar todas as 8 direcoes de L
    for (int i = 0; i < 8; i++) {
        int nova_lin = lin + movimentos_lin[i];
        int nova_col = col + movimentos_col[i];

        // Usando 'continue' para pular movimentos fora do tabuleiro
        if (nova_lin < 0 || nova_lin >= TAMANHO_TABULEIRO || nova_col < 0 || nova_col >= TAMANHO_TABULEIRO) {
            continue;
        }
        
        // A condicao do loop se baseia na posicao e se o movimento desejado e valido.
        // O movimento "L para cima a direita" corresponde ao indice 1 da nossa lista.
        if (movimentos_lin[i] == -2 && movimentos_col[i] == 1) {
            printf("Movendo o cavalo uma vez em L para cima a direita...\n");
            tabuleiro[lin][col] = '.'; // Limpa a posicao antiga
            tabuleiro[nova_lin][nova_col] = 'C'; // Move para a nova posicao
            
            // Usando 'break' para sair do loop apos encontrar e executar o movimento desejado
            break;
        }
    }
}


// --- Função Principal (main) ---
int main() {
    char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    inicializar_tabuleiro(tabuleiro);
    exibir_tabuleiro("Estado Inicial do Tabuleiro", tabuleiro);
    
    // Movimento do Bispo (B)
    mover_bispo_recursivo(tabuleiro, 7, 0, 5);
    exibir_tabuleiro("Bispo posicionado", tabuleiro);
    
    // Movimento da Torre (T)
    mover_torre_recursivo(tabuleiro, 7, 7, 5);
    exibir_tabuleiro("Torre posicionado", tabuleiro);
    
    // Movimento da Rainha (Q)
    mover_rainha_recursiva(tabuleiro, 7, 4, 8);
    exibir_tabuleiro("Rainha posicionado", tabuleiro);

    // Movimento do Cavalo (C)
    mover_cavalo_loop(tabuleiro, 6, 6);
    exibir_tabuleiro("Cavalo posicionado", tabuleiro);

    printf("Parabens! Voce dominou os conceitos mais avancados do C!\n");

    return 0;
}