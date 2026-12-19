# Sistema de Cadastro em C

## Tema
**Loja** — sistema de cadastro e controle de estoque de produtos em modo texto.

Campos do registro (`Produto`):
- `codigo` (inteiro, único)
- `nome` (texto)
- `categoria` (texto)
- `preco` (número decimal, não negativo)
- `quantidade` (inteiro, não negativo)

Consulta específica: listar produtos com estoque abaixo de uma quantidade informada.

## Integrantes
- Marcello Vieira (`@marcello-vieirah`)
- Mateus Americo  (`@Matzeuuu`)
- Luis Davi Paiva Lobato (`@davilobato26`)
- Daniel Alves Diniz Pereira (`@PaladinDani`)

## Como compilar e executar
- Compilar: `make`
- Executar: `make run`
- Limpar arquivos de compilação: `make clean`

## Formato do arquivo de dados
Os registros são armazenados em `dados/produtos.txt`, um produto por linha, com os campos separados por `;`:

```text
codigo;nome;categoria;preco;quantidade
```

Exemplo:

```text
1;Teclado Mecanico;Perifericos;199.90;15
```

Por ser o delimitador do arquivo, o caractere `;` não é permitido nos campos de texto.

## Gerenciamento de Memória

O sistema utiliza **alocação dinâmica** em vez de um vetor de tamanho fixo:

- `malloc`: aloca a capacidade inicial da lista de produtos ao iniciar o programa.
- `realloc`: expande a capacidade automaticamente quando necessário (no carregamento do arquivo e ao cadastrar novos produtos).
- `free`: libera a memória alocada ao encerrar o sistema.