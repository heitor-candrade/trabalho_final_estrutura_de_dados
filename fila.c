/* fila.c - Fila circular em vetor estatico */
#include "fila.h"

void fila_inicializar(Fila *f) {
    f->inicio = 0;
    f->tamanho = 0;
}

int fila_vazia(const Fila *f) {
    return f->tamanho == 0;
}

int fila_inserir(Fila *f, int valor) {
    if (f->tamanho == CAP_FILA)
        return 0;
    f->itens[(f->inicio + f->tamanho) % CAP_FILA] = valor;
    f->tamanho++;
    return 1;
}

int fila_remover(Fila *f) {
    int valor = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % CAP_FILA;
    f->tamanho--;
    return valor;
}
