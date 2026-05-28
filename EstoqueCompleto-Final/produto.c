#include <stdio.h>
#include <string.h>
#include "produto.h"

Produto produtos[MAX_PRODUTOS];
int totalProdutos = 0;
int proximoIdProduto = 1;

void incluirProduto() {
    if (totalProdutos >= MAX_PRODUTOS) {
        printf("Limite de produtos atingido.\n");
        return;
    }

    char nome[100];
    int quantidade;
    float preco;

    printf("Nome do produto: ");
    getchar();
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    // Verificar nome duplicado
    for (int i = 0; i < totalProdutos; i++) {
        if (produtos[i].ativo && strcmp(produtos[i].nome, nome) == 0) {
            printf("Produto com este nome já existe.\n");
            return;
        }
    }

    printf("Quantidade inicial: ");
    scanf("%d", &quantidade);
    printf("Preço unitário: ");
    scanf("%f", &preco);

    Produto novo;
    novo.id = proximoIdProduto++;
    strcpy(novo.nome, nome);
    novo.quantidade = quantidade;
    novo.preco = preco;
    novo.ativo = 1;

    produtos[totalProdutos++] = novo;
    printf("Produto cadastrado com sucesso!\n");
}

void excluirProduto() {
    int id;
    printf("ID do produto a excluir: ");
    scanf("%d", &id);

    for (int i = 0; i < totalProdutos; i++) {
        if (produtos[i].id == id) {
            if (!produtos[i].ativo) {
                printf("Produto já foi deletado.\n");
                return;
            }
            // Supondo campo vendido implementado futuramente
            // if (produtos[i].vendido) {
            //     printf("Produto já foi vendido e não pode ser excluído.\n");
            //     return;
            // }
            produtos[i].ativo = 0;
            printf("Produto marcado como deletado.\n");
            return;
        }
    }
    printf("Produto não encontrado.\n");
}

void listarProdutos() {
    printf("\nLista de Produtos:\n");
    printf("ID\tNome\tQuantidade\tPreço\tStatus\n");
    for (int i = 0; i < totalProdutos; i++) {
        printf("%d\t%s\t%d\t%.2f\t",
            produtos[i].id,
            produtos[i].nome,
            produtos[i].quantidade,
            produtos[i].preco);

        if (!produtos[i].ativo) {
            printf("Deletado\n");
        } else if (produtos[i].quantidade == 0) {
            printf("Fora de estoque\n");
        } else {
            printf("Ativo\n");
        }
    }
}

void atualizarEstoque() {
    int id, delta;
    printf("ID do produto: ");
    scanf("%d", &id);

    for (int i = 0; i < totalProdutos; i++) {
        if (produtos[i].id == id && produtos[i].ativo) {
            printf("Quantidade a adicionar/remover (use negativo para remover): ");
            scanf("%d", &delta);

            if (produtos[i].quantidade + delta < 0) {
                printf("Estoque não pode ser negativo.\n");
                return;
            }

            produtos[i].quantidade += delta;
            printf("Estoque atualizado com sucesso.\n");
            return;
        }
    }
    printf("Produto não encontrado ou inativo.\n");
}

void buscarProduto() {
    int opcao, id;
    char nome[100];

    printf("Buscar por: 1-ID  2-Nome\n");
    scanf("%d", &opcao);
    getchar();

    if (opcao == 1) {
        printf("Digite o ID: ");
        scanf("%d", &id);
        for (int i = 0; i < totalProdutos; i++) {
            if (produtos[i].id == id) {
                printf("ID: %d\nNome: %s\nQuantidade: %d\nPreço: %.2f\nStatus: %s\n",
                    produtos[i].id, produtos[i].nome, produtos[i].quantidade,
                    produtos[i].preco, produtos[i].ativo ? "Ativo" : "Deletado");
                return;
            }
        }
    } else {
        printf("Digite parte do nome: ");
        fgets(nome, sizeof(nome), stdin);
        nome[strcspn(nome, "\n")] = '\0';

        for (int i = 0; i < totalProdutos; i++) {
            if (strstr(produtos[i].nome, nome)) {
                printf("ID: %d\nNome: %s\nQuantidade: %d\nPreço: %.2f\nStatus: %s\n",
                    produtos[i].id, produtos[i].nome, produtos[i].quantidade,
                    produtos[i].preco, produtos[i].ativo ? "Ativo" : "\x1b[31mDeletado\x1b[0m");
                return;
            }
        }
    }
    printf("Produto não encontrado.\n");
}

void calcularValorTotal() {
    float total = 0;
    for (int i = 0; i < totalProdutos; i++) {
        if (produtos[i].ativo) {
            total += produtos[i].quantidade * produtos[i].preco;
        }
    }
    printf("Valor total do estoque: R$ %.2f\n", total);
}

void relatorioEstoqueBaixo() {
    int limite;
    printf("Digite o limite para estoque baixo: ");
    scanf("%d", &limite);

    printf("\nProdutos com estoque igual ou abaixo de %d:\n", limite);
    for (int i = 0; i < totalProdutos; i++) {
        if (produtos[i].ativo && produtos[i].quantidade <= limite) {
            printf("ID: %d | Nome: %s | Quantidade: %d\n",
                   produtos[i].id, produtos[i].nome, produtos[i].quantidade);
        }
    }
}
