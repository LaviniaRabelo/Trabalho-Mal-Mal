// src/main.c
#include <stdio.h>
#include <stdlib.h>
#include "banco.h"
#include "io.h"

int exibir_menu() {
    int op;
    char buffer[100];

    printf("\n BANCO MALVADER \n");
    printf("\n");
    printf("1. Abrir Conta\n");
    printf("2. Encerrar Conta\n");
    printf("3. Consultar Dados\n");
    printf("4. Alterar Dados\n");
    printf("5. Realizar Deposito\n");
    printf("6. Realizar Saque\n");
    printf("7. Listar por Nome\n");
    printf("8. Listar por Conta\n");
    printf("9. Consultar Saldo\n");
    printf("10. Exibir Extrato\n");
    printf("11. Consulta por Cidade\n");
    printf("0. Sair\n");
    printf("Opcao: ");
    
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (sscanf(buffer, "%d", &op) != 1) {
            return -1; 
        }
    } else {
        return 0;
    }

    return op;
}

// Função principais e cada case do menu (OK)
int main(void) {
    Banco B;

    banco_init(&B, "data/clientes.txt", "data/movimentos.txt");
    banco_carregar(&B);

    int op;
    do {
        op = exibir_menu();

        switch(op) {
            case 1:
                banco_abrir_conta(&B);
                pausar();
                break;
            case 2:
                banco_encerrar_conta(&B);
                pausar();
                break;
            case 3:
                banco_consultar(&B);
                pausar();
                break;
            case 4:
                banco_alterar_dados(&B);
                pausar();
                break;
            case 5:
                banco_depositar(&B);
                pausar();
                break;
            case 6:
                banco_sacar(&B);
                pausar();
                break;
            case 7:
                banco_listar_todos(&B);
                pausar();
                break;
            case 8:
                banco_listar_por_conta(&B);
                pausar();
                break;
            case 9:
                banco_consultar_saldo(&B);
                pausar();
                break;
            case 10:
                banco_exibir_extrato(&B);
                pausar();
                break;
            case 11:
                banco_listar_por_cidade(&B);
                pausar();
                break;
            case 0:
                printf("Saindo e liberando memoria...\n");
                break;
            default:
                printf("Opcao invalida!\n");
                pausar();
        }
    } while (op != 0);

    banco_free(&B);
    return 0;
}