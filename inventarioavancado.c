#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20

// ==========================
// STRUCT
// ==========================
typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

// ==========================
// VARIÁVEIS GLOBAIS
// ==========================
long long comparacoes = 0; // contador de comparações

// ==========================
// FUNÇÕES DE APOIO
// ==========================
void mostrarComponentes(Componente v[], int n) {
    printf("\n=== Componentes da Torre ===\n");
    for (int i = 0; i < n; i++) {
        printf("%d) Nome: %s | Tipo: %s | Prioridade: %d\n",
               i + 1, v[i].nome, v[i].tipo, v[i].prioridade);
    }
}

// ==========================
// ALGORITMOS DE ORDENAÇÃO
// ==========================

// Bubble Sort (ordenar por nome)
void bubbleSortNome(Componente v[], int n) {
    comparacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparacoes++;
            if (strcmp(v[j].nome, v[j + 1].nome) > 0) {
                Componente temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
}

// Insertion Sort (ordenar por tipo)
void insertionSortTipo(Componente v[], int n) {
    comparacoes = 0;
    for (int i = 1; i < n; i++) {
        Componente chave = v[i];
        int j = i - 1;
        while (j >= 0) {
            comparacoes++;
            if (strcmp(v[j].tipo, chave.tipo) > 0) {
                v[j + 1] = v[j];
                j--;
            } else break;
        }
        v[j + 1] = chave;
    }
}

// Selection Sort (ordenar por prioridade)
void selectionSortPrioridade(Componente v[], int n) {
    comparacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            comparacoes++;
            if (v[j].prioridade < v[min].prioridade) {
                min = j;
            }
        }
        if (min != i) {
            Componente temp = v[i];
            v[i] = v[min];
            v[min] = temp;
        }
    }
}

// ==========================
// BUSCA BINÁRIA (apenas após ordenar por nome)
// ==========================
int buscaBinariaPorNome(Componente v[], int n, char chave[]) {
    int inicio = 0, fim = n - 1;
    comparacoes = 0;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        comparacoes++;
        int cmp = strcmp(v[meio].nome, chave);

        if (cmp == 0) return meio;
        else if (cmp < 0) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}

// ==========================
// MEDIÇÃO DE TEMPO
// ==========================
void medirTempo(void (*algoritmo)(Componente[], int), Componente v[], int n) {
    clock_t inicio, fim;
    inicio = clock();
    algoritmo(v, n);
    fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    printf("\nTempo de execucao: %.6f segundos\n", tempo);
    printf("Comparacoes realizadas: %lld\n", comparacoes);
}

// ==========================
// PROGRAMA PRINCIPAL
// ==========================
int main() {
    Componente torre[MAX_COMPONENTES];
    int numComponentes = 0;
    int opcao;

    do {
        printf("\n===== SISTEMA TORRE DE RESGATE =====\n");
        printf("1 - Cadastrar Componente\n");
        printf("2 - Ordenar por Nome (Bubble Sort)\n");
        printf("3 - Ordenar por Tipo (Insertion Sort)\n");
        printf("4 - Ordenar por Prioridade (Selection Sort)\n");
        printf("5 - Busca Binaria por Nome\n");
        printf("6 - Mostrar Componentes\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                if (numComponentes >= MAX_COMPONENTES) {
                    printf("\n[ERRO] Limite maximo de componentes atingido!\n");
                } else {
                    printf("\nNome do componente: ");
                    fgets(torre[numComponentes].nome, sizeof(torre[numComponentes].nome), stdin);
                    torre[numComponentes].nome[strcspn(torre[numComponentes].nome, "\n")] = '\0';

                    printf("Tipo do componente: ");
                    fgets(torre[numComponentes].tipo, sizeof(torre[numComponentes].tipo), stdin);
                    torre[numComponentes].tipo[strcspn(torre[numComponentes].tipo, "\n")] = '\0';

                    printf("Prioridade (1 a 10): ");
                    scanf("%d", &torre[numComponentes].prioridade);
                    getchar();

                    numComponentes++;
                    printf("\nComponente cadastrado!\n");
                }
                break;

            case 2:
                medirTempo(bubbleSortNome, torre, numComponentes);
                mostrarComponentes(torre, numComponentes);
                break;

            case 3:
                medirTempo(insertionSortTipo, torre, numComponentes);
                mostrarComponentes(torre, numComponentes);
                break;

            case 4:
                medirTempo(selectionSortPrioridade, torre, numComponentes);
                mostrarComponentes(torre, numComponentes);
                break;

            case 5: {
                char chave[30];
                printf("\nDigite o nome do componente-chave: ");
                fgets(chave, sizeof(chave), stdin);
                chave[strcspn(chave, "\n")] = '\0';

                int pos = buscaBinariaPorNome(torre, numComponentes, chave);
                if (pos != -1) {
                    printf("\n[SUCESSO] Componente '%s' encontrado na posicao %d!\n", chave, pos + 1);
                } else {
                    printf("\n[FALHA] Componente '%s' nao encontrado!\n", chave);
                }
                printf("Comparacoes realizadas na busca binaria: %lld\n", comparacoes);
                break;
            }

            case 6:
                mostrarComponentes(torre, numComponentes);
                break;

            case 0:
                printf("\nEncerrando o sistema... Torre pronta!\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}
