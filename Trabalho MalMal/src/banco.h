// src/banco.h
#ifndef BANCO_H
#define BANCO_H

#include "cliente.h"
#include <stddef.h> // Para size_t

typedef struct {
    Cliente *clientes;  // Ponteiro para o vetor dinâmico 
    size_t total;       // Número atual de clientes
    size_t capacidade;  // Capacidade máxima atual antes do realloc
    char arquivo_clientes[100];
    char arquivo_movimentos[100];
} Banco;

// Protótipos iniciais sugeridos pelo fluxo da main [cite: 65, 66, 90]
void banco_init(Banco *b, const char *arq_cli, const char *arq_mov);
void banco_carregar(Banco *b);
void banco_free(Banco *b);
void banco_listar_todos(Banco *b);

// Funções de manipulação
void banco_abrir_conta(Banco *b);
void banco_salvar(Banco *b);

// Novas funções financeiras
void banco_depositar(Banco *b);
void banco_sacar(Banco *b);

// Adicione em src/banco.h
void banco_encerrar_conta(Banco *b);
void banco_consultar(Banco *b);
void banco_alterar_dados(Banco *b);

//Listar
void banco_listar_por_conta(Banco *b);
void banco_consultar_saldo(Banco *b);
// src/banco.h
void banco_exibir_extrato(Banco *b);
// src/banco.h (adicione antes do #endif)
void banco_listar_por_cidade(Banco *b);

#endif