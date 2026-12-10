#ifndef FILA_H
#define FILA_H

typedef struct fila Fila;

Fila *fila_criar(int capacidade);
void  fila_enfileirar(Fila *f, int x);
int   fila_desenfileirar(Fila *f);
int   fila_vazia(const Fila *f);
void  fila_destruir(Fila *f);

#endif