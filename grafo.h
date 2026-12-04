/* grafo.h - Grafo nao direcionado e ponderado (lista de adjacencia)
 *
 * Os vertices ficam num vetor estatico de ate 50 posicoes. Cada vertice
 * guarda o nome da cidade e o inicio da sua lista de arestas.
 * A tabela hash faz parte do grafo e traduz nome -> indice do vertice.
 */
#ifndef GRAFO_H
#define GRAFO_H

#include "hash.h"

#define MAX_CIDADES 50

/* Uma estrada vista a partir de um vertice */
typedef struct Aresta {
    int destino;            /* indice da cidade vizinha */
    int km;                 /* distancia da estrada     */
    struct Aresta *prox;    /* proxima aresta da lista  */
} Aresta;

typedef struct {
    char nome[MAX_NOME];
    Aresta *adj;            /* lista de adjacencia */
} Vertice;

typedef struct {
    Vertice vertices[MAX_CIDADES];
    int n;                  /* cidades cadastradas */
    TabelaHash tabela;      /* nome -> indice      */
} Grafo;

void grafo_inicializar(Grafo *g);
void grafo_liberar(Grafo *g);

/* Comandos. Todos imprimem o proprio resultado ou mensagem de erro. */
void cmd_cidade(Grafo *g, const char *nome);
void cmd_estrada(Grafo *g, const char *a, const char *b, int km);
void cmd_hash(const Grafo *g, const char *nome);
void cmd_vizinhos(const Grafo *g, const char *nome);
void cmd_rota(const Grafo *g, const char *origem, const char *destino);
void cmd_alcance(const Grafo *g, const char *nome);
void cmd_regioes(const Grafo *g);

#endif
