#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produto.h"

void cadastrar_produtos(Produto **produtos, int *total, int *capacidade) {

    Produto novo;
    int codigo_repetido;
    int c;

    printf("\n===== CADASTRO DE PRODUTOS =====\n");

    do {
        codigo_repetido = 0;

        printf("Digite o codigo do produto: ");

        if (scanf("%d", &novo.codigo) != 1) {
            printf("Codigo invalido! Digite um numero.\n");

            while ((c = getchar()) != '\n' && c != EOF);

            if (c == EOF) {
                return;
            }

            codigo_repetido = 1;
            continue;
        }

        for (int i = 0; i < *total; i++) {
            if ((*produtos)[i].codigo == novo.codigo) {
                codigo_repetido = 1;
                printf("Codigo ja cadastrado!\n");
                break;
            }
        }

    } while (codigo_repetido == 1);

    while ((c = getchar()) != '\n' && c != EOF);

    while (1) {
        printf("Digite o nome do produto: ");

        if (fgets(novo.nome, sizeof(novo.nome), stdin) == NULL) {
            return;
        }

        if (strchr(novo.nome, '\n') == NULL) {
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Nome muito longo!\n");
            continue;
        }

        novo.nome[strcspn(novo.nome, "\n")] = '\0';

        if (strlen(novo.nome) == 0 ||
            strchr(novo.nome, ';') != NULL) {

            printf("Nome invalido!\n");

        } else {
            break;
        }
    }

    while (1) {
        printf("Digite a categoria do produto: ");

        if (fgets(novo.categoria, sizeof(novo.categoria), stdin) == NULL) {
            return;
        }

        if (strchr(novo.categoria, '\n') == NULL) {
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Categoria muito longa!\n");
            continue;
        }

        novo.categoria[strcspn(novo.categoria, "\n")] = '\0';

        if (strlen(novo.categoria) == 0 ||
            strchr(novo.categoria, ';') != NULL) {

            printf("Categoria invalida!\n");

        } else {
            break;
        }
    }

    while (1) {
        printf("Digite o preco: ");

        int leitura = scanf("%lf", &novo.preco);

        while ((c = getchar()) != '\n' && c != EOF);

        if (c == EOF) {
            return;
        }

        if (leitura == 1 && novo.preco >= 0) {
            break;
        }

        printf("Preco invalido!\n");
    }

    while (1) {
        printf("Digite a quantidade em estoque: ");

        int leitura = scanf("%d", &novo.quantidade);

        while ((c = getchar()) != '\n' && c != EOF);

        if (c == EOF) {
            return;
        }

        if (leitura == 1 && novo.quantidade >= 0) {
            break;
        }

        printf("Quantidade invalida!\n");
    }

    if (*total == *capacidade) {

        int nova_capacidade = *capacidade * 2;

        if (nova_capacidade == 0) {
            nova_capacidade = 1;
        }

        Produto *temp = realloc(
            *produtos,
            nova_capacidade * sizeof(Produto)
        );

        if (temp == NULL) {
            printf("Erro ao alocar memoria!\n");
            return;
        }

        *produtos = temp;
        *capacidade = nova_capacidade;
    }

    (*produtos)[*total] = novo;

    (*total)++;

    printf("Produto cadastrado com sucesso!\n");
}


void listar_produtos(Produto produtos[], int total) {

    if (total == 0) {
        printf("Nenhum produto cadastrado!\n");
        return;
    }

    printf("\n===== LISTA DE PRODUTOS =====\n");

    printf("%-8s %-25s %-20s %10s %10s\n",
           "Codigo", "Nome", "Categoria", "Preco", "Estoque");

    for (int i = 0; i < total; i++) {

        printf("%-8d %-25.25s %-20.20s %10.2f %10d\n",
               produtos[i].codigo,
               produtos[i].nome,
               produtos[i].categoria,
               produtos[i].preco,
               produtos[i].quantidade);
    }
}

void consultar_estoque_baixo(const Produto produtos[], int total) {
    if (total == 0) {
        printf("\nNenhum produto cadastrado.\n");
        return;
    }

    int limite;
    printf("\n--- CONSULTA DE ESTOQUE BAIXO ---\n");
    printf("Exibir produtos com estoque abaixo de qual quantidade? ");

    if (scanf("%d", &limite) != 1 || limite < 0) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Quantidade invalida! Digite um numero inteiro nao negativo.\n");
        return;
    }

    int encontrados = 0;

    printf("\nProdutos com estoque abaixo de %d unidade(s):\n", limite);
    printf("%-6s | %-36s | %-12s | %10s | %10s\n",
           "COD", "NOME", "CATEGORIA", "PRECO (R$)", "QTD");
    printf("-------------------------------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        if (produtos[i].quantidade < limite) {
            printf("%-6d | %-36s | %-12s | %10.2f | %10d\n",
                   produtos[i].codigo,
                   produtos[i].nome,
                   produtos[i].categoria,
                   produtos[i].preco,
                   produtos[i].quantidade);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum produto encontrado com estoque abaixo de %d.\n", limite);
    } else {
        printf("-------------------------------------------------------------------------------------\n");
        printf("Total de produtos em alerta: %d\n", encontrados);
    }
}
