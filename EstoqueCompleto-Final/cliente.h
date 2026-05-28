#ifndef CLIENTE_H
#define CLIENTE_H

#define MAX_CLIENTES 100

typedef struct {
    char cpf[15];
    char nome[100];
    int totalCompras;
} Cliente;

extern Cliente clientes[MAX_CLIENTES];
extern int totalClientes;

int validarCPF(const char *cpf);
void incluirCliente();
void listarClientes();

#endif 