#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ------------------ Estruturas ------------------

// Estrutura para representar cada sala da mansão
typedef struct Sala {
    char nome[50];            // Nome do cômodo
    char pista[100];          // Pista encontrada (pode ser vazia)
    struct Sala *esquerda;    // Caminho à esquerda
    struct Sala *direita;     // Caminho à direita
} Sala;

// Estrutura da árvore BST para armazenar pistas
typedef struct PistaNode {
    char pista[100];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;


// ------------------ Funções para Salas ------------------

// Cria dinamicamente uma sala com nome e pista
Sala* criarSala(const char *nome, const char *pista) {
    Sala *nova = (Sala*) malloc(sizeof(Sala));
    if (nova == NULL) {
        printf("Erro ao alocar memória para sala!\n");
        exit(1);
    }
    strcpy(nova->nome, nome);
    if (pista != NULL)
        strcpy(nova->pista, pista);
    else
        strcpy(nova->pista, ""); // sem pista
    nova->esquerda = NULL;
    nova->direita = NULL;
    return nova;
}


// ------------------ Funções para Pistas (BST) ------------------

// Cria um novo nó da BST
PistaNode* criarPistaNode(const char *pista) {
    PistaNode *novo = (PistaNode*) malloc(sizeof(PistaNode));
    if (novo == NULL) {
        printf("Erro ao alocar memória para pista!\n");
        exit(1);
    }
    strcpy(novo->pista, pista);
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

// Insere uma pista na BST em ordem alfabética
PistaNode* inserirPista(PistaNode *raiz, const char *pista) {
    if (raiz == NULL) {
        return criarPistaNode(pista);
    }
    if (strcmp(pista, raiz->pista) < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (strcmp(pista, raiz->pista) > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    // se for igual, ignora (não insere duplicata)
    return raiz;
}

// Exibe todas as pistas em ordem alfabética (in-order traversal)
void exibirPistas(PistaNode *raiz) {
    if (raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf(" - %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}


// ------------------ Exploração ------------------

// Explora a mansão e coleta pistas automaticamente
void explorarSalasComPistas(Sala *atual, PistaNode **raizPistas) {
    char escolha;

    while (atual != NULL) {
        printf("\nVocê está em: %s\n", atual->nome);

        // Se houver pista, adiciona na BST
        if (strlen(atual->pista) > 0) {
            printf("Você encontrou uma pista: \"%s\"\n", atual->pista);
            *raizPistas = inserirPista(*raizPistas, atual->pista);
        } else {
            printf("Não há pistas neste cômodo.\n");
        }

        // Mostra opções de navegação
        printf("Escolha um caminho:\n");
        if (atual->esquerda != NULL)
            printf(" - (e) Ir para %s\n", atual->esquerda->nome);
        if (atual->direita != NULL)
            printf(" - (d) Ir para %s\n", atual->direita->nome);
        printf(" - (s) Sair da exploração\n");
        printf("Sua escolha: ");
        scanf(" %c", &escolha);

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


// ------------------ Função Principal ------------------

int main() {
    // Construindo o mapa da mansão (árvore fixa)
    Sala *hall = criarSala("Hall de Entrada", "Um casaco molhado na porta");
    hall->esquerda = criarSala("Sala de Estar", "Um livro aberto na mesa");
    hall->direita = criarSala("Cozinha", "Uma faca manchada");

    hall->esquerda->esquerda = criarSala("Biblioteca", "Um diário antigo");
    hall->esquerda->direita = criarSala("Jardim", "");
    hall->direita->esquerda = criarSala("Despensa", "Uma caixa de veneno");
    hall->direita->direita = criarSala("Sala de Jantar", "Um copo quebrado");

    // Raiz da BST de pistas
    PistaNode *raizPistas = NULL;

    printf("=== Detective Quest ===\n");
    printf("Explore a mansão e colete pistas...\n");

    // Inicia exploração
    explorarSalasComPistas(hall, &raizPistas);

    // Exibe pistas coletadas
    printf("\n=== Pistas coletadas ===\n");
    if (raizPistas == NULL) {
        printf("Nenhuma pista foi coletada.\n");
    } else {
        exibirPistas(raizPistas);
    }

    return 0;
}
