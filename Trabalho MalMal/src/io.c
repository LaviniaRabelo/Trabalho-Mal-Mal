// src/io.c
#include <stdio.h>
#include <string.h>
#include "io.h"

void ler_input(char *buffer, int tamanho) {
    // Limpa o buffer antes de ler para evitar lixo
    // (Opcional, mas ajuda se o buffer for reutilizado sem inicializar)
    // memset(buffer, 0, tamanho); 
    
    if (fgets(buffer, tamanho, stdin)) {
        // Remove o \n do final da string
        buffer[strcspn(buffer, "\n")] = 0;
    }
}

void pausar() {
    printf("\nPressione <ENTER> para continuar...");
    char lixo[100];
    fgets(lixo, sizeof(lixo), stdin);
}