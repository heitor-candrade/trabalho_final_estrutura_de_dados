/* grafo.c - Grafo, BFS (ALCANCE), DFS (REGIOES) e Dijkstra (ROTA) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"
#include "fila.h"

#define INFINITO 1000000000

/* ------------------------------------------------------------------ */
/* Funcoes auxiliares                                                  */
/* ------------------------------------------------------------------ */

static void erro_nao_encontrada(const char *nome) {
    printf("ERRO: cidade %s nao encontrada\n", nome);
}

/* Ordena um vetor de indices de vertice pelo nome da cidade
 * (insertion sort: n <= 50, entao O(n^2) e suficiente). */
static void ordenar_por_nome(const Grafo *g, int *idx, int n) {
    int i, j, chave;
    for (i = 1; i < n; i++) {
        chave = idx[i];
        j = i - 1;
        while (j >= 0 && strcmp(g->vertices[idx[j]].nome,
                                g->vertices[chave].nome) > 0) {
            idx[j + 1] = idx[j];
            j--;
        }
        idx[j + 1] = chave;
    }
}

/* Imprime os nomes de idx[0..n-1] separados por espaco */
static void imprimir_nomes(const Grafo *g, const int *idx, int n) {
    int i;
    for (i = 0; i < n; i++)
        printf("%s%s", i > 0 ? " " : "", g->vertices[idx[i]].nome);
    printf("\n");
}

/* Insere a aresta u -> v no inicio da lista de u */
static int inserir_aresta(Grafo *g, int u, int v, int km) {
    Aresta *a = (Aresta *)malloc(sizeof(Aresta));
    if (a == NULL)
        return 0;
    a->destino = v;
    a->km = km;
    a->prox = g->vertices[u].adj;
    g->vertices[u].adj = a;
    return 1;
}

/* ------------------------------------------------------------------ */
/* Criacao e liberacao                                                 */
/* ------------------------------------------------------------------ */

void grafo_inicializar(Grafo *g) {
    g->n = 0;
    hash_inicializar(&g->tabela);
}

void grafo_liberar(Grafo *g) {
    int i;
    for (i = 0; i < g->n; i++) {
        Aresta *a = g->vertices[i].adj;
        while (a != NULL) {
            Aresta *prox = a->prox;
            free(a);
            a = prox;
        }
        g->vertices[i].adj = NULL;
    }
    g->n = 0;
    hash_liberar(&g->tabela);
}

/* ------------------------------------------------------------------ */
/* CIDADE e ESTRADA                                                    */
/* ------------------------------------------------------------------ */

void cmd_cidade(Grafo *g, const char *nome) {
    int r;
    if (hash_buscar(&g->tabela, nome) != -1) {
        printf("ERRO: cidade %s ja cadastrada\n", nome);
        return;
    }
    if (g->n == MAX_CIDADES) {
        printf("ERRO: limite de %d cidades atingido\n", MAX_CIDADES);
        return;
    }
    r = hash_inserir(&g->tabela, nome, g->n);
    if (r != HASH_OK) {
        printf("ERRO: memoria insuficiente\n");
        return;
    }
    strncpy(g->vertices[g->n].nome, nome, MAX_NOME - 1);
    g->vertices[g->n].nome[MAX_NOME - 1] = '\0';
    g->vertices[g->n].adj = NULL;
    g->n++;
}

void cmd_estrada(Grafo *g, const char *a, const char *b, int km) {
    int u = hash_buscar(&g->tabela, a);
    int v = hash_buscar(&g->tabela, b);
    const Aresta *e;

    if (u == -1) { erro_nao_encontrada(a); return; }
    if (v == -1) { erro_nao_encontrada(b); return; }
    if (u == v) {
        printf("ERRO: estrada de %s para ela mesma\n", a);
        return;
    }
    if (km <= 0) {
        printf("ERRO: distancia invalida\n");
        return;
    }
    for (e = g->vertices[u].adj; e != NULL; e = e->prox)
        if (e->destino == v) {
            printf("ERRO: estrada %s %s ja cadastrada\n", a, b);
            return;
        }

    /* Mao dupla: a aresta entra nas duas listas */
    if (!inserir_aresta(g, u, v, km) || !inserir_aresta(g, v, u, km))
        printf("ERRO: memoria insuficiente\n");
}

/* ------------------------------------------------------------------ */
/* HASH e VIZINHOS                                                     */
/* ------------------------------------------------------------------ */

void cmd_hash(const Grafo *g, const char *nome) {
    if (hash_buscar(&g->tabela, nome) == -1) {
        erro_nao_encontrada(nome);
        return;
    }
    printf("%s -> posicao %d\n", nome, hash_posicao(nome));
}

void cmd_vizinhos(const Grafo *g, const char *nome) {
    int u = hash_buscar(&g->tabela, nome);
    int idx[MAX_CIDADES], km[MAX_CIDADES];
    int n = 0, i;
    const Aresta *a;

    if (u == -1) { erro_nao_encontrada(nome); return; }

    for (a = g->vertices[u].adj; a != NULL; a = a->prox) {
        idx[n++] = a->destino;
        km[a->destino] = a->km; /* km indexado pelo vertice vizinho */
    }
    ordenar_por_nome(g, idx, n);
    for (i = 0; i < n; i++)
        printf("%s %d\n", g->vertices[idx[i]].nome, km[idx[i]]);
}

/* ------------------------------------------------------------------ */
/* ROTA - Dijkstra simples O(V^2), sem heap                            */
/* ------------------------------------------------------------------ */

void cmd_rota(const Grafo *g, const char *origem, const char *destino) {
    int o = hash_buscar(&g->tabela, origem);
    int d = hash_buscar(&g->tabela, destino);
    int dist[MAX_CIDADES], anterior[MAX_CIDADES], fechado[MAX_CIDADES];
    int caminho[MAX_CIDADES];
    int i, k, u, tam;
    const Aresta *a;

    if (o == -1) { erro_nao_encontrada(origem); return; }
    if (d == -1) { erro_nao_encontrada(destino); return; }

    for (i = 0; i < g->n; i++) {
        dist[i] = INFINITO;
        anterior[i] = -1;
        fechado[i] = 0;
    }
    dist[o] = 0;

    for (k = 0; k < g->n; k++) {
        /* 1) escolhe o vertice aberto de menor distancia (varredura) */
        u = -1;
        for (i = 0; i < g->n; i++)
            if (!fechado[i] && dist[i] < INFINITO &&
                (u == -1 || dist[i] < dist[u]))
                u = i;
        if (u == -1 || u == d)
            break; /* nada mais alcancavel, ou destino ja resolvido */
        fechado[u] = 1;

        /* 2) relaxa as arestas que saem de u */
        for (a = g->vertices[u].adj; a != NULL; a = a->prox)
            if (!fechado[a->destino] && dist[u] + a->km < dist[a->destino]) {
                dist[a->destino] = dist[u] + a->km;
                anterior[a->destino] = u;
            }
    }

    if (dist[d] == INFINITO) {
        printf("SEM ROTA\n");
        return;
    }

    /* 3) reconstroi o trajeto de tras para frente com anterior[] */
    tam = 0;
    for (u = d; u != -1; u = anterior[u])
        caminho[tam++] = u;
    for (i = tam - 1; i >= 0; i--)
        printf("%s%s", g->vertices[caminho[i]].nome, i > 0 ? " -> " : "");
    printf(" (%d km)\n", dist[d]);
}

/* ------------------------------------------------------------------ */
/* ALCANCE - BFS com fila propria                                      */
/* ------------------------------------------------------------------ */

void cmd_alcance(const Grafo *g, const char *nome) {
    int o = hash_buscar(&g->tabela, nome);
    int visitado[MAX_CIDADES] = {0};
    int alcancadas[MAX_CIDADES];
    int n = 0, u;
    const Aresta *a;
    Fila f;

    if (o == -1) { erro_nao_encontrada(nome); return; }

    fila_inicializar(&f);
    visitado[o] = 1;
    fila_inserir(&f, o);

    while (!fila_vazia(&f)) {
        u = fila_remover(&f);
        if (u != o)
            alcancadas[n++] = u; /* a origem nao entra na resposta */
        for (a = g->vertices[u].adj; a != NULL; a = a->prox)
            if (!visitado[a->destino]) {
                visitado[a->destino] = 1;
                fila_inserir(&f, a->destino);
            }
    }

    ordenar_por_nome(g, alcancadas, n);
    imprimir_nomes(g, alcancadas, n);
}

/* ------------------------------------------------------------------ */
/* REGIOES - DFS recursiva                                             */
/* ------------------------------------------------------------------ */

/* Marca com o numero 'regiao' todos os vertices alcancaveis a partir de u */
static void dfs(const Grafo *g, int u, int regiao, int *regiao_de) {
    const Aresta *a;
    regiao_de[u] = regiao;
    for (a = g->vertices[u].adj; a != NULL; a = a->prox)
        if (regiao_de[a->destino] == -1)
            dfs(g, a->destino, regiao, regiao_de);
}

void cmd_regioes(const Grafo *g) {
    int ordem[MAX_CIDADES], regiao_de[MAX_CIDADES], membros[MAX_CIDADES];
    int i, r, total = 0, n;

    /* Percorrer as cidades em ordem alfabetica garante que a regiao 1 e
     * a da primeira cidade, a regiao 2 a da proxima ainda nao visitada,
     * e assim por diante (regioes ordenadas pela primeira cidade). */
    for (i = 0; i < g->n; i++) {
        ordem[i] = i;
        regiao_de[i] = -1;
    }
    ordenar_por_nome(g, ordem, g->n);

    for (i = 0; i < g->n; i++)
        if (regiao_de[ordem[i]] == -1)
            dfs(g, ordem[i], total++, regiao_de);

    printf("%d regioes\n", total);
    for (r = 0; r < total; r++) {
        n = 0;
        for (i = 0; i < g->n; i++) /* 'ordem' ja esta alfabetica */
            if (regiao_de[ordem[i]] == r)
                membros[n++] = ordem[i];
        printf("Regiao %d: ", r + 1);
        imprimir_nomes(g, membros, n);
    }
}
