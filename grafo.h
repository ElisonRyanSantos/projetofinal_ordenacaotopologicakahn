#ifndef GRAFO_H
#define GRAFO_H

typedef struct grafo Grafo;

Grafo *grafo_criar(int n);
void   grafo_adicionar_aresta(Grafo *g, int u, int v);  /* u vem antes de v */
int    grafo_num_vertices(const Grafo *g);
void   grafo_destruir(Grafo *g);

/* Algoritmo de Kahn: preenche ordem[0..n-1].
   Retorna 1 se a ordenação é completa, 0 se existe ciclo. */
int    grafo_kahn(const Grafo *g, int *ordem);

#endif