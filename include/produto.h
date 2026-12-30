#ifndef PRODUTO_H
#define PRODUTO_H


#define TAM_NOME 100
#define TAM_CATEGORIA 50


typedef struct {
    int codigo;
    char nome[TAM_NOME];
    char categoria[TAM_CATEGORIA];
    double preco;
    int quantidade;
} Produto;


void cadastrar_produtos(Produto **produtos, int *total, int *capacidade);
void listar_produtos(Produto produtos[], int total);
void consultar_estoque_baixo(const Produto produtos[], int total);

int buscar_por_codigo(const Produto produtos[], int total, int codigo);
void consultar_produto(const Produto produtos[], int total);
void alterar_produto(Produto produtos[], int total);
void excluir_produto(Produto produtos[], int *total);
#endif