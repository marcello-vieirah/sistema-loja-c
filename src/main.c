#include <stdio.h>
#include <stdlib.h>
#include "produto.h"
#include "arquivo.h"

#define CAPACIDADE_INICIAL 4

void mostrar_tela(void) {
    printf("\n=== SISTEMA DE LOJA ===\n");
    printf("1 - Cadastrar\n");
    printf("2 - Listar todos\n");
    printf("3 - Buscar por codigo\n");
    printf("4 - Alterar\n");
    printf("5 - Excluir\n");
    printf("6 - Estoque baixo\n");
    printf("0 - Sair\n");
    printf("-----------------------\n");
    printf("Escolha uma opcao: ");
}


int main(void) {
    int capacidade = CAPACIDADE_INICIAL;
    int total = 0;
    Produto *produtos = malloc((size_t)capacidade * sizeof(Produto));

    if (produtos == NULL) {
        printf("Erro ao alocar memoria inicial!\n");
        return 1;
    }

    carregar_produtos(ARQUIVO_DADOS, &produtos, &total, &capacidade);

    int opcao;
    do {
        mostrar_tela();

        int leitura = scanf("%d", &opcao);
        if (leitura == EOF) {
            printf("\nEntrada encerrada. Saindo...\n");
            break;
        }
        if (leitura != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            opcao = -1;
        }

        switch (opcao) {
            case 0:
                if (salvar_produtos(ARQUIVO_DADOS, produtos, total)) {
                    printf("Dados salvos em %s. Saindo...\n", ARQUIVO_DADOS);
                }
                break;
            case 1:
                cadastrar_produtos(&produtos, &total, &capacidade);
                salvar_produtos(ARQUIVO_DADOS, produtos, total);
                break;
            case 2:
                listar_produtos(produtos, total);
                break;
            case 3:
                consultar_produto(produtos, total);
                break;
            case 4:
                alterar_produto(produtos, total);
                salvar_produtos(ARQUIVO_DADOS, produtos, total);
                break;
            case 5:
                excluir_produto(produtos, &total);
                salvar_produtos(ARQUIVO_DADOS, produtos, total);
                break;
            case 6:
                consultar_estoque_baixo(produtos, total);
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);

    free(produtos);
    return 0;
}