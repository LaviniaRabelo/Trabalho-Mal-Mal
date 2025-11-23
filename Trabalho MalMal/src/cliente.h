// src/cliente.h
#ifndef CLIENTE_H
#define CLIENTE_H

typedef struct {
    char agencia[10];      // Aumentado de 8 para 10
    char conta[20];        // Aumentado de 16 para 20
    char nome[120];        // Aumentado de 100 para 120
    char cpf[20];          // Aumentado de 15 para 20 (CRÍTICO!)
    char data_nasc[20];    // Aumentado de 11 para 20 (CRÍTICO!)
    char telefone[25];     // Aumentado de 20 para 25
    char endereco[150];    // Aumentado para segurança
    char cep[15];          // Aumentado de 10 para 15
    char local[60];
    char numero_casa[10];
    char bairro[60];
    char cidade[60];
    char estado[5];        // Aumentado de 3 para 5 (pra caber UF + Enter)
    char senha[7];
    double saldo;
    int ativo;
} Cliente;

#endif