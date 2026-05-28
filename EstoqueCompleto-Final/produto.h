#ifndef PRODUTO_H
#define PRODUTO_H

#define MAX_PRODUTOS 100

typedef struct {
    int id;
    char nome[100];
    int quantidade;
    float preco;
    int ativo;
} Produto;

extern Produto produtos[MAX_PRODUTOS];
extern int totalProdutos;
extern int proximoIdProduto;

void incluirProduto();
void excluirProduto();
void listarProdutos();
void atualizarEstoque();
void buscarProduto();
void calcularValorTotal();
void relatorioEstoqueBaixo();

#endif 
