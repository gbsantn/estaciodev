#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5   // tamanho fixo da fila
#define MAX_PILHA 3  // capacidade máxima da pilha de reserva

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

// Estrutura da pilha linear
typedef struct {
    Peca itens[MAX_PILHA];
    int topo;
} Pilha;

// Variável global para gerar IDs únicos
int contadorID = 0;

// ---------------------------
// Funções auxiliares
// ---------------------------

// Inicializa a fila
void inicializarFila(Fila *f) {
    f->frente = 0;
    f->tras = -1;
    f->qtd = 0;
}

// Inicializa a pilha
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// Verifica se fila está cheia
int filaCheia(Fila *f) {
    return f->qtd == MAX_FILA;
}

// Verifica se fila está vazia
int filaVazia(Fila *f) {
    return f->qtd == 0;
}

// Verifica se pilha está cheia
int pilhaCheia(Pilha *p) {
    return p->topo == MAX_PILHA - 1;
}

// Verifica se pilha está vazia
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

// Gera nova peça automaticamente
Peca gerarPeca() {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = contadorID++;
    return nova;
}

// Enfileira peça
void enfileirar(Fila *f, Peca p) {
    if (filaCheia(f)) return;
    f->tras = (f->tras + 1) % MAX_FILA;
    f->itens[f->tras] = p;
    f->qtd++;
}

// Desenfileira peça
Peca desenfileirar(Fila *f) {
    Peca removida = {'-', -1};
    if (filaVazia(f)) return removida;
    removida = f->itens[f->frente];
    f->frente = (f->frente + 1) % MAX_FILA;
    f->qtd--;
    return removida;
}

// Empilha peça
void empilhar(Pilha *p, Peca nova) {
    if (pilhaCheia(p)) {
        printf("⚠️ Pilha cheia! Não é possível reservar mais peças.\n");
        return;
    }
    p->itens[++p->topo] = nova;
}

// Desempilha peça
Peca desempilhar(Pilha *p) {
    Peca removida = {'-', -1};
    if (pilhaVazia(p)) {
        printf("⚠️ Pilha vazia! Não há peça reservada.\n");
        return removida;
    }
    return p->itens[p->topo--];
}

// Mostra estado da fila e da pilha
void mostrarEstado(Fila *f, Pilha *p) {
    printf("\n=== Estado atual ===\n");

    // Mostrar fila
    printf("Fila de peças: ");
    if (filaVazia(f)) {
        printf("[vazia]");
    } else {
        for (int i = 0; i < f->qtd; i++) {
            int idx = (f->frente + i) % MAX_FILA;
            printf("[%c %d] ", f->itens[idx].nome, f->itens[idx].id);
        }
    }
    printf("\n");

    // Mostrar pilha
    printf("Pilha de reserva (Topo -> Base): ");
    if (pilhaVazia(p)) {
        printf("[vazia]");
    } else {
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d] ", p->itens[i].nome, p->itens[i].id);
        }
    }
    printf("\n====================\n");
}

// ---------------------------
// Função principal
// ---------------------------
int main() {
    Fila fila;
    Pilha pilha;
    int opcao;

    srand(time(NULL));

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Preenche fila inicial
    for (int i = 0; i < MAX_FILA; i++) {
        enfileirar(&fila, gerarPeca());
    }

    do {
        mostrarEstado(&fila, &pilha);

        printf("\nOpções de ação:\n");
        printf("1 - Jogar peça\n");
        printf("2 - Reservar peça\n");
        printf("3 - Usar peça reservada\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: { // jogar peça
                Peca jogada = desenfileirar(&fila);
                if (jogada.id != -1) {
                    printf("👉 Jogou a peça: [%c %d]\n", jogada.nome, jogada.id);
                    enfileirar(&fila, gerarPeca()); // mantém fila cheia
                }
                break;
            }
            case 2: { // reservar peça
                if (!filaVazia(&fila) && !pilhaCheia(&pilha)) {
                    Peca reservada = desenfileirar(&fila);
                    empilhar(&pilha, reservada);
                    printf("📦 Peça reservada: [%c %d]\n", reservada.nome, reservada.id);
                    enfileirar(&fila, gerarPeca()); // mantém fila cheia
                }
                break;
            }
            case 3: { // usar peça reservada
                if (!pilhaVazia(&pilha)) {
                    Peca usada = desempilhar(&pilha);
                    printf("✅ Peça usada da reserva: [%c %d]\n", usada.nome, usada.id);
                }
                break;
            }
            case 0:
                printf("👋 Saindo...\n");
                break;
            default:
                printf("⚠️ Opção inválida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}
