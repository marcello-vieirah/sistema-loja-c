#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "produto.h"

#define ARQUIVO_DADOS "dados/produtos.txt"

void carregar_produtos(const char *caminho, Produto **produtos, int *total, int *capacidade);
int salvar_produtos(const char *caminho, const Produto produtos[], int total);

#endif