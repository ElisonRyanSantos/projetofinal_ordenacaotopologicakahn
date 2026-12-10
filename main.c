#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"

int main(int argc, char *argv[]) {
    FILE *entrada = stdin;
    if (argc > 1) {
        entrada = fopen(argv[1], "r");
        if (entrada == NULL) {
            printf("Erro: nao foi possível abrir o arquivo %s\n", argv[1]);
            return 1;
        }
    }

    int n, m;
    if (fscanf(entrada, "%d %d", &n, &m) != 2 || n <= 0 || m < 0) {
        printf("Erro: a primeira linha deve ser \"n m\".\n");
        return 1;
    }

    Grafo *g = grafo_criar(n);

    for (int i = 0; i < m; i++) {
        int u, v;
        if (fscanf(entrada, "%d %d", &u, &v) != 2 ||
            u < 0 || u >= n || v < 0 || v >= n) {
            printf("Erro: dependencia invalida na linha %d.\n", i + 2);
            grafo_destruir(g);
            return 1;
        }
        grafo_adicionar_aresta(g, u, v);
    }

    if (entrada != stdin)
        fclose(entrada);

    int *ordem = malloc(n * sizeof(int));

    if (grafo_kahn(g, ordem)) {
        printf("Ordenacao topologica:");
        for (int i = 0; i < n; i++)
            printf(" %d", ordem[i]);
        printf("\n");
    } else {
        printf("Existe ciclo: nao ha ordenacao topologica.\n");
    }

    free(ordem);
    grafo_destruir(g);
    return 0;
}