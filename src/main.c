#include <stdio.h>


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


int main(){
    int opcao;

    do {
        mostrar_tela();

        if (scanf("%d", &opcao) != 1){
            while (getchar() != '\n');
            opcao = -1;
        }

        switch (opcao){
            case 0:
                printf("opção 0 selecionada\n");
                break;
            case 1:
                printf("opção 1 selecionada\n");
                break;
            case 2:
                printf("opção 2 selecionada\n");
                break;
            case 3:
                printf("opção 3 selecionada\n");
                break;
            case 4:
                printf("opção 4 selecionada\n");
                break;
            case 5:
                printf("opção 5 selecionada\n");
                break;
            case 6:
                printf("opção 6 selecionada\n");
                break;
            default:
                printf("opção inválida\n");
                break;
        }
        
    } while (opcao != 0);
    
    return 0;    
}