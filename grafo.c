#include <stdlib.h>
#include "grafo.h"
#include "fila.h"

typedef struct no {
    int destino;
    struct no *prox;
} No;

struct grafo {
    int n;
    No **inicio;   /* inicio[u] = primeiro vizinho de u */
    No **fim;      /* fim[u]    = último vizinho de u */
};

Grafo *grafo_criar(int n) {
    Grafo *g = malloc(sizeof(Grafo));
    g->n = n;
    g->inicio = calloc(n, sizeof(No *));
    g->fim = calloc(n, sizeof(No *));
    return g;
}

void grafo_adicionar_aresta(Grafo *g, int u, int v) {
    No *novo = malloc(sizeof(No));
    novo->destino = v;
    novo->prox = NULL;

    if (g->inicio[u] == NULL)
        g->inicio[u] = novo;        /* lista vazia: é o primeiro */
    else
        g->fim[u]->prox = novo;     /* senão, liga depois do último */
    g->fim[u] = novo;
}

int grafo_num_vertices(const Grafo *g) {
    return g->n;
}

void grafo_destruir(Grafo *g) {
    for (int u = 0; u < g->n; u++) {
        No *atual = g->inicio[u];
        while (atual != NULL) {
            No *proximo = atual->prox;
            free(atual);
            atual = proximo;
        }
    }
    free(g->inicio);
    free(g->fim);
    free(g);
}

int grafo_kahn(const Grafo *g, int *ordem) {
    int n = g->n;
    int *grau = calloc(n, sizeof(int));   /* grau de entrada de cada tarefa */

    /* Passo 1: calcular o grau de entrada */
    for (int u = 0; u < n; u++)
        for (No *p = g->inicio[u]; p != NULL; p = p->prox)
            grau[p->destino]++;

    /* Passo 2: colocar na fila quem tem grau 0 (em ordem crescente) */
    Fila *f = fila_criar(n);
    for (int v = 0; v < n; v++)
        if (grau[v] == 0)
            fila_enfileirar(f, v);

    /* Passo 3: processar a fila */
    int cont = 0;   /* quantas tarefas já entraram na ordem */
    while (!fila_vazia(f)) {
        int u = fila_desenfileirar(f);
        ordem[cont] = u;
        cont++;

        for (No *p = g->inicio[u]; p != NULL; p = p->prox) {
            grau[p->destino]--;
            if (grau[p->destino] == 0)
                fila_enfileirar(f, p->destino);
        }
    }

    free(grau);
    fila_destruir(f);

    /* Passo 4: se entraram todas, não há ciclo */
    return cont == n;
}