#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "venda.h"
#include "cliente.h"
#include "produto.h"

Venda vendas[MAX_VENDAS];
int totalVendas = 0;
int proximoIdVenda = 1;

int validarData(const char *data) {
    int d, m, a;
    if (sscanf(data, "%d/%d/%d", &d, &m, &a) != 3) return 0;
    if (d < 1 || d > 31 || m < 1 || m > 12 || a < 1900 || a > 2100) return 0;
    return 1;
}

void incluirVenda() {
    if (totalVendas >= MAX_VENDAS) {
        printf("Limite de vendas atingido.\n");
        return;
    }

    char data[11], cpf[15];
    int idProduto, quantidade;

    printf("Data da venda (dd/mm/aaaa): ");
    scanf("%s", data);
    if (!validarData(data)) {
        printf("Data inválida.\n");
        return;
    }

    printf("CPF do cliente: ");
    scanf("%s", cpf);
    int clienteEncontrado = 0;
    for (int i = 0; i < totalClientes; i++) {
        if (strcmp(clientes[i].cpf, cpf) == 0) {
            clienteEncontrado = 1;
            break;
        }
    }
    if (!clienteEncontrado) {
        printf("Cliente não encontrado.\n");
        return;
    }

    printf("ID do produto: ");
    scanf("%d", &idProduto);
    int produtoIndex = -1;
    for (int i = 0; i < totalProdutos; i++) {
        if (produtos[i].id == idProduto && produtos[i].ativo) {
            produtoIndex = i;
            break;
        }
    }
    if (produtoIndex == -1) {
        printf("Produto inválido ou inativo.\n");
        return;
    }

    printf("Quantidade a vender: ");
    scanf("%d", &quantidade);
    if (quantidade > produtos[produtoIndex].quantidade) {
        printf("Estoque insuficiente.\n");
        return;
    }

    Venda nova;
    nova.id = proximoIdVenda++;
    strcpy(nova.data, data);
    strcpy(nova.cpfCliente, cpf);
    nova.idProduto = idProduto;
    nova.quantidade = quantidade;

    vendas[totalVendas++] = nova;

    produtos[produtoIndex].quantidade -= quantidade;

    for (int i = 0; i < totalClientes; i++) {
        if (strcmp(clientes[i].cpf, cpf) == 0) {
            clientes[i].totalCompras++;
            break;
        }
    }

    printf("Venda registrada com sucesso.\n");
}

void listarVendas() {
    printf("\nRelatório de Vendas:\n");
    printf("ID\tData\t	CPF\t	Cliente\t\t\t Produto\t   Qtd\n");

    for (int i = 0; i < totalVendas; i++) {
        char *nomeCliente = "Desconhecido";
        char *nomeProduto = "Desconhecido";

        for (int j = 0; j < totalClientes; j++) {
            if (strcmp(clientes[j].cpf, vendas[i].cpfCliente) == 0) {
                nomeCliente = clientes[j].nome;
                break;
            }
        }

        for (int k = 0; k < totalProdutos; k++) {
            if (produtos[k].id == vendas[i].idProduto) {
                nomeProduto = produtos[k].nome;
                break;
            }
        }

        printf("%d\t%s\t%s\t%s\t\t\t%s\t%d\n",
               vendas[i].id,
               vendas[i].data,
               vendas[i].cpfCliente,
               nomeCliente,
               nomeProduto,
               vendas[i].quantidade);
    }
}
