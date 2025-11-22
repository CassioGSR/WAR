#include <stdio.h>
#include <string.h>


int main() {
    struct Territorio{
   char  nome [30];
   
   char cor [10];

   int tropas;
    
};

#define MAX_TERRITORIOS 5  // Definindo que serão 5 territórios

// Declarando um vetor de structs do tipo Territorio
struct Territorio territórios[MAX_TERRITORIOS];

 for (int i = 0; i < MAX_TERRITORIOS; i++) {
        printf("Cadastro do Territorio %d:\n", i + 1);  // Exibe qual território está sendo cadastrado

        // Entrada do nome do território
        printf("Nome do território: ");
        fgets(territórios[i].nome, sizeof(territórios[i].nome), stdin);  // Usamos fgets para evitar problemas com scanf
        // Remover o '\n' no final do nome, caso exista
        if (territórios[i].nome[strlen(territórios[i].nome) - 1] == '\n') {
            territórios[i].nome[strlen(territórios[i].nome) - 1] = '\0';
        }

        // Entrada da cor do exército
        printf("Cor do exército: ");
        fgets(territórios[i].cor, sizeof(territórios[i].cor), stdin);
        // Remover o '\n' da cor, se necessário
        if (territórios[i].cor[strlen(territórios[i].cor) - 1] == '\n') {
            territórios[i].cor[strlen(territórios[i].cor) - 1] = '\0';
        }

        // Entrada do número de tropas
        printf("Número de tropas: ");
        scanf("%d", &territórios[i].tropas);
        getchar();  // Consumir o '\n' restante da entrada do número de tropas
    }

    // Exibição dos dados
    printf("\nDados cadastrados:\n");
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        printf("\nTerritório %d:\n", i + 1);
        printf("Nome: %s\n", territórios[i].nome);
        printf("Cor do exército: %s\n", territórios[i].cor);
        printf("Número de tropas: %d\n", territórios[i].tropas);
    }

    return 0;

}