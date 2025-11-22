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
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0';  // Remover o '\n' do nome

        printf("Cor do exército: ");
        fgets(mapa[i].cor, sizeof(mapa[i].cor), stdin);
        mapa[i].cor[strcspn(mapa[i].cor, "\n")] = '\0';  // Remover o '\n' da cor

        printf("Número de tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar(); // limpar buffer do teclado (remover '\n' residual)
    }
}

// Função para atribuir uma missão aleatória ao jogador
void atribuirMissao(char* missao, char* missoes[], int totalMissoes) {
    int sorteio = rand() % totalMissoes;  // Sorteio aleatório da missão
    strcpy(missao, missoes[sorteio]);
}

// Função para exibir todos os territórios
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

// Função para verificar se a missão foi cumprida
int verificarMissao(char* missao, Territorio* mapa, int qtd) {
    // Missão 1: Conquistar 3 territórios consecutivos (exemplo)
    if (strcmp(missao, "Conquistar 3 territórios consecutivos") == 0) {
        for (int i = 0; i < qtd - 2; i++) {
            if (strcmp(mapa[i].cor, mapa[i + 1].cor) == 0 &&
                strcmp(mapa[i + 1].cor, mapa[i + 2].cor) == 0) {
                return 1;  // Missão completada
            }
        }
    }

    // Outras missões podem ser verificadas aqui de forma similar...

    return 0;  // Missão não cumprida
}

// Liberação da memória alocada
void liberarMemoria(Territorio* mapa, char* missao) {
    free(mapa);
    free(missao);
}

// Função para pausar a execução até o usuário pressionar uma tecla (para Windows)
void pausar() {
    printf("\nPressione Enter para continuar...");
    getchar(); // Espera pela tecla Enter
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

    // Alocação dinâmica da missão do jogador
    char* missao = (char*)malloc(100 * sizeof(char));  // Espaço para a missão

    if (missao == NULL) {
        printf("Erro ao alocar memória para missão!\n");
        liberarMemoria(mapa, missao);
        return 1;
    }

    // Vetor com missões possíveis
    char* missoes[] = {
        "Conquistar 3 territórios consecutivos",
        "Eliminar todas as tropas da cor vermelha",
        "Controlar o território X",
        "Eliminar um jogador inteiro",
        "Conquistar 5 territórios e manter 10 tropas"
    };

    int totalMissoes = sizeof(missoes) / sizeof(missoes[0]);

    // Atribui uma missão aleatória ao jogador
    atribuirMissao(missao, missoes, totalMissoes);

    // Exibe a missão para o jogador no início
    printf("\nSua missão é: %s\n", missao);

    // Cadastro de territórios
    cadastrarTerritorios(mapa, qtd);

    // Simulação do jogo
    int turno = 0;
    while (1) {
        printf("\n--- Turno %d ---\n", ++turno);
        mostrarTerritorios(mapa, qtd);

        int a, d;
        printf("\nEscolha o ID do território atacante: ");
        scanf("%d", &a);

        printf("Escolha o ID do território defensor: ");
        scanf("%d", &d);

        // Validações
        if (a < 0 || a >= qtd || d < 0 || d >= qtd) {
            printf("\nIDs inválidos!\n");
            continue;
        }

        if (strcmp(mapa[a].cor, mapa[d].cor) == 0) {
            printf("\nVocê não pode atacar um aliado!\n");
            continue;
        }

        // Realiza o ataque
        atacar(&mapa[a], &mapa[d]);

        // Verifica a missão
        if (verificarMissao(missao, mapa, qtd)) {
            printf("\nVocê completou sua missão! Vitória!\n");
            break;
        }
    }

    // Liberação da memória
    liberarMemoria(mapa, missao);

    // Pausa no final (somente Windows)
    system("pause");

    return 0;
}
