#ifndef VENDA_H
#define VENDA_H

#define MAX_VENDAS 100

typedef struct {
    int id;
    char data[11];
    char cpfCliente[15];
    int idProduto;
    int quantidade;
} Venda;

extern Venda vendas[MAX_VENDAS];
extern int totalVendas;
extern int proximoIdVenda;

void incluirVenda();
void listarVendas();

#endif 