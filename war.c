// ============================================================================
//         PROJETO WAR ESTRUTURADO - DESAFIO DE CÓDIGO
// ============================================================================
//
// OBJETIVOS:
// - Modularizar completamente o código em funções especializadas.
// - Implementar um sistema de missões para um jogador.
// - Criar uma função para verificar se a missão foi cumprida.
// - Utilizar passagem por referência (ponteiros) para modificar dados e
//   passagem por valor/referência constante (const) para apenas ler.
// - Foco em: Design de software, modularização, const correctness, lógica.
// ============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

// --- Constantes Globais ---
#define MAX_TERRITORIOS 6
#define MAX_NOME 30
#define MAX_COR 20
#define MAX_MISSOES 3

// --- Estrutura de Dados ---
typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    int tropas;
    int dono; // 1 = jogador, 0 = inimigo
} Territorio;

// --- Protótipos ---
Territorio* alocarMapa(int tamanho);
void inicializarTerritorios(Territorio* mapa, int tamanho);
void liberarMemoria(Territorio* mapa);

void exibirMenuPrincipal();
void exibirMapa(const Territorio* mapa, int tamanho);
void exibirMissao(int missaoID);

void faseDeAtaque(Territorio* mapa, int tamanho);
void simularAtaque(Territorio* origem, Territorio* destino);

int sortearMissao();
int verificarVitoria(const Territorio* mapa, int missaoID);
void limparBufferEntrada();

// ============================================================================
// MAIN
// ============================================================================
int main() {
    setlocale(LC_ALL, "");
    srand(time(NULL));

    Territorio* mapa = alocarMapa(MAX_TERRITORIOS);
    if (!mapa) return 1;

    inicializarTerritorios(mapa, MAX_TERRITORIOS);

    int missaoID = sortearMissao();
    int opcao;
    int jogoAtivo = 1;

    do {
        exibirMapa(mapa, MAX_TERRITORIOS);
        exibirMissao(missaoID);
        exibirMenuPrincipal();

        printf("Escolha uma opção: ");
        if (scanf("%d", &opcao) != 1) {
        limparBufferEntrada();  // limpa lixo se digitou letra etc.
        printf("Entrada inválida!\n");
        continue;
        }

        limparBufferEntrada();  

        switch (opcao) {
            case 1:
                faseDeAtaque(mapa, MAX_TERRITORIOS);
                break;

            case 2:
                if (verificarVitoria(mapa, missaoID)) {
                    printf("\n🎉 PARABÉNS! Missão concluída!\n");
                    jogoAtivo = 0;
                } else {
                    printf("\nMissão ainda não concluída.\n");
                }
                break;

            case 0:
                printf("\nSaindo...\n");
                jogoAtivo = 0;
                break;

            default:
                printf("Opção inválida!\n");
                break;
        }

        printf("\nPressione ENTER para continuar...");
        getchar(); 

    } while (jogoAtivo);

    liberarMemoria(mapa);
    return 0;
}

// ============================================================================
// alocarMapa():
// Aloca dinamicamente o mapa com calloc.
// ============================================================================
Territorio* alocarMapa(int tamanho) {
    Territorio* mapa = (Territorio*) calloc(tamanho, sizeof(Territorio));
    if (!mapa)
        printf("Erro ao alocar memória!\n");
    return mapa;
}

// ============================================================================
// inicializarTerritorios():
// Preenche mapa com nomes, tropas, cores e donos.
// ============================================================================
void inicializarTerritorios(Territorio* mapa, int tamanho) {
    const char* nomes[] = {"Europa", "Ásia", "África", "América", "Oceania", "Antártica"};
    const char* cores[] = {"Vermelho", "Azul", "Verde", "Amarelo", "Roxo", "Laranja"};

    for (int i = 0; i < tamanho; i++) {
        strncpy(mapa[i].nome, nomes[i], MAX_NOME - 1);
        strncpy(mapa[i].cor, cores[i], MAX_COR - 1);

        mapa[i].tropas = rand() % 5 + 1; // 1 a 5 tropas
        mapa[i].dono = (i < 3 ? 1 : 0);  // 3 territórios do jogador, 3 inimigos
    }
}

// ============================================================================
// liberarMemoria()
// ============================================================================
void liberarMemoria(Territorio* mapa) {
    free(mapa);
}

// ============================================================================
// exibirMenuPrincipal():
// ============================================================================
void exibirMenuPrincipal() {
    printf("\n===== MENU =====\n");
    printf("1 - Atacar\n");
    printf("2 - Verificar missão\n");
    printf("0 - Sair\n");
}

// ============================================================================
// exibirMapa():
// ============================================================================
void exibirMapa(const Territorio* mapa, int tamanho) {
    printf("\n===== MAPA =====\n");
    for (int i = 0; i < tamanho; i++) {
        printf("[%d] %-10s | Tropas: %d | Dono: %s | Cor: %s\n",
               i,
               mapa[i].nome,
               mapa[i].tropas,
               mapa[i].dono == 1 ? "Jogador" : "Inimigo",
               mapa[i].cor);
    }
}

// ============================================================================
// exibirMissao():
// ============================================================================
void exibirMissao(int missaoID) {
    printf("\n===== MISSÃO =====\n");

    switch (missaoID) {
        case 0:
            printf("Missão: Conquistar 4 territórios.\n");
            break;
        case 1:
            printf("Missão: Ter ao menos 20 tropas no total.\n");
            break;
        case 2:
            printf("Missão: Conquistar todos os territórios inimigos.\n");
            break;
    }
}

// ============================================================================
// faseDeAtaque():
// ============================================================================
void faseDeAtaque(Territorio* mapa, int tamanho) {
    int origem, destino;

    printf("\nEscolha território de origem (seu): ");
    scanf("%d", &origem);
    limparBufferEntrada();

    if (origem < 0 || origem >= tamanho || mapa[origem].dono != 1) {
        printf("Origem inválida!\n");
        return;
    }

    printf("Escolha território inimigo para atacar: ");
    scanf("%d", &destino);
    limparBufferEntrada();

    if (destino < 0 || destino >= tamanho || mapa[destino].dono != 0) {
        printf("Destino inválido!\n");
        return;
    }

    simularAtaque(&mapa[origem], &mapa[destino]);
}

// ============================================================================
// simularAtaque():
// ============================================================================
void simularAtaque(Territorio* origem, Territorio* destino) {
    if (origem->tropas < 2) {
        printf("Você precisa de ao menos 2 tropas para atacar.\n");
        return;
    }

    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("\nDado atacante: %d\n", dadoAtacante);
    printf("Dado defensor: %d\n", dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("Vitória! Tropas inimigas reduzidas.\n");
        destino->tropas--;

        if (destino->tropas <= 0) {
            printf("Você conquistou o território!\n");
            destino->dono = 1;
            destino->tropas = 1;
            origem->tropas -= 1;
        }

    } else {
        printf("Ataque falhou! Você perdeu 1 tropa.\n");
        origem->tropas--;
    }
}

// ============================================================================
// sortearMissao():
// ============================================================================
int sortearMissao() {
    return rand() % MAX_MISSOES;
}

// ============================================================================
// verificarVitoria():
// ============================================================================
int verificarVitoria(const Territorio* mapa, int missaoID) {
    int conquistados = 0;
    int tropasTotais = 0;

    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        if (mapa[i].dono == 1)
            conquistados++;
        tropasTotais += mapa[i].tropas;
    }

    switch (missaoID) {
        case 0:
            return conquistados >= 4;
        case 1:
            return tropasTotais >= 20;
        case 2:
            return conquistados == MAX_TERRITORIOS;
    }
    return 0;
}

// ============================================================================
// limparBufferEntrada():
// ============================================================================
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}
