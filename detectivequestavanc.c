#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 10

// ---------- Estruturas ----------
typedef struct Sala {
    char nome[50];
    char pista[100];
    struct Sala *esq;
    struct Sala *dir;
    struct Sala *pai; // para voltar
} Sala;

typedef struct PistaNode {
    char pista[100];
    struct PistaNode *esq, *dir;
} PistaNode;

typedef struct HashNode {
    char pista[100];
    char suspeito[50];
    struct HashNode *prox;
} HashNode;

// ---------- Variáveis globais ----------
PistaNode *arvorePistas = NULL;
HashNode *tabelaHash[HASH_SIZE];
char *suspeitos[] = {"Alice", "Bruno", "Carla", "Daniel"};
int qtdSuspeitos = 4;

// ---------- Funções auxiliares ----------
unsigned int hash(char *str) {
    unsigned int h = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        h = (h * 31 + str[i]) % HASH_SIZE;
    }
    return h;
}

// ---------- Criar cômodo ----------
Sala* criarSala(char *nome, char *pista) {
    Sala *nova = (Sala*)malloc(sizeof(Sala));
    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);
    nova->esq = nova->dir = nova->pai = NULL;
    return nova;
}

// ---------- Inserir pista na BST ----------
PistaNode* inserirPista(PistaNode *raiz, char *pista) {
    if (raiz == NULL) {
        PistaNode *novo = (PistaNode*)malloc(sizeof(PistaNode));
        strcpy(novo->pista, pista);
        novo->esq = novo->dir = NULL;
        return novo;
    }
    if (strcmp(pista, raiz->pista) < 0)
        raiz->esq = inserirPista(raiz->esq, pista);
    else if (strcmp(pista, raiz->pista) > 0)
        raiz->dir = inserirPista(raiz->dir, pista);
    return raiz;
}

// ---------- Inserir pista/suspeito na hash ----------
void inserirNaHash(char *pista, char *suspeito) {
    unsigned int idx = hash(pista);
    HashNode *novo = (HashNode*)malloc(sizeof(HashNode));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->prox = tabelaHash[idx];
    tabelaHash[idx] = novo;
}

// ---------- Buscar suspeito pela pista ----------
char* encontrarSuspeito(char *pista) {
    unsigned int idx = hash(pista);
    HashNode *atual = tabelaHash[idx];
    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito;
        }
        atual = atual->prox;
    }
    return NULL;
}

// ---------- Mostrar suspeitos e pistas ----------
void mostrarSuspeitos() {
    printf("\n==== Lista de suspeitos e pistas possíveis ====\n");
    for (int i = 0; i < qtdSuspeitos; i++) {
        printf("- %s: ", suspeitos[i]);
        int encontrou = 0;
        for (int j = 0; j < HASH_SIZE; j++) {
            HashNode *atual = tabelaHash[j];
            while (atual != NULL) {
                if (strcmp(atual->suspeito, suspeitos[i]) == 0) {
                    printf("[%s] ", atual->pista);
                    encontrou = 1;
                }
                atual = atual->prox;
            }
        }
        if (!encontrou) printf("Nenhuma pista cadastrada.");
        printf("\n");
    }
    printf("=============================================\n");
}

// ---------- Explorar salas ----------
void explorarSalas(Sala *atual) {
    char opcao;
    while (1) {
        printf("\nVocê está em: %s\n", atual->nome);
        if (strlen(atual->pista) > 0) {
            printf("Pista encontrada: %s\n", atual->pista);
            arvorePistas = inserirPista(arvorePistas, atual->pista);
        }

        mostrarSuspeitos();

        printf("\nEscolha o próximo passo:\n");
        if (atual->esq) printf("(e) Ir para a esquerda: %s\n", atual->esq->nome);
        if (atual->dir) printf("(d) Ir para a direita: %s\n", atual->dir->nome);
        if (atual->pai) printf("(v) Voltar para: %s\n", atual->pai->nome);
        printf("(s) Sair da exploração\n> ");
        scanf(" %c", &opcao);

        if (opcao == 'e' && atual->esq) {
            atual = atual->esq;
        } else if (opcao == 'd' && atual->dir) {
            atual = atual->dir;
        } else if (opcao == 'v' && atual->pai) {
            atual = atual->pai;
        } else if (opcao == 's') {
            break;
        } else {
            printf("Opção inválida!\n");
        }
    }
}

// ---------- Verificar suspeito final ----------
void verificarSuspeitoFinal() {
    printf("\n==== Julgamento Final ====\n");
    printf("Escolha o número do suspeito que deseja acusar:\n");
    for (int i = 0; i < qtdSuspeitos; i++) {
        printf("(%d) %s\n", i+1, suspeitos[i]);
    }

    int escolha;
    printf("> ");
    scanf("%d", &escolha);

    if (escolha < 1 || escolha > qtdSuspeitos) {
        printf("Escolha inválida.\n");
        return;
    }

    char *acusado = suspeitos[escolha - 1];
    int contador = 0;

    for (int j = 0; j < HASH_SIZE; j++) {
        HashNode *atual = tabelaHash[j];
        while (atual != NULL) {
            if (strcmp(atual->suspeito, acusado) == 0) {
                contador++;
            }
            atual = atual->prox;
        }
    }

    if (contador >= 2)
        printf("Você acertou! %s é o culpado com base em %d pistas!\n", acusado, contador);
    else
        printf("Acusação fraca... %s não pode ser condenado. (%d pistas)\n", acusado, contador);
}

// ---------- Programa principal ----------
int main() {
    // Criação manual da mansão
    Sala *entrada = criarSala("Entrada", "Chave antiga");
    Sala *biblioteca = criarSala("Biblioteca", "Livro rasgado");
    Sala *cozinha = criarSala("Cozinha", "Luvas sujas");
    Sala *jardim = criarSala("Jardim", "Pegadas na terra");
    Sala *porao = criarSala("Porão", "Contrato escondido");

    entrada->esq = biblioteca; biblioteca->pai = entrada;
    entrada->dir = cozinha; cozinha->pai = entrada;
    biblioteca->esq = jardim; jardim->pai = biblioteca;
    cozinha->dir = porao; porao->pai = cozinha;

    // Associação pistas → suspeitos
    inserirNaHash("Chave antiga", "Alice");
    inserirNaHash("Livro rasgado", "Bruno");
    inserirNaHash("Luvas sujas", "Carla");
    inserirNaHash("Pegadas na terra", "Daniel");
    inserirNaHash("Contrato escondido", "Alice");

    printf("Bem-vindo ao Detective Quest!\n");
    explorarSalas(entrada);
    verificarSuspeitoFinal();

    return 0;
}
