/* hash.c - Implementacao da tabela hash com encadeamento separado */
#include <stdlib.h>
#include <string.h>
#include "hash.h"

/* Funcao djb2, exatamente como no enunciado */
unsigned int djb2(const char *s) {
    unsigned int h = 5381;
    while (*s)
        h = h * 33 + (unsigned char)*s++;
    return h;
}

int hash_posicao(const char *nome) {
    return (int)(djb2(nome) % TAM_HASH);
}

void hash_inicializar(TabelaHash *t) {
    int i;
    for (i = 0; i < TAM_HASH; i++)
        t->posicoes[i] = NULL;
}

/* Insere (nome -> indice). O novo no entra no inicio da lista: O(1)
 * depois de conferir que o nome ainda nao existe na mesma posicao. */
int hash_inserir(TabelaHash *t, const char *nome, int indice) {
    int pos = hash_posicao(nome);
    NoHash *no;

    for (no = t->posicoes[pos]; no != NULL; no = no->prox)
        if (strcmp(no->nome, nome) == 0)
            return HASH_DUPLICADO;

    no = (NoHash *)malloc(sizeof(NoHash));
    if (no == NULL)
        return HASH_SEM_MEMORIA;

    strncpy(no->nome, nome, MAX_NOME - 1);
    no->nome[MAX_NOME - 1] = '\0';
    no->indice = indice;
    no->prox = t->posicoes[pos];
    t->posicoes[pos] = no;
    return HASH_OK;
}

/* Busca: calcula a posicao e percorre so a lista daquela posicao. */
int hash_buscar(const TabelaHash *t, const char *nome) {
    const NoHash *no;
    for (no = t->posicoes[hash_posicao(nome)]; no != NULL; no = no->prox)
        if (strcmp(no->nome, nome) == 0)
            return no->indice;
    return -1;
}

void hash_liberar(TabelaHash *t) {
    int i;
    for (i = 0; i < TAM_HASH; i++) {
        NoHash *no = t->posicoes[i];
        while (no != NULL) {
            NoHash *prox = no->prox;
            free(no);
            no = prox;
        }
        t->posicoes[i] = NULL;
    }
}
