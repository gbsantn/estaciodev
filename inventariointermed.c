#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITENS 10

// ==========================
// STRUCTS
// ==========================

// Item da mochila
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// Nó da lista encadeada
typedef struct No {
    Item dados;
    struct No* proximo;
} No;

// ==========================
// VARIÁVEIS GLOBAIS
// ==========================
int comparacoes = 0; // Contador de comparações

// ==========================
// FUNÇÕES VETOR
// ==========================
void inserirItemVetor(Item mochila[], int *numItens) {
    if (*numItens >= MAX_ITENS) {
        printf("\n[ERRO] Mochila cheia!\n");
        return;
    }
    Item novo;
    printf("\nNome: ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';
    printf("Tipo: ");
    fgets(novo.tipo, sizeof(novo.tipo), stdin);
    novo.tipo[strcspn(novo.tipo, "\n")] = '\0';
    printf("Quantidade: ");
    scanf("%d", &novo.quantidade);
    getchar();

    mochila[*numItens] = novo;
    (*numItens)++;
    printf("\nItem inserido no vetor!\n");
}

void removerItemVetor(Item mochila[], int *numItens) {
    char nomeBusca[30];
    printf("\nNome do item a remover: ");
    fgets(nomeBusca, sizeof(nomeBusca), stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

    for (int i = 0; i < *numItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            for (int j = i; j < *numItens - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            (*numItens)--;
            printf("\nItem removido!\n");
            return;
        }
    }
    printf("\nItem nao encontrado!\n");
}

void listarItensVetor(Item mochila[], int numItens) {
    if (numItens == 0) {
        printf("\nMochila vazia.\n");
        return;
    }
    printf("\n=== Mochila (Vetor) ===\n");
    for (int i = 0; i < numItens; i++) {
        printf("%d) Nome: %s | Tipo: %s | Quantidade: %d\n",
               i + 1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}

int buscarSequencialVetor(Item mochila[], int numItens, char nome[]) {
    comparacoes = 0;
    for (int i = 0; i < numItens; i++) {
        comparacoes++;
        if (strcmp(mochila[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

void ordenarVetor(Item mochila[], int numItens) {
    for (int i = 0; i < numItens - 1; i++) {
        for (int j = 0; j < numItens - i - 1; j++) {
            if (strcmp(mochila[j].nome, mochila[j + 1].nome) > 0) {
                Item temp = mochila[j];
                mochila[j] = mochila[j + 1];
                mochila[j + 1] = temp;
            }
        }
    }
    printf("\nVetor ordenado por nome!\n");
}

int buscarBinariaVetor(Item mochila[], int numItens, char nome[]) {
    comparacoes = 0;
    int inicio = 0, fim = numItens - 1;
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        comparacoes++;
        int cmp = strcmp(mochila[meio].nome, nome);
        if (cmp == 0) return meio;
        else if (cmp < 0) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}

// ==========================
// FUNÇÕES LISTA ENCADEADA
// ==========================
void inserirItemLista(No **inicio) {
    No* novo = (No*) malloc(sizeof(No));
    if (!novo) {
        printf("\n[ERRO] Falha ao alocar memoria.\n");
        return;
    }
    printf("\nNome: ");
    fgets(novo->dados.nome, sizeof(novo->dados.nome), stdin);
    novo->dados.nome[strcspn(novo->dados.nome, "\n")] = '\0';
    printf("Tipo: ");
    fgets(novo->dados.tipo, sizeof(novo->dados.tipo), stdin);
    novo->dados.tipo[strcspn(novo->dados.tipo, "\n")] = '\0';
    printf("Quantidade: ");
    scanf("%d", &novo->dados.quantidade);
    getchar();

    novo->proximo = *inicio;
    *inicio = novo;
    printf("\nItem inserido na lista!\n");
}

void removerItemLista(No **inicio) {
    if (*inicio == NULL) {
        printf("\nLista vazia!\n");
        return;
    }
    char nomeBusca[30];
    printf("\nNome do item a remover: ");
    fgets(nomeBusca, sizeof(nomeBusca), stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

    No *atual = *inicio, *anterior = NULL;
    while (atual != NULL) {
        if (strcmp(atual->dados.nome, nomeBusca) == 0) {
            if (anterior == NULL) {
                *inicio = atual->proximo;
            } else {
                anterior->proximo = atual->proximo;
            }
            free(atual);
            printf("\nItem removido da lista!\n");
            return;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    printf("\nItem nao encontrado!\n");
}

void listarItensLista(No *inicio) {
    if (inicio == NULL) {
        printf("\nLista vazia.\n");
        return;
    }
    printf("\n=== Mochila (Lista) ===\n");
    No* atual = inicio;
    int i = 1;
    while (atual != NULL) {
        printf("%d) Nome: %s | Tipo: %s | Quantidade: %d\n",
               i, atual->dados.nome, atual->dados.tipo, atual->dados.quantidade);
        atual = atual->proximo;
        i++;
    }
}

No* buscarSequencialLista(No *inicio, char nome[]) {
    comparacoes = 0;
    No* atual = inicio;
    while (atual != NULL) {
        comparacoes++;
        if (strcmp(atual->dados.nome, nome) == 0) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

// ==========================
// MENU PRINCIPAL
// ==========================
int main() {
    Item mochilaVetor[MAX_ITENS];
    int numItensVetor = 0;
    No* mochilaLista = NULL;

    int opcao, estrutura;
    do {
        printf("\n===== SISTEMA DE INVENTARIO =====\n");
        printf("1 - Usar Vetor\n");
        printf("2 - Usar Lista Encadeada\n");
        printf("0 - Sair\n");
        printf("Escolha a estrutura: ");
        scanf("%d", &estrutura);
        getchar();

        if (estrutura == 0) break;

        do {
            printf("\n--- Menu de Operacoes ---\n");
            printf("1 - Inserir Item\n");
            printf("2 - Remover Item\n");
            printf("3 - Listar Itens\n");
            printf("4 - Buscar Sequencial\n");
            if (estrutura == 1) {
                printf("5 - Ordenar Vetor\n");
                printf("6 - Buscar Binaria\n");
            }
            printf("0 - Voltar\n");
            printf("Escolha: ");
            scanf("%d", &opcao);
            getchar();

            if (estrutura == 1) { // Vetor
                char nomeBusca[30];
                int pos;
                switch (opcao) {
                    case 1: inserirItemVetor(mochilaVetor, &numItensVetor); break;
                    case 2: removerItemVetor(mochilaVetor, &numItensVetor); break;
                    case 3: listarItensVetor(mochilaVetor, numItensVetor); break;
                    case 4:
                        printf("Nome do item: ");
                        fgets(nomeBusca, sizeof(nomeBusca), stdin);
                        nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
                        pos = buscarSequencialVetor(mochilaVetor, numItensVetor, nomeBusca);
                        if (pos != -1)
                            printf("\nItem encontrado no vetor! Comparacoes: %d\n", comparacoes);
                        else
                            printf("\nItem nao encontrado! Comparacoes: %d\n", comparacoes);
                        break;
                    case 5: ordenarVetor(mochilaVetor, numItensVetor); break;
                    case 6:
                        printf("Nome do item: ");
                        fgets(nomeBusca, sizeof(nomeBusca), stdin);
                        nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
                        pos = buscarBinariaVetor(mochilaVetor, numItensVetor, nomeBusca);
                        if (pos != -1)
                            printf("\nItem encontrado na posicao %d! Comparacoes: %d\n", pos + 1, comparacoes);
                        else
                            printf("\nItem nao encontrado! Comparacoes: %d\n", comparacoes);
                        break;
                }
            } else if (estrutura == 2) { // Lista encadeada
                char nomeBusca[30];
                No* encontrado;
                switch (opcao) {
                    case 1: inserirItemLista(&mochilaLista); break;
                    case 2: removerItemLista(&mochilaLista); break;
                    case 3: listarItensLista(mochilaLista); break;
                    case 4:
                        printf("Nome do item: ");
                        fgets(nomeBusca, sizeof(nomeBusca), stdin);
                        nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
                        encontrado = buscarSequencialLista(mochilaLista, nomeBusca);
                        if (encontrado)
                            printf("\nItem encontrado na lista! Comparacoes: %d\n", comparacoes);
                        else
                            printf("\nItem nao encontrado! Comparacoes: %d\n", comparacoes);
                        break;
                }
            }
        } while (opcao != 0);

    } while (estrutura != 0);

    printf("\nEncerrando o sistema... Ate logo!\n");
    return 0;
}
