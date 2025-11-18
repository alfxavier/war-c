#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOME 30
#define MAX_COR  15

typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    int tropas;
} Territorio;

typedef struct {
    char descricao[120];
    int territoriosMinimos;
    int tropasMinimasTotais;
} Missao;

// --- Protótipos ---
Territorio *criarMapa(int *qtdTerritorios);
void cadastrarTerritorios(Territorio *mapa, int qtdTerritorios);
void listarTerritorios(const Territorio *mapa, int qtdTerritorios);
void atacar(Territorio *mapa, int qtdTerritorios);
Missao *criarMissaoPadrao(int qtdTerritorios);
int verificaVitoria(const Territorio *mapa, int qtdTerritorios, const Missao *missao);
void limpaBuffer();

// ----------------- Função principal -----------------
int main(void) {
    int qtdTerritorios;
    Territorio *mapa = criarMapa(&qtdTerritorios);
    if (mapa == NULL) {
        printf("Erro ao alocar memoria para o mapa.\n");
        return 1;
    }

    cadastrarTerritorios(mapa, qtdTerritorios);

    Missao *missao = criarMissaoPadrao(qtdTerritorios);
    if (missao == NULL) {
        printf("Erro ao alocar memoria para a missao.\n");
        free(mapa);
        return 1;
    }

    srand((unsigned) time(NULL));  // semente para os dados (rand)

    int opcao;
    do {
        printf("\n===== MENU WAR EM C =====\n");
        printf("1 - Listar territorios\n");
        printf("2 - Atacar\n");
        printf("3 - Ver missao\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        limpaBuffer();

        switch (opcao) {
            case 1:
                listarTerritorios(mapa, qtdTerritorios);
                break;
            case 2:
                atacar(mapa, qtdTerritorios);
                if (verificaVitoria(mapa, qtdTerritorios, missao)) {
                    printf("\n*** MISSAO CUMPRIDA! ***\n");
                    printf("%s\n", missao->descricao);
                    opcao = 0; // encerra o jogo
                }
                break;
            case 3:
                printf("\nMissao atual:\n%s\n", missao->descricao);
                printf("Requisitos:\n");
                printf("- Possuir ao menos %d territorios.\n", missao->territoriosMinimos);
                printf("- Ter pelo menos %d tropas no total.\n", missao->tropasMinimasTotais);
                break;
            case 0:
                printf("Encerrando o jogo...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    free(mapa);
    free(missao);

    return 0;
}

// --------------- Implementações ---------------------

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

// Cria dinamicamente o vetor de territorios
Territorio *criarMapa(int *qtdTerritorios) {
    printf("Quantos territorios terao no jogo? ");
    scanf("%d", qtdTerritorios);
    limpaBuffer();

    if (*qtdTerritorios <= 0) {
        printf("Quantidade invalida.\n");
        return NULL;
    }

    Territorio *mapa = (Territorio *) malloc((*qtdTerritorios) * sizeof(Territorio));
    return mapa;
}

// Cadastra os dados dos territorios (nome, cor, tropas)
void cadastrarTerritorios(Territorio *mapa, int qtdTerritorios) {
    printf("\n=== CADASTRO DE TERRITORIOS ===\n");
    for (int i = 0; i < qtdTerritorios; i++) {
        printf("\nTerritorio %d\n", i);
        printf("Nome: ");
        fgets(mapa[i].nome, MAX_NOME, stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0'; // remove '\n'

        printf("Cor: ");
        fgets(mapa[i].cor, MAX_COR, stdin);
        mapa[i].cor[strcspn(mapa[i].cor, "\n")] = '\0';

        printf("Quantidade inicial de tropas: ");
        scanf("%d", &mapa[i].tropas);
        limpaBuffer();

        if (mapa[i].tropas < 1) {
            mapa[i].tropas = 1; // pelo menos 1 tropa
        }
    }
}

// Lista todos os territorios na tela
void listarTerritorios(const Territorio *mapa, int qtdTerritorios) {
    printf("\n=== LISTA DE TERRITORIOS ===\n");
    for (int i = 0; i < qtdTerritorios; i++) {
        printf("[%d] %s | Cor: %s | Tropas: %d\n",
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

// Funcao de ataque utilizando ponteiros e alocacao dinamica
void atacar(Territorio *mapa, int qtdTerritorios) {
    int origem, destino;

    listarTerritorios(mapa, qtdTerritorios);

    printf("\nIndice do territorio atacante: ");
    scanf("%d", &origem);
    printf("Indice do territorio defensor: ");
    scanf("%d", &destino);
    limpaBuffer();

    if (origem < 0 || origem >= qtdTerritorios ||
        destino < 0 || destino >= qtdTerritorios ||
        origem == destino) {
        printf("Indices invalidos.\n");
        return;
    }

    if (mapa[origem].tropas < 2) {
        printf("O territorio atacante precisa de pelo menos 2 tropas para atacar.\n");
        return;
    }
    if (mapa[destino].tropas <= 0) {
        printf("O territorio defensor nao possui tropas.\n");
        return;
    }

    // Alocacao dinamica para representar os dados (1 dado p/ atacante e 1 p/ defensor)
    int *dadoAtacante = (int *) malloc(sizeof(int));
    int *dadoDefensor = (int *) malloc(sizeof(int));
    if (dadoAtacante == NULL || dadoDefensor == NULL) {
        printf("Falha na alocacao de memoria para os dados.\n");
        free(dadoAtacante);
        free(dadoDefensor);
        return;
    }

    printf("\n--- BATALHA: %s (A) x %s (D) ---\n",
           mapa[origem].nome, mapa[destino].nome);

    // Simples: um único confronto de dados
    *dadoAtacante = (rand() % 6) + 1;
    *dadoDefensor = (rand() % 6) + 1;

    printf("Dado atacante: %d\n", *dadoAtacante);
    printf("Dado defensor: %d\n", *dadoDefensor);

    if (*dadoAtacante > *dadoDefensor) {
        mapa[destino].tropas--;
        printf("Atacante vence a rodada! Defensor perde 1 tropa.\n");
    } else {
        mapa[origem].tropas--;
        printf("Defensor vence a rodada! Atacante perde 1 tropa.\n");
    }

    // Se defensor perdeu todas as tropas, territorio passa para o atacante
    if (mapa[destino].tropas <= 0) {
        printf("O territorio %s foi conquistado!\n", mapa[destino].nome);
        // opcional: mover 1 tropa do atacante para o novo territorio
        mapa[origem].tropas--;
        mapa[destino].tropas = 1;
        strcpy(mapa[destino].cor, mapa[origem].cor);
    }

    free(dadoAtacante);
    free(dadoDefensor);
}

// Cria dinamicamente uma missao simples de exemplo
Missao *criarMissaoPadrao(int qtdTerritorios) {
    Missao *m = (Missao *) malloc(sizeof(Missao));
    if (m == NULL) return NULL;

    // Exemplo de missao: controlar pelo menos metade dos territorios
    // e ter pelo menos qtdTerritorios * 2 tropas no total
    snprintf(m->descricao, sizeof(m->descricao),
             "Controlar pelo menos metade dos territorios e acumular tropas suficientes.");
    m->territoriosMinimos = (qtdTerritorios + 1) / 2;
    m->tropasMinimasTotais = qtdTerritorios * 2;

    return m;
}

// Verifica se a missao foi cumprida
int verificaVitoria(const Territorio *mapa, int qtdTerritorios, const Missao *missao) {
    int territoriosComTropas = 0;
    int tropasTotais = 0;

    for (int i = 0; i < qtdTerritorios; i++) {
        if (mapa[i].tropas > 0) {
            territoriosComTropas++;
            tropasTotais += mapa[i].tropas;
        }
    }

    if (territoriosComTropas >= missao->territoriosMinimos &&
        tropasTotais >= missao->tropasMinimasTotais) {
        return 1; // venceu
    }

    return 0; // ainda nao
}
