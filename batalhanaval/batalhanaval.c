#include <stdio.h>

#define TAMANHO_TABULEIRO 10
#define TAMANHO_HABILIDADE 5
#define AGUA 0
#define NAVIO 3
#define HABILIDADE 5

// Função para desenhar tabuleiro
void desenharTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]){

    printf("  ");
    for(int i = 0; i < TAMANHO_TABULEIRO; i++)
        printf("%d ", i);

    printf("\n");

    for(int linha = 0; linha < TAMANHO_TABULEIRO; linha++){

        printf("%d ", linha);

        for(int coluna = 0; coluna < TAMANHO_TABULEIRO; coluna++){
            printf("%d ", tabuleiro[linha][coluna]);
        }

        printf("\n");
    }
}

int main(){

    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];

    // Preenche com água
    for(int linha = 0; linha < TAMANHO_TABULEIRO; linha++){
        for(int coluna = 0; coluna < TAMANHO_TABULEIRO; coluna++){
            tabuleiro[linha][coluna] = AGUA;
        }
    }

    // Navio horizontal
    for(int i = 0; i < 3; i++){
        tabuleiro[2][3 + i] = NAVIO;
    }

    // Navio vertical
    for(int i = 0; i < 3; i++){
        tabuleiro[6 + i][1] = NAVIO;
    }

    // Matrizes das habilidades
    int cone[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int cruz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int octaedro[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];

    // ----- Cone -----
    for(int linha = 0; linha < TAMANHO_HABILIDADE; linha++){
        for(int coluna = 0; coluna < TAMANHO_HABILIDADE; coluna++){

            if(coluna >= 2 - linha && coluna <= 2 + linha)
                cone[linha][coluna] = 1;
            else
                cone[linha][coluna] = 0;
        }
    }

    // ----- Cruz -----
    for(int linha = 0; linha < TAMANHO_HABILIDADE; linha++){
        for(int coluna = 0; coluna < TAMANHO_HABILIDADE; coluna++){

            if(linha == 2 || coluna == 2)
                cruz[linha][coluna] = 1;
            else
                cruz[linha][coluna] = 0;
        }
    }

    // ----- Octaedro -----
    for(int linha = 0; linha < TAMANHO_HABILIDADE; linha++){
        for(int coluna = 0; coluna < TAMANHO_HABILIDADE; coluna++){

            int dl = linha - 2;
            if(dl < 0) dl *= -1;

            int dc = coluna - 2;
            if(dc < 0) dc *= -1;

            if(dl + dc <= 2)
                octaedro[linha][coluna] = 1;
            else
                octaedro[linha][coluna] = 0;
        }
    }

    // Origem das habilidades
    int origemConeL = 1;
    int origemConeC = 7;

    int origemCruzL = 5;
    int origemCruzC = 5;

    int origemOctaL = 8;
    int origemOctaC = 8;

    // Aplica cone
    for(int l = 0; l < TAMANHO_HABILIDADE; l++){
        for(int c = 0; c < TAMANHO_HABILIDADE; c++){
            if(cone[l][c] == 1)
                tabuleiro[origemConeL + l - 2][origemConeC + c - 2] = HABILIDADE;
        }
    }

    // Aplica cruz
    for(int l = 0; l < TAMANHO_HABILIDADE; l++){
        for(int c = 0; c < TAMANHO_HABILIDADE; c++){
            if(cruz[l][c] == 1)
                tabuleiro[origemCruzL + l - 2][origemCruzC + c - 2] = HABILIDADE;
        }
    }

    // Aplica octaedro
    for(int l = 0; l < TAMANHO_HABILIDADE; l++){
        for(int c = 0; c < TAMANHO_HABILIDADE; c++){
            if(octaedro[l][c] == 1)
                tabuleiro[origemOctaL + l - 2][origemOctaC + c - 2] = HABILIDADE;
        }
    }

    printf("\nTABULEIRO BATALHA NAVAL\n\n");

    desenharTabuleiro(tabuleiro);

    return 0;
}
