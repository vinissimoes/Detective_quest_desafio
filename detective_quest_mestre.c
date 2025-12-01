/* detective_quest_mestre.c
 *
 * Nível Mestre - Detective Quest
 *
 * - Árvore binária fixa representa o mapa da mansão (salas)
 * - Cada sala tem uma pista estática (string) — pode ser vazia
 * - Ao entrar numa sala NÃO visitada, a pista (se existir) é inserida
 *   numa BST de pistas coletadas (evitando duplicatas)
 * - Há uma tabela hash (com encadeamento) que associa cada pista a um suspeito
 * - No final, o jogador acusa um suspeito; o programa verifica se há
 *   pelo menos 2 pistas coletadas que apontam para esse suspeito
 *
 * Código escrito em estilo estudante, com comentários explicativos.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 31   // tamanho simples para a tabela hash (primo pequeno)

/* -------- Estruturas ---------- */

/* Nó da árvore binária que representa uma sala */
typedef struct Sala {
    char nome[64];
    char pista[128];    // pista estática associada à sala (pode estar vazia)
    int visitada;       // flag para evitar coletar a mesma pista duas vezes
    struct Sala *esq;
    struct Sala *dir;
} Sala;

/* Nó da BST que armazena pistas coletadas (ordenada por string) */
typedef struct PistaNode {
    char *pista;                // string alocada dinamicamente
    struct PistaNode *esq;
    struct PistaNode *dir;
} PistaNode;

/* Nó para encadeamento na tabela hash: associa pista -> suspeito */
typedef struct HashNode {
    char *pista;           // chave (string)
    char *suspeito;        // valor (string)
    struct HashNode *next;
} HashNode;

/* Tabela hash simples com encadeamento */
typedef struct HashTable {
    HashNode *buckets[HASH_SIZE];
} HashTable;

/* --------- Funções utilitárias --------- */

/* djb2: função hash simples para strings */
unsigned long hash_str(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + (unsigned long)c; /* hash * 33 + c */
    return hash;
}

/* strdup manual (para portabilidade) */
char *strdup_local(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *p = (char*) malloc(n);
    if (!p) {
        printf("Erro: sem memória.\n");
        exit(1);
    }
    memcpy(p, s, n);
    return p;
}

/* ---------Funções para Sala (mapa) ---------- */

/* criarSala: cria dinamicamente uma sala com nome e pista (pista pode ser NULL) */
Sala* criarSala(const char *nome, const char *pista) {
    Sala *s = (Sala*) malloc(sizeof(Sala));
    if (!s) {
        printf("Erro: falha na alocação de sala.\n");
        exit(1);
    }
    strncpy(s->nome, nome, sizeof(s->nome)-1);
    s->nome[sizeof(s->nome)-1] = '\0';
    if (pista && pista[0] != '\0') {
        strncpy(s->pista, pista, sizeof(s->pista)-1);
        s->pista[sizeof(s->pista)-1] = '\0';
    } else {
        s->pista[0] = '\0';
    }
    s->visitada = 0;
    s->esq = s->dir = NULL;
    return s;
}

/* ---------Funções para BST de pistas ---------- */

/* criarPistaNode: cria nó novo da BST com cópia da string */
PistaNode* criarPistaNode(const char *p) {
    if (!p) return NULL;
    PistaNode *n = (PistaNode*) malloc(sizeof(PistaNode));
    if (!n) {
        printf("Erro: sem memória para PistaNode.\n");
        exit(1);
    }
    n->pista = strdup_local(p);
    n->esq = n->dir = NULL;
    return n;
}

/* inserirPistaRec: insere recursivamente, evita duplicatas */
PistaNode* inserirPistaRec(PistaNode *root, const char *p) {
    if (p == NULL || p[0] == '\0') return root; // nada a inserir
    if (root == NULL) return criarPistaNode(p);
    int cmp = strcmp(p, root->pista);
    if (cmp < 0) root->esq = inserirPistaRec(root->esq, p);
    else if (cmp > 0) root->dir = inserirPistaRec(root->dir, p);
    else {
        // já existe -> não inserir duplicata
    }
    return root;
}

/* Wrapper */
void inserirPista(PistaNode **rootRef, const char *p) {
    *rootRef = inserirPistaRec(*rootRef, p);
}

/* exibirPistasRec: em ordem (alfabético) */
void exibirPistasRec(PistaNode *root) {
    if (!root) return;
    exibirPistasRec(root->esq);
    printf(" - %s\n", root->pista);
    exibirPistasRec(root->dir);
}

void exibirPistas(PistaNode *root) {
    if (!root) {
        printf("\nNenhuma pista coletada.\n");
        return;
    }
    printf("\nPistas coletadas (ordem alfabética):\n");
    exibirPistasRec(root);
}

/* liberar BST de pistas */
void liberarPistas(PistaNode *root) {
    if (!root) return;
    liberarPistas(root->esq);
    liberarPistas(root->dir);
    free(root->pista);
    free(root);
}

/* --------- Funções para Hash (pista -> suspeito) ---------- */

/* inicializa a hash table (todos buckets NULL) */
void inicializarHash(HashTable *h) {
    for (int i = 0; i < HASH_SIZE; i++) h->buckets[i] = NULL;
}

/* inserirNaHash: insere uma associação pista -> suspeito (somente no setup) */
void inserirNaHash(HashTable *h, const char *pista, const char *suspeito) {
    if (!pista || pista[0] == '\0') return;
    unsigned long hv = hash_str(pista) % HASH_SIZE;
    HashNode *node = (HashNode*) malloc(sizeof(HashNode));
    if (!node) {
        printf("Erro: sem memória para HashNode.\n");
        exit(1);
    }
    node->pista = strdup_local(pista);
    node->suspeito = strdup_local(suspeito);
    node->next = h->buckets[hv];
    h->buckets[hv] = node;
}

/* encontrarSuspeito: retorna o nome do suspeito associado à pista ou NULL */
const char* encontrarSuspeito(HashTable *h, const char *pista) {
    if (!pista || pista[0] == '\0') return NULL;
    unsigned long hv = hash_str(pista) % HASH_SIZE;
    HashNode *cur = h->buckets[hv];
    while (cur) {
        if (strcmp(cur->pista, pista) == 0) return cur->suspeito;
        cur = cur->next;
    }
    return NULL;
}

/* liberar HashTable */
void liberarHash(HashTable *h) {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode *cur = h->buckets[i];
        while (cur) {
            HashNode *t = cur;
            cur = cur->next;
            free(t->pista);
            free(t->suspeito);
            free(t);
        }
        h->buckets[i] = NULL;
    }
}

/* -------- Exploração interativa ---------- */

/*
 * explorarSalas:
 *  - começa em 'inicio' (normalmente Hall de Entrada)
 *  - navegação: 'e' esquerda, 'd' direita, 's' sair
 *  - ao entrar numa sala NÃO visitada, coleta a pista (se existir)
 *    e insere na BST de pistas
 */
void explorarSalas(Sala *inicio, PistaNode **raizPistas) {
    if (!inicio) return;

    Sala *atual = inicio;
    char escolha;

    // Coleta pista da sala inicial (se houver)
    if (!atual->visitada && atual->pista[0] != '\0') {
        printf("\nVocê encontrou uma pista em %s: \"%s\"\n", atual->nome, atual->pista);
        inserirPista(raizPistas, atual->pista);
        atual->visitada = 1;
    }

    while (1) {
        printf("\nVocê está em: %s\n", atual->nome);
        printf("Escolha: (e) esquerda | (d) direita | (s) sair e julgar\nOpção: ");
        scanf(" %c", &escolha);

        if (escolha == 's') {
            printf("\nEncerrando exploração.\n");
            return;
        } else if (escolha == 'e') {
            if (atual->esq) {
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
            if (atual->dir) {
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

/* ----------- Fase de julgamento ------------ */

/* contar pistas que apontam para o suspeito acusado (percorrendo a BST) */
int contadorPorSuspeitoRec(PistaNode *root, HashTable *h, const char *acusado) {
    if (!root) return 0;
    int cnt = 0;
    cnt += contadorPorSuspeitoRec(root->esq, h, acusado);
    const char *sus = encontrarSuspeito(h, root->pista);
    if (sus && strcmp(sus, acusado) == 0) cnt++;
    cnt += contadorPorSuspeitoRec(root->dir, h, acusado);
    return cnt;
}

/* Wrapper */
int verificarSuspeitoFinal(PistaNode *raizPistas, HashTable *h, const char *acusado) {
    if (!acusado || acusado[0] == '\0') return 0;
    return contadorPorSuspeitoRec(raizPistas, h, acusado);
}

/* -------- main: monta tudo e executa ---------- */

int main() {
    srand((unsigned int) time(NULL));

    /* Montar mapa fixo da mansão (árvore binária) */
    Sala *hall        = criarSala("Hall de Entrada", "Pegadas sujas perto da janela");
    Sala *salaEstar   = criarSala("Sala de Estar", "Gaveta aberta sem nada");
    Sala *biblioteca  = criarSala("Biblioteca", "Livro com página arrancada");
    Sala *cozinha     = criarSala("Cozinha", "Marca de queimado no fogão");
    Sala *jardim      = criarSala("Jardim", "Pegadas levando ao portão");
    Sala *escritorio  = criarSala("Escritório", "Bilhete rasgado");
    Sala *quarto      = criarSala("Quarto", "Trança de cabelo no tapete");
    Sala *sotao       = criarSala("Sótão", "Chave velha escondida");
    Sala *porao       = criarSala("Porão", "Restos de alimento estragado");

    /* Ligando nós (mapa fixo) */
    hall->esq = salaEstar;
    hall->dir = biblioteca;

    salaEstar->esq = cozinha;
    salaEstar->dir = jardim;

    biblioteca->esq = escritorio;
    biblioteca->dir = quarto;

    cozinha->esq = sotao;    // só pra dar mais caminhos
    cozinha->dir = porao;

    /* Inicializa BST de pistas (vazia) e hash de suspeitos */
    PistaNode *raizPistas = NULL;
    HashTable tabela;
    inicializarHash(&tabela);

    /* Preenche a tabela hash com associação pista -> suspeito.
       Essas associações são fixas (não são inseridas pelo usuário). */
    inserirNaHash(&tabela, "Pegadas sujas perto da janela", "Sr. Verde");
    inserirNaHash(&tabela, "Gaveta aberta sem nada", "Sra. Rosa");
    inserirNaHash(&tabela, "Livro com página arrancada", "Prof. Azul");
    inserirNaHash(&tabela, "Marca de queimado no fogão", "Sr. Verde");
    inserirNaHash(&tabela, "Pegadas levando ao portão", "Sr. Amarelo");
    inserirNaHash(&tabela, "Bilhete rasgado", "Sra. Rosa");
    inserirNaHash(&tabela, "Trança de cabelo no tapete", "Sra. Rosa");
    inserirNaHash(&tabela, "Chave velha escondida", "Prof. Azul");
    inserirNaHash(&tabela, "Restos de alimento estragado", "Sr. Amarelo");

    printf("=== DETECTIVE QUEST – NÍVEL MESTRE ===\n");
    printf("Explore a mansão, colete pistas e depois acuse um suspeito.\n");

    /* Exploração interativa */
    explorarSalas(hall, &raizPistas);

    /* Após encerrar exploração, listar pistas coletadas */
    exibirPistas(raizPistas);

    /* Fase de acusação */
    char acusado[64];
    printf("\nAgora escolha um suspeito para acusar (digite o nome exato):\n");
    printf("Opções conhecidas: Sr. Verde | Sra. Rosa | Prof. Azul | Sr. Amarelo\n");
    printf("Nome do acusado: ");
    // consumir newline sobrando no buffer se houver
    fgets(acusado, sizeof(acusado), stdin);
    if (acusado[0] == '\n') fgets(acusado, sizeof(acusado), stdin);
    // remover newline final
    size_t L = strlen(acusado);
    if (L > 0 && acusado[L-1] == '\n') acusado[L-1] = '\0';

    int cont = verificarSuspeitoFinal(raizPistas, &tabela, acusado);
    printf("\nPistas coletadas que apontam para %s: %d\n", acusado, cont);
    if (cont >= 2) {
        printf("\nResultado: Você tinha evidências suficientes. %s é, muito provavelmente, o culpado.\n", acusado);
    } else {
        printf("\nResultado: Não há pistas suficientes para acusar %s. Continue investigando!\n", acusado);
    }

    /* Limpeza de memória (BST, hash e salas) */
    liberarPistas(raizPistas);
    liberarHash(&tabela);

    free(hall); free(salaEstar); free(biblioteca); free(cozinha); free(jardim);
    free(escritorio); free(quarto); free(sotao); free(porao);

    printf("\nFim do jogo. Obrigada pela investigação!\n");
    return 0;
}
