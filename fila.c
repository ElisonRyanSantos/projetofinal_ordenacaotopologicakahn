#include <stdlib.h>
#include "fila.h"

struct fila {
    int *dados;   
    int inicio;   
    int fim;      
};

Fila *fila_criar(int capacidade) {
    Fila *f = malloc(sizeof(Fila));
    f->dados = malloc(capacidade * sizeof(int));
    f->inicio = 0;
    f->fim = 0;
    return f;
}

void fila_enfileirar(Fila *f, int x) {
    f->dados[f->fim] = x;
    f->fim++;
}

int fila_desenfileirar(Fila *f) {
    int x = f->dados[f->inicio];
    f->inicio++;
    return x;
}

int fila_vazia(const Fila *f) {
    return f->inicio == f->fim;
}

void fila_destruir(Fila *f) {
    free(f->dados);
    free(f);
}
