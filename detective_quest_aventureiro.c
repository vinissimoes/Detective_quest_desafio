#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Detective Quest - Nível Aventureiro
 * - Árvore binária fixa representa o mapa da mansão (salas)
 * - Cada sala pode ter uma pista (string)
 * - Ao entrar numa sala, a pista (se houver) é inserida numa BST de pistas
 * - No final (quando o usuário escolher 's'), exibimos as pistas em ordem alfabética
 *
 * Linguagem e comentários no estilo estudante :)
 */

/* -------------------- Estruturas -------------------- */

// Nó da árvore binária que representa uma sala
typedef struct Sala {
    char nome[50];        // nome da sala
    char pista[100];      // pista opcional (string vazia = sem pista)
    int visitada;         // flag pra não inserir a mesma pista mais de uma vez
    struct Sala *esq;     // filho esquerdo
    struct Sala *dir;     // filho direito
} Sala;

// Nó da BST que armazena pistas (strings)
typedef struct PistaNode {
    char *pista;
    struct PistaNode *esq;
    struct PistaNode *dir;
} PistaNode;

/* -------------------- Funções para salas (mapa) -------------------- */

// Cria dinamicamente uma sala com nome e pista.
// Se pista == NULL, coloca string vazia.
Sala* criarSala(const char *nome, const char *pista) {
    Sala *s = (Sala*) malloc(sizeof(Sala));
    if (!s) {
        printf("Erro: sem memória para criar sala.\n");
        exit(1);
    }
    strncpy(s->nome, nome, sizeof(s->nome)-1);
    s->nome[sizeof(s->nome)-1] = '\0';
    if (pista != NULL) {
        strncpy(s->pista, pista, sizeof(s->pista)-1);
        s->pista[sizeof(s->pista)-1] = '\0';
    } else {
        s->pista[0] = '\0';
    }
    s->visitada = 0;
    s->esq = NULL;
    s->dir = NULL;
    return s;
}

/* -------------------- Funções para BST de pistas -------------------- */

// Cria um nó de BST com cópia da string pista
PistaNode* criarPistaNode(const char *p) {
    PistaNode *n = (PistaNode*) malloc(sizeof(PistaNode));
    if (!n) {
        printf("Erro: sem memória para criar nó de pista.\n");
        exit(1);
    }
    size_t len = strlen(p);
    n->pista = (char*) malloc(len + 1);
    if (!n->pista) {
        printf("Erro: sem memória para string de pista.\n");
        exit(1);
    }
    strcpy(n->pista, p);
    n->esq = NULL;
    n->dir = NULL;
    return n;
}

// Insere uma pista na BST (alfabético). Se já existir, não insere (evita duplicata).
PistaNode* inserirPistaRec(PistaNode *root, const char *p) {
    if (root == NULL) {
        return criarPistaNode(p);
    }
    int cmp = strcmp(p, root->pista);
    if (cmp < 0) {
        root->esq = inserirPistaRec(root->esq, p);
    } else if (cmp > 0) {
        root->dir = inserirPistaRec(root->dir, p);
    } else {
        // igual -> já existe, não insere
    }
    return root;
}

// Wrapper para facilitar uso
void inserirPista(PistaNode **rootRef, const char *p) {
    if (p == NULL || p[0] == '\0') return; // nada pra inserir
    *rootRef = inserirPistaRec(*rootRef, p);
}

// Exibe as pistas em ordem (alfabético)
void exibirPistasRec(PistaNode *root) {
    if (root == NULL) return;
    exibirPistasRec(root->esq);
    printf("- %s\n", root->pista);
    exibirPistasRec(root->dir);
}

void exibirPistas(PistaNode *root) {
    if (root == NULL) {
        printf("\nNenhuma pista coletada.\n");
        return;
    }
    printf("\nPistas coletadas (em ordem alfabética):\n");
    exibirPistasRec(root);
}

/* Libera a memória da BST de pistas */
void liberarPistas(PistaNode *root) {
    if (!root) return;
    liberarPistas(root->esq);
    liberarPistas(root->dir);
    free(root->pista);
    free(root);
}

/* -------------------- Exploração interativa -------------------- */

/*
 * explorarSalasComPistas:
 *  - começa na sala passada (normalmente "Hall de Entrada")
 *  - permite e (esquerda), d (direita) ou s (sair)
 *  - ao entrar numa sala que não foi visitada, coleta a pista (se existir)
 *    e insere na BST via inserirPista()
 *  - as salas NÃO são removidas do mapa; o mapa é fixo
 *
 * Observação: não há "voltar" para a sala pai neste simples modelo,
 * porque não mantemos ponteiro para pai (simplificação do exercício).
 */
void explorarSalasComPistas(Sala *inicio, PistaNode **raizPistas) {
    if (inicio == NULL) return;

    Sala *atual = inicio;
    char escolha;

    printf("\nIniciando exploração a partir de: %s\n", atual->nome);

    // verificar e coletar pista da sala inicial (caso não tenha sido coletada)
    if (!atual->visitada && atual->pista[0] != '\0') {
        printf("Você encontrou uma pista aqui: \"%s\"\n", atual->pista);
        inserirPista(raizPistas, atual->pista);
        atual->visitada = 1;
    }

    while (1) {
        printf("\nVocê está em: %s\n", atual->nome);
        printf("Escolha:\n (e) esquerda\n (d) direita\n (s) sair e ver pistas\nOpção: ");
        scanf(" %c", &escolha);

        if (escolha == 's') {
            printf("\nVocê decidiu encerrar a exploração.\n");
            return;
        } else if (escolha == 'e') {
            if (atual->esq != NULL) {
                atual = atual->esq;
                printf("\nIndo para: %s\n", atual->nome);

                if (!atual->visitada && atual->pista[0] != '\0') {
                    printf("Você encontrou uma pista: \"%s\"\n", atual->pista);
                    inserirPista(raizPistas, atual->pista);
                    atual->visitada = 1;
                }
            } else {
                printf("\nNão há caminho à esquerda daqui.\n");
            }
        } else if (escolha == 'd') {
            if (atual->dir != NULL) {
                atual = atual->dir;
                printf("\nIndo para: %s\n", atual->nome);

                if (!atual->visitada && atual->pista[0] != '\0') {
                    printf("Você encontrou uma pista: \"%s\"\n", atual->pista);
                    inserirPista(raizPistas, atual->pista);
                    atual->visitada = 1;
                }
            } else {
                printf("\nNão há caminho à direita daqui.\n");
            }
        } else {
            printf("\nOpção inválida. Use apenas 'e', 'd' ou 's'.\n");
        }
    }
}

/* -------------------- Exemplo de uso / main -------------------- */

int main() {
    // Montando mapa fixo da mansão (árvore binária)
    // Aqui eu coloco algumas salas com pistas (ou sem)
    Sala *hall        = criarSala("Hall de Entrada", "Pegadas sujas perto da janela");
    Sala *salaEstar   = criarSala("Sala de Estar", "Gaveta aberta sem nada");
    Sala *biblioteca  = criarSala("Biblioteca", "Livro com página arrancada");
    Sala *cozinha     = criarSala("Cozinha", "Marca de queimado no fogão");
    Sala *jardim      = criarSala("Jardim", "Pegadas levando ao portão");
    Sala *escritorio  = criarSala("Escritório", "Bilhete rasgado");
    Sala *quarto      = criarSala("Quarto", "Trança de cabelo no tapete");

    // Ligando nós (mapa fixo)
    hall->esq = salaEstar;
    hall->dir = biblioteca;

    salaEstar->esq = cozinha;
    salaEstar->dir = jardim;

    biblioteca->esq = escritorio;
    biblioteca->dir = quarto;

    // BST vazia de pistas
    PistaNode *raizPistas = NULL;

    printf("=== DETECTIVE QUEST – NÍVEL AVENTUREIRO ===\n");
    printf("Explore a mansão e colete pistas. Digite 's' para encerrar e ver as pistas.\n");

    // Inicia a exploração a partir do Hall
    explorarSalasComPistas(hall, &raizPistas);

    // Após sair, mostramos todas as pistas coletadas em ordem alfabética
    exibirPistas(raizPistas);

    // Liberar memória alocada (salas e BST)
    // (Para o exercício não é obrigatório liberar tudo, mas aqui eu limpo a BST)
    liberarPistas(raizPistas);

    free(hall);
    free(salaEstar);
    free(biblioteca);
    free(cozinha);
    free(jardim);
    free(escritorio);
    free(quarto);

    printf("\nFim do programa. Boa investigação!\n");
    return 0;
}
