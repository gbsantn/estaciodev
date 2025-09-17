#include <stdio.h>   // Biblioteca para entrada e saída
#include <string.h>  // Biblioteca para manipulação de strings

// Definindo a struct Territorio
// Essa estrutura armazena nome, cor do exército e quantidade de tropas
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

int main() {
    // Declaração de um vetor com 5 elementos do tipo Territorio
    Territorio territorios[5];

    printf("=== Cadastro de Territórios ===\n");

    // Loop para cadastro dos 5 territórios
    for (int i = 0; i < 5; i++) {
        printf("\n--- Território %d ---\n", i + 1);

        printf("Digite o nome do território: ");
        scanf(" %[^\n]", territorios[i].nome);  // Lê string com espaços

        printf("Digite a cor do exército: ");
        scanf(" %[^\n]", territorios[i].cor);   // Lê string com espaços

        printf("Digite a quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);
    }

    // Exibindo os dados cadastrados
    printf("\n=== Dados dos Territórios Cadastrados ===\n");
    for (int i = 0; i < 5; i++) {
        printf("\nTerritório %d:\n", i + 1);
        printf("Nome: %s\n", territorios[i].nome);
        printf("Cor do Exército: %s\n", territorios[i].cor);
        printf("Quantidade de Tropas: %d\n", territorios[i].tropas);
    }

    return 0;
}
