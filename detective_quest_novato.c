#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura básica de uma sala da mansão
typedef struct Sala {
    char nome[50];           // nome da sala (ex: Cozinha, Jardim...)
    struct Sala *esq;        // caminho da esquerda
    struct Sala *dir;        // caminho da direita
} Sala;

/* ------------------------------------------------------------------
   Função: criarSala()
   Objetivo: criar dinamicamente uma sala nova com o nome passado.
   Cada sala tem ponteiros para esquerda e direita, que começam nulos.
------------------------------------------------------------------ */
Sala* criarSala(const char *nome) {
    Sala *nova = (Sala*) malloc(sizeof(Sala));
    if (nova == NULL) {
        printf("Erro ao alocar sala.\n");
        exit(1);
    }
    strcpy(nova->nome, nome);
    nova->esq = NULL;
    nova->dir = NULL;
    return nova;
}

/* ------------------------------------------------------------------
   Função: explorarSalas()
   Objetivo: começar no Hall de entrada e deixar o jogador escolher
             se quer ir para a esquerda (e) ou direita (d).
             A exploração termina quando o jogador chega num nó-folha
             (ou seja, uma sala sem caminhos).
------------------------------------------------------------------ */
void explorarSalas(Sala *atual) {
    char escolha;

    printf("\n> Você chegou na sala: %s\n", atual->nome);

    // Enquanto a sala tiver caminhos, o jogador pode escolher
    while (1) {
        printf("\nEscolha seu caminho:\n");
        printf(" (e) Ir para a esquerda\n");
        printf(" (d) Ir para a direita\n");
        printf(" (s) Sair da exploração\n");
        printf("Opção: ");
        scanf(" %c", &escolha);

        if (escolha == 's') {
            printf("\nExploração encerrada.\n");
            return;
        }

        if (escolha == 'e') {
            if (atual->esq != NULL) {
                atual = atual->esq;
                printf("\n> Você entrou em: %s\n", atual->nome);
            } else {
                printf("\nNão existe caminho à esquerda. Fim da exploração!\n");
                return;
            }
        }
        else if (escolha == 'd') {
            if (atual->dir != NULL) {
                atual = atual->dir;
                printf("\n> Você entrou em: %s\n", atual->nome);
            } else {
                printf("\nNão existe caminho à direita. Fim da exploração!\n");
                return;
            }
        }
        else {
            printf("Opção inválida. Use apenas e, d ou s.\n");
        }
    }
}

/* ------------------------------------------------------------------
   Função: main()
   Objetivo: montar o mapa fixo da mansão (a árvore binária)
             e iniciar a exploração pelo Hall de entrada.
------------------------------------------------------------------ */
int main() {

    // Criando as salas (nós da árvore)
    Sala *hall       = criarSala("Hall de Entrada");
    Sala *salaEstar  = criarSala("Sala de Estar");
    Sala *biblioteca = criarSala("Biblioteca");
    Sala *cozinha    = criarSala("Cozinha");
    Sala *jardim     = criarSala("Jardim");

    // Ligando as salas (montando a árvore fixa)
    hall->esq = salaEstar;
    hall->dir = biblioteca;

    salaEstar->esq = cozinha;
    salaEstar->dir = jardim;

    // Biblioteca é nó-folha (sem caminhos)
    // Cozinha e Jardim também são folhas

    printf("=== DETECTIVE QUEST – NIVEL NOVATO ===\n");
    printf("Você começará sua exploração pela mansão!\n");

    explorarSalas(hall);

    printf("\nObrigado por jogar!\n");

    // Liberação de memória (opcional no nível novato)
    free(hall);
    free(salaEstar);
    free(biblioteca);
    free(cozinha);
    free(jardim);

    return 0;
}
