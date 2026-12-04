/* hash.h - Tabela hash (nome da cidade -> indice do vertice)
 *
 * Regras fixas do projeto:
 *   - 53 posicoes, sem rehash
 *   - colisoes tratadas por encadeamento separado
 *   - funcao djb2, posicao = djb2(nome) % 53
 */
#ifndef HASH_H
#define HASH_H

#define TAM_HASH 53
#define MAX_NOME 51 /* 50 caracteres + '\0' */

/* No da lista encadeada de cada posicao da tabela */
typedef struct NoHash {
    char nome[MAX_NOME];   /* chave: nome da cidade             */
    int indice;            /* valor: indice do vertice no grafo */
    struct NoHash *prox;   /* proximo no da mesma posicao       */
} NoHash;

typedef struct {
    NoHash *posicoes[TAM_HASH]; /* cada posicao e o inicio de uma lista */
} TabelaHash;

/* Codigos de retorno de hash_inserir */
#define HASH_OK          0
#define HASH_DUPLICADO  -1
#define HASH_SEM_MEMORIA -2

unsigned int djb2(const char *s);
int  hash_posicao(const char *nome);
void hash_inicializar(TabelaHash *t);
int  hash_inserir(TabelaHash *t, const char *nome, int indice);
int  hash_buscar(const TabelaHash *t, const char *nome); /* indice ou -1 */
void hash_liberar(TabelaHash *t);

#endif
