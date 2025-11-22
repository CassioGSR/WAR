#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da struct Territorio

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;


// Função para cadastrar os territórios dinamicamente

void cadastrarTerritorios(Territorio* mapa, int qtd) {
    for (int i = 0; i < qtd; i++) {
        printf("\nCadastro do Territorio %d:\n", i + 1);

        printf("Nome: ");
        fgets(mapa[i].nome, sizeof(mapa[i].nome), stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0';

        printf("Cor do exército: ");
        fgets(mapa[i].cor, sizeof(mapa[i].cor), stdin);
        mapa[i].cor[strcspn(mapa[i].cor, "\n")] = '\0';

        printf("Número de tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar(); // limpar buffer do teclado
    }
}


// Exibir todos os territórios

void mostrarTerritorios(Territorio* mapa, int qtd) {
    printf("\n======= Territórios no mapa =======\n");
    for (int i = 0; i < qtd; i++) {
        printf("\n(%d) %s\n", i, mapa[i].nome);
        printf("Cor: %s\n", mapa[i].cor);
        printf("Tropas: %d\n", mapa[i].tropas);
    }
}


// Função de ataque entre dois territórios

void atacar(Territorio* atacante, Territorio* defensor) {
    printf("\n\n===== SIMULAÇÃO DE ATAQUE =====\n");
    printf("%s (%s) está atacando %s (%s)!\n",
        atacante->nome, atacante->cor,
        defensor->nome, defensor->cor);

    int dadoA = rand() % 6 + 1;
    int dadoD = rand() % 6 + 1;

    printf("\nDado do atacante: %d", dadoA);
    printf("\nDado do defensor: %d\n", dadoD);

    if (dadoA > dadoD) {
        printf("\nO atacante venceu!\n");

        // Atualiza domínio e tropas do defensor
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;

        printf("\nO território %s agora pertence à cor %s e ficou com %d tropas.\n",
            defensor->nome, defensor->cor, defensor->tropas);

    } else {
        printf("\nO defensor resistiu ao ataque!\n");
        if (atacante->tropas > 0)
            atacante->tropas--;

        printf("O atacante perdeu 1 tropa e agora possui %d tropas.\n",
            atacante->tropas);
    }
}


// Liberação da memória alocada

void liberarMemoria(Territorio* mapa) {
    free(mapa);
}


// Programa principal

int main() {
    srand(time(NULL)); // garante aleatoriedade real

    int qtd;
    printf("Quantos territórios deseja cadastrar? ");
    scanf("%d", &qtd);
    getchar(); // limpar buffer

    // Alocação dinâmica do vetor de territórios
    Territorio* mapa = (Territorio*)calloc(qtd, sizeof(Territorio));

    if (mapa == NULL) {
        printf("Erro ao alocar memória!\n");
        return 1;
    }

    // Cadastro inicial
    cadastrarTerritorios(mapa, qtd);

    // Escolha do ataque
    printf("\n--- Escolha do ataque ---\n");
    mostrarTerritorios(mapa, qtd);

    int a, d;
    printf("\nEscolha o ID do território atacante: ");
    scanf("%d", &a);

    printf("Escolha o ID do território defensor: ");
    scanf("%d", &d);

    // Validações
    if (a < 0 || a >= qtd || d < 0 || d >= qtd) {
        printf("\nIDs inválidos!\n");
        liberarMemoria(mapa);
        return 1;
    }

    if (strcmp(mapa[a].cor, mapa[d].cor) == 0) {
        printf("\nUm território não pode atacar um aliado!\n");
        liberarMemoria(mapa);
        return 1;
    }

    // Realiza o ataque
    atacar(&mapa[a], &mapa[d]);

    // Exibir mapa atualizado
    printf("\n--- Mapa após o ataque ---\n");
    mostrarTerritorios(mapa, qtd);

    // Liberação da memória
    liberarMemoria(mapa);

    return 0;
}
