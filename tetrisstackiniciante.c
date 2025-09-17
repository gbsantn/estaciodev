#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5   // tamanho fixo da fila

// Estrutura que representa uma peça
typedef struct {
    char nome;  // tipo da peça: 'I', 'O', 'T', 'L'
    int id;     // identificador único
} Peca;

// Estrutura da fila circular
typedef struct {
    Peca itens[MAX_FILA];
    int frente;
    int tras;
    int qtd;
} Fila;

// Variável global para gerar IDs únicos
int contadorID = 0;

// Função para inicializar a fila
void inicializarFila(Fila *f) {
    f->frente = 0;
    f->tras = -1;
    f->qtd = 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *f) {
    return f->qtd == MAX_FILA;
}

// Verifica se a fila está vazia
int filaVazia(Fila *f) {
    return f->qtd == 0;
}

// Gera uma nova peça automaticamente
Peca gerarPeca() {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4]; // escolhe aleatoriamente
    nova.id = contadorID++;
    return nova;
}

// Insere nova peça na fila (enqueue)
void enfileirar(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("\n⚠️ A fila está cheia! Não é possível adicionar nova peça.\n");
        return;
    }
    f->tras = (f->tras + 1) % MAX_FILA;
    f->itens[f->tras] = p;
    f->qtd++;
}

// Remove peça da fila (dequeue)
Peca desenfileirar(Fila *f) {
    Peca removida = {'-', -1}; // peça inválida para retorno padrão
    if (filaVazia(f)) {
        printf("\n⚠️ A fila está vazia! Não há peça para jogar.\n");
        return removida;
    }
    removida = f->itens[f->frente];
    f->frente = (f->frente + 1) % MAX_FILA;
    f->qtd--;
    return removida;
}

// Exibe o estado atual da fila
void mostrarFila(Fila *f) {
    printf("\nFila de peças: ");
    if (filaVazia(f)) {
        printf("[vazia]\n");
        return;
    }

    int i, idx;
    for (i = 0; i < f->qtd; i++) {
        idx = (f->frente + i) % MAX_FILA;
        printf("[%c %d] ", f->itens[idx].nome, f->itens[idx].id);
    }
    printf("\n");
}

// ---------------------------
// Função principal
// ---------------------------
int main() {
    Fila fila;
    int opcao;
    srand(time(NULL)); // inicializa rand()

    inicializarFila(&fila);

    // Preenche a fila inicial com 5 peças
    for (int i = 0; i < MAX_FILA; i++) {
        enfileirar(&fila, gerarPeca());
    }

    do {
        mostrarFila(&fila);

        printf("\nOpções de ação:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Inserir nova peça (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                Peca jogada = desenfileirar(&fila);
                if (jogada.id != -1) {
                    printf("👉 Peça jogada: [%c %d]\n", jogada.nome, jogada.id);
                }
                break;
            }
            case 2: {
                Peca nova = gerarPeca();
                enfileirar(&fila, nova);
                if (!filaCheia(&fila)) {
                    printf("✅ Nova peça inserida: [%c %d]\n", nova.nome, nova.id);
                }
                break;
            }
            case 0:
                printf("👋 Saindo do jogo...\n");
                break;
            default:
                printf("⚠️ Opção inválida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}
