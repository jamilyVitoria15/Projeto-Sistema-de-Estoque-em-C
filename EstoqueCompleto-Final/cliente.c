#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "cliente.h"

Cliente clientes[MAX_CLIENTES];
int totalClientes = 0;

int validarCPF(const char *cpf) {
    int i, j, digito1 = 0, digito2 = 0;
    int numeros[11];

    int len = 0;
    for (i = 0; cpf[i] != '\0'; i++) {
        if (cpf[i] >= '0' && cpf[i] <= '9') {
            if (len >= 11) return 0;
            numeros[len++] = cpf[i] - '0';
        }
    }

    if (len != 11) return 0;

    for (i = 1; i < 11; i++) {
        if (numeros[i] != numeros[0]) break;
        if (i == 10) return 0;
    }

    for (i = 0, j = 10; i < 9; i++, j--) {
        digito1 += numeros[i] * j;
    }
    digito1 = (digito1 * 10) % 11;
    if (digito1 == 10) digito1 = 0;

    for (i = 0, j = 11; i < 10; i++, j--) {
        digito2 += numeros[i] * j;
    }
    digito2 = (digito2 * 10) % 11;
    if (digito2 == 10) digito2 = 0;

    return (numeros[9] == digito1 && numeros[10] == digito2);
}

void incluirCliente() {
    if (totalClientes >= MAX_CLIENTES) {
        printf("Limite de clientes atingido.\n");
        return;
    }

    char cpf[15], nome[100];
    printf("Digite o CPF do cliente: ");
    scanf("%s", cpf);

    if (!validarCPF(cpf)) {
        printf("CPF inválido. Cadastro cancelado.\n");
        return;
    }

    for (int i = 0; i < totalClientes; i++) {
        if (strcmp(clientes[i].cpf, cpf) == 0) {
            printf("CPF já cadastrado. Cadastro cancelado.\n");
            return;
        }
    }

    printf("Digite o nome do cliente: ");
    getchar(); // limpar buffer
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0'; // remover \n

    if (strlen(nome) == 0) {
        printf("Nome inválido. Cadastro cancelado.\n");
        return;
    }

    strcpy(clientes[totalClientes].cpf, cpf);
    strcpy(clientes[totalClientes].nome, nome);
    clientes[totalClientes].totalCompras = 0;
    totalClientes++;

    printf("Cliente cadastrado com sucesso!\n");
}

void listarClientes() {
    printf("\nLista de Clientes:\n");
    printf("CPF		Nome		Compras\n");
    for (int i = 0; i < totalClientes; i++) {
        printf("%s\t%s\t%d\n", clientes[i].cpf, clientes[i].nome, clientes[i].totalCompras);
    }
}
