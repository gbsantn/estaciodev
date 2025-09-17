#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_MISSOES 5
#define TOTAL_TERRITORIOS 6
#define TOTAL_JOGADORES 2

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Função que sorteia e atribui uma missão a um jogador
void atribuirMissao(char* destino, const char* missoes[], int totalMissoes) {
    int sorteio = rand() % totalMissoes;
    strcpy(destino, missoes[sorteio]); // copia para o buffer alocado do jogador
}

// Exibe a missão de um jogador (chamado apenas uma vez)
void exibirMissao(char* missao, int jogador) {
    printf("Jogador %d - Sua missão: %s\n", jogador + 1, missao);
}

// Simula um ataque entre dois territórios
void atacar(Territorio* atacante, Territorio* defensor) {
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Você não pode atacar seu próprio território!\n");
        return;
    }

    if (atacante->tropas <= 1) {
        printf("Você precisa de mais de 1 tropa para atacar!\n");
        return;
    }

    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("%s (dado: %d) ataca %s (dado: %d)\n", atacante->nome, dadoAtacante, defensor->nome, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("Ataque bem-sucedido!\n");
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;
        atacante->tropas /= 2;
    } else {
        printf("Defesa bem-sucedida. Atacante perde uma tropa.\n");
        if (atacante->tropas > 0) atacante->tropas--;
    }
}

// Verifica se a missão foi cumprida (simples exemplo)
int verificarMissao(char* missao, Territorio* mapa, int tamanho) {
    if (strcmp(missao, "Conquistar 3 territórios seguidos") == 0) {
        int cont = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Azul") == 0) {
                cont++;
                if (cont == 3) return 1;
            } else {
                cont = 0;
            }
        }
    } else if (strcmp(missao, "Eliminar todas as tropas da cor vermelha") == 0) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Vermelho") == 0 && mapa[i].tropas > 0)
                return 0;
        }
        return 1;
    } else if (strcmp(missao, "Controlar ao menos 4 territórios") == 0) {
        int cont = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Azul") == 0) cont++;
        }
        if (cont >= 4) return 1;
    } else if (strcmp(missao, "Possuir 3 territórios com mais de 5 tropas") == 0) {
        int cont = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Azul") == 0 && mapa[i].tropas > 5) cont++;
        }
        if (cont >= 3) return 1;
    } else if (strcmp(missao, "Eliminar todas as tropas inimigas") == 0) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Vermelho") == 0) return 0;
        }
        return 1;
    }

    return 0;
}

// Exibe o estado atual do mapa
void exibirMapa(Territorio* mapa, int tamanho) {
    printf("\n=== Mapa Atual ===\n");
    for (int i = 0; i < tamanho; i++) {
        printf("Território: %s | Cor: %s | Tropas: %d\n", mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("==================\n");
}

// Libera memória alocada dinamicamente
void liberarMemoria(char** missoesJogadores, Territorio* mapa) {
    for (int i = 0; i < TOTAL_JOGADORES; i++) {
        free(missoesJogadores[i]);
    }
    free(missoesJogadores);
    free(mapa);
}

// Função principal
int main() {
    srand(time(NULL));

    // 1. Missões disponíveis (const char* porque não serão modificadas)
    const char* missoes[TOTAL_MISSOES] = {
        "Conquistar 3 territórios seguidos",
        "Eliminar todas as tropas da cor vermelha",
        "Controlar ao menos 4 territórios",
        "Possuir 3 territórios com mais de 5 tropas",
        "Eliminar todas as tropas inimigas"
    };

    // 2. Alocar memória para missões dos jogadores
    char** missoesJogadores = (char**)malloc(TOTAL_JOGADORES * sizeof(char*));
    for (int i = 0; i < TOTAL_JOGADORES; i++) {
        missoesJogadores[i] = (char*)malloc(100 * sizeof(char));
        atribuirMissao(missoesJogadores[i], missoes, TOTAL_MISSOES);
        exibirMissao(missoesJogadores[i], i);
    }

    // 3. Criar o mapa de territórios
    Territorio* mapa = (Territorio*)malloc(TOTAL_TERRITORIOS * sizeof(Territorio));
    char nomesExemplo[TOTAL_TERRITORIOS][30] = {"A", "B", "C", "D", "E", "F"};
    for (int i = 0; i < TOTAL_TERRITORIOS; i++) {
        strcpy(mapa[i].nome, nomesExemplo[i]);
        strcpy(mapa[i].cor, i % 2 == 0 ? "Azul" : "Vermelho");
        mapa[i].tropas = 3;
    }

    int turno = 0;
    int vencedor = -1;

    // 4. Loop do jogo
    while (vencedor == -1) {
        int jogadorAtual = turno % TOTAL_JOGADORES;
        char* corJogador = jogadorAtual == 0 ? "Azul" : "Vermelho";

        printf("\n===== Turno do Jogador %d (%s) =====\n", jogadorAtual + 1, corJogador);
        exibirMapa(mapa, TOTAL_TERRITORIOS);

        // Exemplo simples de ataque
        int origem, destino;
        printf("Escolha território atacante (0 a %d): ", TOTAL_TERRITORIOS - 1);
        scanf("%d", &origem);
        printf("Escolha território defensor (0 a %d): ", TOTAL_TERRITORIOS - 1);
        scanf("%d", &destino);

        if (origem >= 0 && origem < TOTAL_TERRITORIOS && destino >= 0 && destino < TOTAL_TERRITORIOS) {
            if (strcmp(mapa[origem].cor, corJogador) != 0) {
                printf("Você só pode atacar com seus próprios territórios!\n");
            } else {
                atacar(&mapa[origem], &mapa[destino]);
            }
        } else {
            printf("Índices inválidos.\n");
        }

        // Verifica se o jogador venceu
        if (verificarMissao(missoesJogadores[jogadorAtual], mapa, TOTAL_TERRITORIOS)) {
            vencedor = jogadorAtual;
            printf("\n>>>>> Jogador %d venceu cumprindo a missão: %s <<<<<\n", vencedor + 1, missoesJogadores[vencedor]);
        }

        turno++;
    }

    liberarMemoria(missoesJogadores, mapa);
    return 0;
}
