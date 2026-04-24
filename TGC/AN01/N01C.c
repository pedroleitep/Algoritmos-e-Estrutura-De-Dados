#include <stdio.h>
#include <stdlib.h>

/*
 Estrutura para representar um nó da lista
 Cada nó representa uma aresta: vertice -> destino
*/
typedef struct Node {
    int vertice;
    struct Node* prox;
} Node;

/*
 Estrutura do grafo
 n = numero de vertices
 adj = vetor de listas (lista de adjacencia)
*/
typedef struct {
    int n;
    Node** adj;
} Grafo;

/* Cria um novo nó */
Node* criarNo(int v) {
    Node* novo = (Node*) malloc(sizeof(Node));
    if (novo == NULL) {
        printf("Erro de memoria!\n");
        exit(1);
    }

    novo->vertice = v;
    novo->prox = NULL;
    return novo;
}

/* Cria o grafo com n vertices */
Grafo* criarGrafo(int n) {

    Grafo* g = (Grafo*) malloc(sizeof(Grafo));

    g->n = n;

    /* Vetor de ponteiros para listas */
    g->adj = (Node**) malloc((n + 1) * sizeof(Node*));

    for (int i = 1; i <= n; i++) {
        g->adj[i] = NULL;
    }

    return g;
}

/* Insere aresta u -> v */
void inserirAresta(Grafo* g, int u, int v) {

    Node* novo = criarNo(v);

    /* Insere no inicio da lista */
    novo->prox = g->adj[u];
    g->adj[u] = novo;
}

/* Libera memoria */
void liberarGrafo(Grafo* g) {

    for (int i = 1; i <= g->n; i++) {

        Node* atual = g->adj[i];

        while (atual != NULL) {
            Node* temp = atual;
            atual = atual->prox;
            free(temp);
        }
    }

    free(g->adj);
    free(g);
}

/* Conta grau de saida */
int grauSaida(Grafo* g, int v) {

    int cont = 0;
    Node* atual = g->adj[v];

    while (atual != NULL) {
        cont++;
        atual = atual->prox;
    }

    return cont;
}

/* Conta grau de entrada */
int grauEntrada(Grafo* g, int v) {

    int cont = 0;

    for (int i = 1; i <= g->n; i++) {

        Node* atual = g->adj[i];

        while (atual != NULL) {

            if (atual->vertice == v) {
                cont++;
            }

            atual = atual->prox;
        }
    }

    return cont;
}

/* Mostra sucessores */
void mostrarSucessores(Grafo* g, int v) {

    printf("Sucessores: { ");

    Node* atual = g->adj[v];

    while (atual != NULL) {
        printf("%d ", atual->vertice);
        atual = atual->prox;
    }

    printf("}\n");
}

/* Mostra predecessores */
void mostrarPredecessores(Grafo* g, int v) {

    printf("Predecessores: { ");

    for (int i = 1; i <= g->n; i++) {

        Node* atual = g->adj[i];

        while (atual != NULL) {

            if (atual->vertice == v) {
                printf("%d ", i);
            }

            atual = atual->prox;
        }
    }

    printf("}\n");
}

/* Programa principal */
int main() {

    char nomeArquivo[100];
    int vertice;

    printf("Nome do arquivo: ");
    scanf("%s", nomeArquivo);

    printf("Numero do vertice: ");
    scanf("%d", &vertice);

    FILE* arq = fopen(nomeArquivo, "r");

    if (arq == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }

    int n, m;

    fscanf(arq, "%d %d", &n, &m);

    if (vertice < 1 || vertice > n) {
        printf("Vertice invalido! (1 a %d)\n", n);
        fclose(arq);
        return 1;
    }

    Grafo* g = criarGrafo(n);

    int u, v;

    /* Le arestas */
    for (int i = 0; i < m; i++) {

        fscanf(arq, "%d %d", &u, &v);

        inserirAresta(g, u, v);
    }

    fclose(arq);

    printf("\n=== Informacoes do Vertice %d ===\n", vertice);

    printf("Grau de saida: %d\n", grauSaida(g, vertice));
    printf("Grau de entrada: %d\n", grauEntrada(g, vertice));

    mostrarSucessores(g, vertice);
    mostrarPredecessores(g, vertice);

    liberarGrafo(g);

    return 0;
}