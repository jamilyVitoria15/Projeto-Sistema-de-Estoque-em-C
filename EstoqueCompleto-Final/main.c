#include <stdio.h>
#include <stdlib.h>
#include "cliente.h"
#include "produto.h"
#include "venda.h"

void menuProdutos() {
    int opcao;
    do {
        printf("\nMenu Produtos:\n");
        printf("1. Incluir Produto\n");
        printf("2. Excluir Produto\n");
        printf("3. Listar Produtos\n");
        printf("4. Atualizar Estoque\n");
        printf("5. Buscar Produto\n");
        printf("6. Calcular Valor Total do Estoque\n");
        printf("7. Relatório de Estoque Baixo\n");
        printf("0. Voltar\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: incluirProduto(); break;
            case 2: excluirProduto(); break;
            case 3: listarProdutos(); break;
            case 4: atualizarEstoque(); break;
            case 5: buscarProduto(); break;
            case 6: calcularValorTotal(); break;
            case 7: relatorioEstoqueBaixo(); break;
            case 0: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 0);
}

void menuClientes() {
    int opcao;
    do {
        printf("\nMenu Clientes:\n");
        printf("1. Incluir Cliente\n");
        printf("2. Listar Clientes\n");
        printf("0. Voltar\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: incluirCliente(); break;
            case 2: listarClientes(); break;
            case 0: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 0);
}

void menuVendas() {
    int opcao;
    do {
        printf("\nMenu Vendas:\n");
        printf("1. Incluir Venda\n");
        printf("2. Listar Vendas\n");
        printf("0. Voltar\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: incluirVenda(); break;
            case 2: listarVendas(); break;
            case 0: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 0);
}

int main() {
    int opcao;
    do {
        printf("\nSistema de Controle de Estoque\n");
        printf("1. Produtos\n");
        printf("2. Clientes\n");
        printf("3. Vendas\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: menuProdutos(); break;
            case 2: menuClientes(); break;
            case 3: menuVendas(); break;
            case 0: printf("Encerrando o programa...\n"); break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    return 0;
}
