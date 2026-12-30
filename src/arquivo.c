#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivo.h"

void carregar_produtos(const char *caminho, Produto **produtos, int *total, int *capacidade) {
    FILE *fp = fopen(caminho, "r");
    if (fp == NULL) {
        return;
    }

    char linha[256];
    while (fgets(linha, sizeof(linha), fp) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0';

        if (linha[0] == '\0') {
            continue;
        }

        Produto p;
        if (sscanf(linha, "%d;%99[^;];%49[^;];%lf;%d",
                   &p.codigo, p.nome, p.categoria, &p.preco, &p.quantidade) != 5) {
            continue;
        }

        if (*total == *capacidade) {
            int nova_capacidade = (*capacidade == 0) ? 4 : (*capacidade * 2);
            Produto *temp = realloc(*produtos, (size_t)nova_capacidade * sizeof(Produto));
            if (temp == NULL) {
                printf("Erro ao realocar memoria ao carregar produtos!\n");
                break;
            }
            *produtos = temp;
            *capacidade = nova_capacidade;
        }

        (*produtos)[*total] = p;
        (*total)++;
    }

    fclose(fp);
}

int salvar_produtos(const char *caminho, const Produto produtos[], int total) {
    FILE *fp = fopen(caminho, "w");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo '%s' para escrita.\n", caminho);
        return 0;
    }

    for (int i = 0; i < total; i++) {
        fprintf(fp, "%d;%s;%s;%.2f;%d\n",
                produtos[i].codigo,
                produtos[i].nome,
                produtos[i].categoria,
                produtos[i].preco,
                produtos[i].quantidade);
    }

    fclose(fp);
    return 1;
}