#include <string.h>
#include "utils.h"

// Função auxiliar interna (static porque só é usada aqui dentro)
static void trocar_clientes(Cliente *a, Cliente *b) {
    Cliente temp = *a;
    *a = *b;
    *b = temp;
}

// Função auxiliar interna para particionar o vetor
static int particionar_nome(Cliente *v, int baixo, int alto) {
    Cliente pivo = v[alto];
    int i = (baixo - 1);

    for (int j = baixo; j < alto; j++) {
        // Compara nomes. Se v[j] vem antes do pivô, troca.
        if (strcmp(v[j].nome, pivo.nome) < 0) {
            i++;
            trocar_clientes(&v[i], &v[j]);
        }
    }
    trocar_clientes(&v[i + 1], &v[alto]);
    return (i + 1);
}

// Função principal que será chamada por outros arquivos
void quicksort_nome(Cliente *v, int baixo, int alto) {
    if (baixo < alto) {
        int pi = particionar_nome(v, baixo, alto);
        quicksort_nome(v, baixo, pi - 1);
        quicksort_nome(v, pi + 1, alto);
    }
}

// src/utils.c - Adicione no final

// Particiona usando o NÚMERO DA CONTA como critério
static int particionar_conta(Cliente *v, int baixo, int alto) {
    Cliente pivo = v[alto];
    int i = (baixo - 1);

    for (int j = baixo; j < alto; j++) {
        // Ordenação alfabética/numérica pela string da CONTA
        if (strcmp(v[j].conta, pivo.conta) < 0) {
            i++;
            trocar_clientes(&v[i], &v[j]);
        }
    }
    trocar_clientes(&v[i + 1], &v[alto]);
    return (i + 1);
}

void quicksort_conta(Cliente *v, int baixo, int alto) {
    if (baixo < alto) {
        int pi = particionar_conta(v, baixo, alto);
        quicksort_conta(v, baixo, pi - 1);
        quicksort_conta(v, pi + 1, alto);
    }
}