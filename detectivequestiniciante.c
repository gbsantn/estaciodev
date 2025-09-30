#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definição de um nó da árvore binária
typedef struct No {
    char nome[50];         // Nome do cômodo
    struct No *esquerda;   // Filho à esquerda
    struct No *direita;    // Filho à direita
} No;

// Função que cria dinamicamente um nó (sala)
No* criarNo(const char *nome) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro ao alocar memória!\n");
        exit(1);
    }
    strcpy(novo->nome, nome);
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

// Função para explorar a árvore a partir de um nó
void explorarNos(No *atual) {
    char escolha;

    while (atual != NULL) {
        printf("\nVocê está em: %s\n", atual->nome);

        // Verifica se é um nó folha (sem filhos)
        if (atual->esquerda == NULL && atual->direita == NULL) {
            printf("Fim do caminho! Você chegou ao último cômodo.\n");
            break;
        }

        // Exibe opções de caminhos
        printf("Escolha um caminho:\n");
        if (atual->esquerda != NULL)
            printf(" - (e) Ir para %s\n", atual->esquerda->nome);
        if (atual->direita != NULL)
            printf(" - (d) Ir para %s\n", atual->direita->nome);
        printf(" - (s) Sair da exploração\n");
        printf("Sua escolha: ");
        scanf(" %c", &escolha);

        // Navegação pelos nós
        if (escolha == 'e' && atual->esquerda != NULL) {
            atual = atual->esquerda;
        } else if (escolha == 'd' && atual->direita != NULL) {
            atual = atual->direita;
        } else if (escolha == 's') {
            printf("Você decidiu encerrar a exploração.\n");
            break;
        } else {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

// Função principal
int main() {
    // Criação da árvore (nós da mansão)
    No *hall = criarNo("Hall de Entrada");
    hall->esquerda = criarNo("Sala de Estar");
    hall->direita = criarNo("Cozinha");

    hall->esquerda->esquerda = criarNo("Biblioteca");
    hall->esquerda->direita = criarNo("Jardim");

    hall->direita->esquerda = criarNo("Despensa");
    hall->direita->direita = criarNo("Sala de Jantar");

    printf("=== Detective Quest ===\n");
    printf("Explore a mansão e descubra os segredos...\n");

    // Exploração começa pelo nó raiz (Hall)
    explorarNos(hall);

    // Liberação de memória
    free(hall->esquerda->esquerda);
    free(hall->esquerda->direita);
    free(hall->direita->esquerda);
    free(hall->direita->direita);
    free(hall->esquerda);
    free(hall->direita);
    free(hall);

    return 0;
}
