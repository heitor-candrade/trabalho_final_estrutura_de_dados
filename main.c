/* main.c - Leitura dos comandos do RotaBR pela entrada padrao
 *
 * Uso: ./rotabr < testes/entrada1.txt
 */
#include <stdio.h>
#include <string.h>
#include "grafo.h"

#define TAM_LINHA 256

/* Remove '\n' e '\r' do final (arquivos salvos no Windows usam \r\n) */
static void tirar_fim_de_linha(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r'))
        s[--n] = '\0';
}

int main(void) {
    Grafo g; /* static: a struct e grande, evita ocupar a pilha */
    char linha[TAM_LINHA];
    char cmd[32], a[MAX_NOME], b[MAX_NOME];
    int km, lidos;

    grafo_inicializar(&g);

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        tirar_fim_de_linha(linha);
        lidos = sscanf(linha, "%31s %50s %50s %d", cmd, a, b, &km);
        if (lidos < 1)
            continue; /* linha em branco */

        if (strcmp(cmd, "FIM") == 0)
            break;

        /* CIDADE e ESTRADA nao imprimem cabecalho */
        if (strcmp(cmd, "CIDADE") == 0 && lidos >= 2) {
            cmd_cidade(&g, a);
            continue;
        }
        if (strcmp(cmd, "ESTRADA") == 0 && lidos == 4) {
            cmd_estrada(&g, a, b, km);
            continue;
        }

        /* Demais comandos: imprime "> <comando>" e depois o resultado */
        if (strcmp(cmd, "HASH") == 0 && lidos >= 2) {
            printf("> %s\n", linha);
            cmd_hash(&g, a);
        } else if (strcmp(cmd, "VIZINHOS") == 0 && lidos >= 2) {
            printf("> %s\n", linha);
            cmd_vizinhos(&g, a);
        } else if (strcmp(cmd, "ROTA") == 0 && lidos >= 3) {
            printf("> %s\n", linha);
            cmd_rota(&g, a, b);
        } else if (strcmp(cmd, "ALCANCE") == 0 && lidos >= 2) {
            printf("> %s\n", linha);
            cmd_alcance(&g, a);
        } else if (strcmp(cmd, "REGIOES") == 0) {
            printf("> %s\n", linha);
            cmd_regioes(&g);
        } else {
            printf("ERRO: comando invalido: %s\n", linha);
        }
    }

    grafo_liberar(&g); /* FIM (ou fim do arquivo): libera a memoria */
    return 0;
}
