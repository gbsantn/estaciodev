/*
  Gerenciador de Componentes - Torre de Resgate
  - Suporta até 20 componentes (nome, tipo, prioridade)
  - Ordenações:
      * Bubble sort por nome (string)
      * Insertion sort por tipo (string)
      * Selection sort por prioridade (int)
  - Busca binária por nome (aplicável após ordenação por nome)
  - Conta o número de comparações e mede tempo (clock)
  - Entrada via fgets, interface de menu simples
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20
#define MAX_NOME 30
#define MAX_TIPO 20

typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int prioridade;
} Componente;

/* Estrutura para guardar resultados de tempo e comparações */
typedef struct {
    long comparacoes;
    double tempo_secs;
} Resultado;

/* Prototipos */
void lerString(char *buffer, int tamanho);
void mostrarComponentes(Componente arr[], int n);
Resultado bubbleSortPorNome(Componente arr[], int n);
Resultado insertionSortPorTipo(Componente arr[], int n);
Resultado selectionSortPorPrioridade(Componente arr[], int n);
int buscaBinariaPorNome(Componente arr[], int n, const char *chave, long *comparacoes);
void trocarComponentes(Componente *a, Componente *b);
void copiarVetor(Componente dest[], Componente src[], int n);

/* Função para ler string com fgets e remover '\n' */
void lerString(char *buffer, int tamanho) {
    if (fgets(buffer, tamanho, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
}

/* Imprime o vetor de componentes formatado */
void mostrarComponentes(Componente arr[], int n) {
    printf("\n----- Componentes (total: %d) -----\n", n);
    printf("%-3s %-30s %-20s %s\n", "idx", "NOME", "TIPO", "PRIORIDADE");
    for (int i = 0; i < n; i++) {
        printf("%-3d %-30s %-20s %d\n", i, arr[i].nome, arr[i].tipo, arr[i].prioridade);
    }
    printf("-----------------------------------\n");
}

/* Troca auxiliar */
void trocarComponentes(Componente *a, Componente *b) {
    Componente tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Cópia de vetor */
void copiarVetor(Componente dest[], Componente src[], int n) {
    for (int i = 0; i < n; i++) dest[i] = src[i];
}

/* Bubble sort por nome (ordem lexicográfica crescente)
   Conta comparações como número de strcmp executados */
Resultado bubbleSortPorNome(Componente arr[], int n) {
    Resultado res = {0, 0.0};
    clock_t t0 = clock();
    int trocou;
    for (int pass = 0; pass < n - 1; pass++) {
        trocou = 0;
        for (int j = 0; j < n - 1 - pass; j++) {
            res.comparacoes++;
            if (strcmp(arr[j].nome, arr[j+1].nome) > 0) {
                trocarComponentes(&arr[j], &arr[j+1]);
                trocou = 1;
            }
        }
        if (!trocou) break; /* já ordenado */
    }
    clock_t t1 = clock();
    res.tempo_secs = (double)(t1 - t0) / CLOCKS_PER_SEC;
    return res;
}

/* Insertion sort por tipo (ordem lexicográfica crescente)
   Conta comparações como número de strcmp realizados com o elemento chave */
Resultado insertionSortPorTipo(Componente arr[], int n) {
    Resultado res = {0, 0.0};
    clock_t t0 = clock();
    for (int i = 1; i < n; i++) {
        Componente chave = arr[i];
        int j = i - 1;
        /* enquanto j >= 0 e arr[j].tipo > chave.tipo, desloca */
        while (j >= 0) {
            res.comparacoes++;
            if (strcmp(arr[j].tipo, chave.tipo) > 0) {
                arr[j+1] = arr[j];
                j--;
            } else {
                break;
            }
        }
        arr[j+1] = chave;
    }
    clock_t t1 = clock();
    res.tempo_secs = (double)(t1 - t0) / CLOCKS_PER_SEC;
    return res;
}

/* Selection sort por prioridade (ordem crescente: prioridade 1 .. 10)
   Conta comparações como número de comparações entre inteiros */
Resultado selectionSortPorPrioridade(Componente arr[], int n) {
    Resultado res = {0, 0.0};
    clock_t t0 = clock();
    for (int i = 0; i < n - 1; i++) {
        int idxMin = i;
        for (int j = i + 1; j < n; j++) {
            res.comparacoes++;
            if (arr[j].prioridade < arr[idxMin].prioridade) {
                idxMin = j;
            }
        }
        if (idxMin != i) trocarComponentes(&arr[i], &arr[idxMin]);
    }
    clock_t t1 = clock();
    res.tempo_secs = (double)(t1 - t0) / CLOCKS_PER_SEC;
    return res;
}

/* Busca binária por nome (aplicável somente se arr está ordenado por nome).
   Retorna índice encontrado ou -1 se não achar.
   Conta comparações (cada strcmp entre chave e arr[mid]). */
int buscaBinariaPorNome(Componente arr[], int n, const char *chave, long *comparacoes) {
    int lo = 0, hi = n - 1;
    *comparacoes = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        (*comparacoes)++;
        int cmp = strcmp(chave, arr[mid].nome);
        if (cmp == 0) return mid;
        else if (cmp < 0) hi = mid - 1;
        else lo = mid + 1;
    }
    return -1;
}

/* Programa principal: menu, leituras e uso das funções acima */
int main(void) {
    Componente componentes[MAX_COMPONENTES];
    Componente buffer[MAX_COMPONENTES]; /* para manter cópia se necessário */
    int n = 0;
    int opcao;
    int ordenadoPorNome = 0; /* flag: se o vetor atual está ordenado por nome */

    printf("=== Gerenciador de Componentes - Torre de Resgate ===\n\n");

    /* Entrada de componentes */
    printf("Cadastro de componentes (max %d). Para parar, deixe o NOME vazio.\n", MAX_COMPONENTES);
    for (int i = 0; i < MAX_COMPONENTES; i++) {
        printf("\nComponente %d\n", i);
        printf("Nome: ");
        lerString(componentes[i].nome, MAX_NOME);
        if (strlen(componentes[i].nome) == 0) {
            break;
        }
        printf("Tipo: ");
        lerString(componentes[i].tipo, MAX_TIPO);

        /* prioridade numérica entre 1 e 10 */
        int p = 0;
        while (1) {
            char line[32];
            printf("Prioridade (1-10): ");
            lerString(line, sizeof(line));
            p = atoi(line);
            if (p >= 1 && p <= 10) break;
            printf("Valor inválido. Informe entre 1 e 10.\n");
        }
        componentes[i].prioridade = p;
        n++;
    }

    if (n == 0) {
        printf("\nNenhum componente cadastrado. Encerrando.\n");
        return 0;
    }

    /* Mantemos uma cópia do estado inicial (não ordenado) para comparação se o usuário quiser */
    copiarVetor(buffer, componentes, n);

    /* Menu principal */
    do {
        printf("\n--- Menu Principal ---\n");
        printf("1 - Mostrar componentes\n");
        printf("2 - Ordenar por NOME (Bubble Sort)\n");
        printf("3 - Ordenar por TIPO (Insertion Sort)\n");
        printf("4 - Ordenar por PRIORIDADE (Selection Sort)\n");
        printf("5 - Busca BINÁRIA por NOME (requer ordenação por NOME)\n");
        printf("6 - Restaurar ordem original (cópia de entrada)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        if (scanf("%d%*c", &opcao) != 1) { /* %*c consome newline */
            printf("Entrada inválida. Saindo.\n");
            break;
        }

        switch (opcao) {
            case 1:
                mostrarComponentes(componentes, n);
                break;

            case 2: { /* Bubble sort por nome */
                Componente trabalho[MAX_COMPONENTES];
                copiarVetor(trabalho, componentes, n);
                Resultado r = bubbleSortPorNome(trabalho, n);
                printf("\nResultado: Bubble Sort por NOME\n");
                printf("Comparações (strcmp): %ld\n", r.comparacoes);
                printf("Tempo: %.6f segundos\n", r.tempo_secs);
                /* substituir vetor atual pelo ordenado */
                copiarVetor(componentes, trabalho, n);
                ordenadoPorNome = 1;
                mostrarComponentes(componentes, n);
                break;
            }

            case 3: { /* Insertion sort por tipo */
                Componente trabalho[MAX_COMPONENTES];
                copiarVetor(trabalho, componentes, n);
                Resultado r = insertionSortPorTipo(trabalho, n);
                printf("\nResultado: Insertion Sort por TIPO\n");
                printf("Comparações (strcmp): %ld\n", r.comparacoes);
                printf("Tempo: %.6f segundos\n", r.tempo_secs);
                copiarVetor(componentes, trabalho, n);
                ordenadoPorNome = 0; /* ordem por nome não garantida */
                mostrarComponentes(componentes, n);
                break;
            }

            case 4: { /* Selection sort por prioridade */
                Componente trabalho[MAX_COMPONENTES];
                copiarVetor(trabalho, componentes, n);
                Resultado r = selectionSortPorPrioridade(trabalho, n);
                printf("\nResultado: Selection Sort por PRIORIDADE\n");
                printf("Comparações (inteiras): %ld\n", r.comparacoes);
                printf("Tempo: %.6f segundos\n", r.tempo_secs);
                copiarVetor(componentes, trabalho, n);
                ordenadoPorNome = 0;
                mostrarComponentes(componentes, n);
                break;
            }

            case 5: { /* Busca binária por nome - requer ordenadoPorNome */
                if (!ordenadoPorNome) {
                    printf("\n⚠️  O vetor precisa estar ordenado por NOME antes de usar a busca binária.\n");
                    printf("    Use a opção 2 (Bubble Sort por NOME) primeiro.\n");
                    break;
                }
                char chave[MAX_NOME];
                printf("Informe o NOME a buscar: ");
                lerString(chave, MAX_NOME);
                if (strlen(chave) == 0) {
                    printf("Nome vazio. Cancelado.\n");
                    break;
                }
                long comparacoes = 0;
                clock_t t0 = clock();
                int idx = buscaBinariaPorNome(componentes, n, chave, &comparacoes);
                clock_t t1 = clock();
                double tempo = (double)(t1 - t0) / CLOCKS_PER_SEC;

                if (idx >= 0) {
                    printf("\n✅ Componente encontrado no índice %d:\n", idx);
                    printf("Nome: %s\nTipo: %s\nPrioridade: %d\n", componentes[idx].nome, componentes[idx].tipo, componentes[idx].prioridade);
                } else {
                    printf("\n❌ Componente '%s' NÃO encontrado.\n", chave);
                }
                printf("Comparações na busca: %ld\n", comparacoes);
                printf("Tempo de busca (clock): %.9f segundos\n", tempo);
                break;
            }

            case 6:
                copiarVetor(componentes, buffer, n);
                ordenadoPorNome = 0;
                printf("\nOrdem original restaurada.\n");
                break;

            case 0:
                printf("Encerrando. Boa sorte na montagem da torre!\n");
                break;

            default:
                printf("Opção inválida. Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}
