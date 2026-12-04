/* fila.h - Fila circular de inteiros (usada pela BFS do comando ALCANCE) */
#ifndef FILA_H
#define FILA_H

#define CAP_FILA 50 /* cada vertice entra na fila no maximo uma vez */

typedef struct {
    int itens[CAP_FILA];
    int inicio;   /* posicao do proximo a sair  */
    int tamanho;  /* quantidade de elementos    */
} Fila;

void fila_inicializar(Fila *f);
int  fila_vazia(const Fila *f);
int  fila_inserir(Fila *f, int valor); /* 1 = ok, 0 = cheia */
int  fila_remover(Fila *f);            /* chamar so se nao estiver vazia */

#endif
