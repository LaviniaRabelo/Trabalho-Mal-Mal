#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>   
#include "banco.h"
#include "utils.h"  
#include "io.h"     

// Funções auxiliares internas

static int adicionar_cliente_vetor(Banco *b, Cliente c) {
    if (b->total == b->capacidade) {
        size_t nova_cap = (b->capacidade == 0) ? 4 : b->capacidade * 2;
        
        Cliente *temp = realloc(b->clientes, nova_cap * sizeof(Cliente));
        if (!temp) {
            fprintf(stderr, "Erro critico: Falha na alocacao de memoria!\n");
            return 0;
        }
        
        b->clientes = temp;
        b->capacidade = nova_cap;
    }
    
    b->clientes[b->total] = c;
    b->total++;
    return 1;
}

Cliente* buscar_por_conta(Banco *b, const char *conta_alvo) {
    for (size_t i = 0; i < b->total; i++) {
        if (strcmp(b->clientes[i].conta, conta_alvo) == 0) {
            return &b->clientes[i];
        }
    }
    return NULL;
}

void registrar_movimento(const char *arq, const char *conta, const char *tipo, double valor, double saldo_final) {
    FILE *f = fopen(arq, "a");
    if (!f) {
        printf("Erro ao gravar extrato!\n");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    
    char data_formatada[20];
    strftime(data_formatada, sizeof(data_formatada), "%d/%m/%Y", &tm);

    fprintf(f, "%s;%s;%s;%.2f;saldo=%.2f\n", data_formatada, conta, tipo, valor, saldo_final);
    
    fclose(f);
}

// Funções de Gerenciamento do Banco

void banco_init(Banco *b, const char *arq_cli, const char *arq_mov) {
    b->clientes = NULL;
    b->total = 0;
    b->capacidade = 0;
    strcpy(b->arquivo_clientes, arq_cli);
    strcpy(b->arquivo_movimentos, arq_mov);
}

void banco_free(Banco *b) {
    if (b->clientes != NULL) {
        free(b->clientes);
        b->clientes = NULL;
    }
    b->total = 0;
    b->capacidade = 0;
}

void banco_carregar(Banco *b) {
    FILE *f = fopen(b->arquivo_clientes, "r");
    if (!f) {
        printf("Arquivo de dados nao encontrado. Iniciando banco vazio.\n");
        return;
    }

    char linha[512];
    
    while (fgets(linha, sizeof(linha), f)) {
        linha[strcspn(linha, "\n")] = 0;
        
        Cliente c;
        memset(&c, 0, sizeof(Cliente)); 

        int lidos = sscanf(linha, 
            "%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%[^;];%lf;%d",
            c.agencia, c.conta, c.nome, c.cpf, c.data_nasc, c.telefone,
            c.endereco, c.cep, c.local, c.numero_casa, c.bairro,
            c.cidade, c.estado, c.senha, &c.saldo, &c.ativo
        );

        if (lidos == 16) {
            adicionar_cliente_vetor(b, c);
        }
    }
    
    fclose(f);
    printf("Sistema carregou %zu clientes do arquivo.\n", b->total);
}

void banco_salvar(Banco *b) {
    FILE *f = fopen(b->arquivo_clientes, "w");
    if (!f) {
        printf("Erro ao abrir arquivo para salvar!\n");
        return;
    }

    for (size_t i = 0; i < b->total; i++) {
        Cliente *c = &b->clientes[i];
        fprintf(f, "%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%.2f;%d\n",
            c->agencia, c->conta, c->nome, c->cpf, c->data_nasc, c->telefone,
            c->endereco, c->cep, c->local, c->numero_casa, c->bairro,
            c->cidade, c->estado, c->senha, c->saldo, c->ativo
        );
    }
    fclose(f);
    printf("Dados salvos com sucesso no arquivo.\n");
}

// Operações Bancárias (usuario)

void banco_abrir_conta(Banco *b) {
    Cliente c;
    memset(&c, 0, sizeof(Cliente));

    printf("\n CADASTRO DE NOVO CLIENTE \n");
    printf("\n");
    
    printf("Agencia: ");
    ler_input(c.agencia, sizeof(c.agencia));

    printf("Numero da Conta (ex: 12345-6): ");
    ler_input(c.conta, sizeof(c.conta));
    
    for(size_t i=0; i < b->total; i++){
        if(strcmp(b->clientes[i].conta, c.conta) == 0){
            printf("ERRO: Ja existe uma conta com esse numero!\n");
            return; //Unica conta por numero (OK)
        }
    }

    printf("Nome Completo: ");
    ler_input(c.nome, sizeof(c.nome));

    printf("CPF: ");
    ler_input(c.cpf, sizeof(c.cpf));

    printf("Data de Nascimento (DD/MM/AAAA): ");
    ler_input(c.data_nasc, sizeof(c.data_nasc));
    
    printf("Telefone: ");
    ler_input(c.telefone, sizeof(c.telefone));

    printf("Endereco (Rua/Av): ");
    ler_input(c.endereco, sizeof(c.endereco));
    
    printf("Numero: ");
    ler_input(c.numero_casa, sizeof(c.numero_casa));
    
    printf("Bairro: ");
    ler_input(c.bairro, sizeof(c.bairro));

    printf("Cidade: ");
    ler_input(c.cidade, sizeof(c.cidade));

    printf("Estado (UF): ");
    ler_input(c.estado, sizeof(c.estado));

    printf("CEP: ");
    ler_input(c.cep, sizeof(c.cep));
    

    //Senha (com validação mínima OK)
    do {
        printf("Crie uma Senha (minimo 6 caracteres): ");
        ler_input(c.senha, sizeof(c.senha));
        
        if (strlen(c.senha) < 6) {
            printf("   [!] A senha e muito curta. Tente novamente.\n");
        }
    } while (strlen(c.senha) < 6);

    c.saldo = 0.0;
    c.ativo = 1;

    if (adicionar_cliente_vetor(b, c)) {
        printf("\nConta aberta com sucesso!\n");
        banco_salvar(b);
    } else {
        printf("\nErro ao criar conta.\n");
    }
}

//Encerrar conta
void banco_encerrar_conta(Banco *b) {
    char conta[20];
    char senha[25];

    printf("\n ENCERRAR CONTA \n");
    printf("Digite o numero da conta a encerrar: ");
    ler_input(conta, sizeof(conta));

    Cliente *c = buscar_por_conta(b, conta); // Busca a conta (OK)

    if (c == NULL) {
        printf("Erro: Conta nao encontrada.\n");
        return;
    }

    if (!c->ativo) {
        printf("Erro: Esta conta ja esta encerrada!\n");
        return;
    }

    if (c->saldo != 0.0) {
        printf("Erro: A conta possui saldo de R$ %.2f.\n", c->saldo);
        printf("E necessario sacar todo o valor antes de encerrar.\n");
        return;
    }

    printf("Confirme sua senha para encerrar: ");
    ler_input(senha, sizeof(senha));

    if (strcmp(c->senha, senha) != 0) {
        printf("Erro: Senha incorreta.\n");
        return;
    }

    c->ativo = 0;
    banco_salvar(b);
    printf("Sucesso: Conta %s encerrada.\n", c->conta);
}

// Consultar dados cadastrais (OK)
void banco_consultar(Banco *b) {
    char conta[20];

    printf("\n CONSULTA DE DADOS CADASTRAIS \n");
    printf("Digite o numero da conta: ");
    ler_input(conta, sizeof(conta));

    Cliente *c = buscar_por_conta(b, conta);

    if (c == NULL) {
        printf("Erro: Conta nao encontrada.\n");
        return;
    }

    printf("\n---------------------------------\n");
    printf("STATUS: %s\n", c->ativo ? "ATIVA" : "ENCERRADA");
    printf("Agencia: %s\n", c->agencia);
    printf("Conta:   %s\n", c->conta);
    printf("Cliente: %s\n", c->nome);
    printf("CPF:     %s\n", c->cpf);
    printf("Nasc.:   %s\n", c->data_nasc);
    printf("Tel.:    %s\n", c->telefone);
    printf("---------------------------------\n");
    printf("Endereco: %s, %s\n", c->endereco, c->numero_casa);
    printf("Bairro:   %s\n", c->bairro);
    printf("Cidade:   %s - %s\n", c->cidade, c->estado);
    printf("CEP:      %s\n", c->cep);
    printf("---------------------------------\n");
}

// Alterar dados cadastrais (OK)
void banco_alterar_dados(Banco *b) {
    char conta[20];
    char senha[25];

    printf("\n ALTERAR DADOS CADASTRAIS \n");
    printf("Digite o numero da conta: ");
    ler_input(conta, sizeof(conta));

    Cliente *c = buscar_por_conta(b, conta);

    if (c == NULL) {
        printf("Erro: Conta nao encontrada.\n");
        return;
    }

    printf("Confirme a senha atual: ");
    ler_input(senha, sizeof(senha));

    if (strcmp(c->senha, senha) != 0) {
        printf("Senha incorreta!\n");
        return;
    }

    printf("\nPreencha os novos dados (pressione ENTER para manter o atual):\n");
    
    char buffer[150];

    printf("Novo Telefone [%s]: ", c->telefone);
    ler_input(buffer, sizeof(buffer));
    if(strlen(buffer) > 0) strcpy(c->telefone, buffer);

    printf("Novo Endereco [%s]: ", c->endereco);
    ler_input(buffer, sizeof(buffer));
    if(strlen(buffer) > 0) strcpy(c->endereco, buffer);

    printf("Nova Cidade [%s]: ", c->cidade);
    ler_input(buffer, sizeof(buffer));
    if(strlen(buffer) > 0) strcpy(c->cidade, buffer);

    printf("Novo Estado [%s]: ", c->estado);
    ler_input(buffer, sizeof(buffer));
    if(strlen(buffer) > 0) strcpy(c->estado, buffer);

    printf("Nova Senha (deixe vazio para manter): ");
    ler_input(buffer, sizeof(buffer));
    if(strlen(buffer) > 0) strcpy(c->senha, buffer);

    banco_salvar(b);
    printf("\nDados atualizados com sucesso!\n");
}

// Depósito (OK)
void banco_depositar(Banco *b) {
    char conta[20];
    char valor_str[20];
    char senha[25]; 
    double valor;

    printf("\n REALIZAR DEPOSITO \n");
    printf("Digite o numero da conta: ");
    ler_input(conta, sizeof(conta));

    Cliente *c = buscar_por_conta(b, conta);

    if (c == NULL) {
        printf("Erro: Conta nao encontrada.\n");
        return;
    }

    printf("Confirme a senha para depositar: ");
    ler_input(senha, sizeof(senha));
    if (strcmp(c->senha, senha) != 0) {
        printf("Erro: Senha incorreta! Operacao cancelada.\n");
        return;
    }

    printf("Cliente localizado: %s\n", c->nome);
    printf("Digite o valor do deposito: R$ ");
    ler_input(valor_str, sizeof(valor_str));
    
    if (sscanf(valor_str, "%lf", &valor) != 1 || valor <= 0) {
        printf("Erro: Valor invalido.\n");
        return;
    }

    c->saldo += valor;
    banco_salvar(b);
    registrar_movimento(b->arquivo_movimentos, c->conta, "DEPOSITO", valor, c->saldo);

    printf("Sucesso! Novo saldo: R$ %.2f\n", c->saldo);
}

//Saque (OK)
void banco_sacar(Banco *b) {
    char conta[20];
    char valor_str[20];
    double valor;
    char senha[25];

    printf("\n REALIZAR SAQUE \n");
    printf("Digite o numero da conta: ");
    ler_input(conta, sizeof(conta));

    Cliente *c = buscar_por_conta(b, conta);

    if (c == NULL) {
        printf("Erro: Conta nao encontrada.\n");
        return;
    }

    printf("Confirme a senha: ");
    ler_input(senha, sizeof(senha));
    if (strcmp(c->senha, senha) != 0) {
        printf("Erro: Senha incorreta!\n");
        return;
    }

    printf("Saldo atual: R$ %.2f\n", c->saldo);
    printf("Digite o valor do saque: R$ ");
    ler_input(valor_str, sizeof(valor_str));

    if (sscanf(valor_str, "%lf", &valor) != 1 || valor <= 0) {
        printf("Erro: Valor invalido.\n");
        return;
    }

    if (valor > c->saldo) {
        printf("Erro: Saldo insuficiente.\n");
        return;
    }

    c->saldo -= valor;
    banco_salvar(b);
    registrar_movimento(b->arquivo_movimentos, c->conta, "SAQUE", valor, c->saldo);

    printf("Saque realizado! Novo saldo: R$ %.2f\n", c->saldo);
}

// Listar todos os clientes (OK)
void banco_listar_todos(Banco *b) {
    if (b->total == 0) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    quicksort_nome(b->clientes, 0, b->total - 1);

    printf("\n RELATORIO GERAL (%zu clientes) \n", b->total);
    
    for (size_t i = 0; i < b->total; i++) {
        Cliente *c = &b->clientes[i]; 
        
        printf("[%s] Conta: %-8s | Nome: %-20s | CPF: %s | Saldo: R$ %.2f\n", 
               c->ativo ? "ATIVO" : "ENCER", 
               c->conta, 
               c->nome, 
               c->cpf, 
               c->saldo);
    }
}

// Listar por conta (+)(OK)
void banco_listar_por_conta(Banco *b) {
    if (b->total == 0) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    quicksort_conta(b->clientes, 0, b->total - 1);

    printf("\n RELATORIO ORDENADO POR CONTA \n");
    for (size_t i = 0; i < b->total; i++) {
        Cliente *c = &b->clientes[i];
        printf("Conta: %-10s | Nome: %-20s | Saldo: R$ %.2f\n", 
               c->conta, c->nome, c->saldo);
    }
}

// Consultar saldo (OK)
void banco_consultar_saldo(Banco *b) {
    char conta[20];
    
    printf("\n CONSULTA DE SALDO \n");
    printf("Digite o numero da conta: ");
    ler_input(conta, sizeof(conta));

    Cliente *c = buscar_por_conta(b, conta);

    if (c == NULL) {
        printf("Erro: Conta nao encontrada.\n");
        return;
    }

    printf("---------------------------\n");
    printf("Cliente: %s\n", c->nome);
    printf("SALDO DISPONIVEL: R$ %.2f\n", c->saldo);
    printf("---------------------------\n");
}

// Exibir extrato (OK)
void banco_exibir_extrato(Banco *b) {
    char conta_alvo[20];
    char senha[25];

    printf("\n EXTRATO \n");
    printf("Digite o numero da conta: ");
    ler_input(conta_alvo, sizeof(conta_alvo));

    Cliente *c = buscar_por_conta(b, conta_alvo);
    if (c == NULL) {
        printf("Erro: Conta nao encontrada.\n");
        return;
    }

    printf("Confirme a senha: ");
    ler_input(senha, sizeof(senha));
    if (strcmp(c->senha, senha) != 0) {
        printf("Erro: Senha incorreta!\n");
        return;
    }

    FILE *f = fopen(b->arquivo_movimentos, "r");
    if (!f) {
        printf("Nenhuma movimentacao registrada ainda.\n");
        return;
    }

    printf("\n EXTRATO PARA: %s (Conta: %s)\n", c->nome, c->conta);
    printf("----------------------------------------------------------------\n");
    printf("%-12s | %-10s | %-10s | %s\n", "DATA", "TIPO", "VALOR", "SALDO POS-MOVIMENTACAO");
    printf("----------------------------------------------------------------\n");

    char linha[512];
    int encontrou = 0;

    while (fgets(linha, sizeof(linha), f)) {
        char copia_linha[512];
        strcpy(copia_linha, linha);
        copia_linha[strcspn(copia_linha, "\n")] = 0;

        char *pt_data = strtok(copia_linha, ";");
        char *pt_conta = strtok(NULL, ";");
        char *pt_tipo = strtok(NULL, ";");
        char *pt_valor = strtok(NULL, ";");
        char *pt_saldo = strtok(NULL, ";");

        if (pt_conta && strcmp(pt_conta, conta_alvo) == 0) {
            printf("%-12s | %-10s | R$ %-7s | %s\n", 
                   pt_data, pt_tipo, pt_valor, pt_saldo);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("   Nenhuma movimentacao encontrada para esta conta.\n");
    }
    printf(" \n");
    printf("SALDO ATUAL: R$ %.2f\n", c->saldo);
    
    fclose(f);
}

// Listar por cidade (++) (OK)
void banco_listar_por_cidade(Banco *b) {
    if (b->total == 0) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    char cidade_alvo[60];
    printf("\n RELATORIO POR CIDADE \n");
    printf("Digite o nome da cidade: ");
    ler_input(cidade_alvo, sizeof(cidade_alvo));

    printf("\nListando clientes de: %s\n", cidade_alvo);
    printf("\n");
    
    int encontrados = 0;
    
    for (size_t i = 0; i < b->total; i++) {
        Cliente *c = &b->clientes[i];
        
        if (strcmp(c->cidade, cidade_alvo) == 0) {
            printf("Conta: %-10s | Nome: %-20s | Bairro: %s\n", 
                   c->conta, c->nome, c->bairro);
            encontrados++;
        }
    }
    
    if (encontrados == 0) {
        printf("   Nenhum cliente encontrado nesta cidade.\n");
        printf("   (Verifique se digitou exatamente igual ao cadastro)\n");
    } else {
        printf("----------------------------------------------------------------\n");
        printf("Total encontrados: %d\n", encontrados);
    }
}