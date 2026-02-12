#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

#define ARQUIVO_CSV "../data/dados.csv"  // Caminho do CSV

// Função para calcular e imprimir resumo financeiro
void mostrarResumo(HashTable* tabela) {
    float totalReceitas = 0, totalDespesas = 0;

    // Percorre todos os buckets da tabela
    for (int i = 0; i < tabela->tamanho; i++) {
        Transacao* t = tabela->buckets[i];
        while (t != NULL) {
            if (strcmp(t->tipo, "Receita") == 0)
                totalReceitas += t->valor;
            else
                totalDespesas += t->valor;
            t = t->prox;
        }
    }

    printf("\nResumo Financeiro:\n");
    printf("Total Receitas: %.2f\n", totalReceitas);
    printf("Total Despesas: %.2f\n", totalDespesas);
    printf("Saldo: %.2f\n\n", totalReceitas - totalDespesas);
}

// Função para listar todas as transações
void listarTransacoes(HashTable* tabela) {
    printf("\nTransacoes:\n");
    for (int i = 0; i < tabela->tamanho; i++) {
        Transacao* t = tabela->buckets[i];
        while (t != NULL) {
            printf("ID %d | Tipo: %s | Valor: %.2f | Categoria: %s\n",
                   t->id, t->tipo, t->valor, t->categoria);
            t = t->prox;
        }
    }
    printf("\n");
}

// Função para salvar todas as transações no CSV
void salvarCSV(HashTable* tabela) {
    FILE* arquivo = fopen(ARQUIVO_CSV, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para salvar.\n");
        return;
    }

    // Escreve cabeçalho
    fprintf(arquivo, "id,tipo,valor,categoria\n");

    // Percorre todos os buckets e escreve cada transação
    for (int i = 0; i < tabela->tamanho; i++) {
        Transacao* t = tabela->buckets[i];
        while (t != NULL) {
            fprintf(arquivo, "%d,%s,%.2f,%s\n",
                    t->id, t->tipo, t->valor, t->categoria);
            t = t->prox;
        }
    }

    fclose(arquivo);
    printf("CSV atualizado com sucesso!\n\n");
}

int main() {
    // Cria tabela hash com 11 buckets iniciais
    HashTable* tabela = criarTabela(11);

    // -------- Lê CSV inicialmente --------
    FILE* arquivo = fopen(ARQUIVO_CSV, "r");
    if (arquivo != NULL) {
        char linha[200];
        int linhaContador = 0;

        while (fgets(linha, sizeof(linha), arquivo)) {
            // Ignora linhas vazias
            if (linha[0] == '\n' || linha[0] == '\r')
                continue;

            // Pula cabeçalho
            if (linhaContador == 0) { linhaContador++; continue; }

            int id;
            char tipo[20];
            float valor;
            char categoria[30];

            // Lê campos do CSV; ignora linhas mal formatadas
            if (sscanf(linha, "%d,%19[^,],%f,%29[^\n]",
                       &id, tipo, &valor, categoria) != 4)
                continue;

            inserirHash(tabela, id, tipo, valor, categoria);
        }
        fclose(arquivo);
    } else {
        printf("Aviso: Arquivo CSV nao encontrado, iniciando vazio.\n");
    }

    // -------- Menu interativo --------
    int opcao;
    do {
        printf("=== Menu Financeiro ===\n");
        printf("1 - Inserir transacao\n");
        printf("2 - Buscar transacao por ID\n");
        printf("3 - Remover transacao por ID\n");
        printf("4 - Listar todas as transacoes\n");
        printf("5 - Mostrar resumo financeiro\n");
        printf("6 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();  // Limpa buffer do \n

        if (opcao == 1) {
            // -------- Inserir nova transacao --------
            int id;
            char tipo[20];
            float valor;
            char categoria[30];

            printf("Digite ID: "); scanf("%d", &id); getchar();
            printf("Digite Tipo (Receita/Despesa): "); fgets(tipo, sizeof(tipo), stdin);
            tipo[strcspn(tipo, "\n")] = 0;  // Remove \n do final
            printf("Digite Valor: "); scanf("%f", &valor); getchar();
            printf("Digite Categoria: "); fgets(categoria, sizeof(categoria), stdin);
            categoria[strcspn(categoria, "\n")] = 0;

            inserirHash(tabela, id, tipo, valor, categoria);
            salvarCSV(tabela);  // Atualiza CSV
            printf("Transacao inserida!\n\n");

        } else if (opcao == 2) {
            // -------- Buscar transacao por ID --------
            int id;
            printf("Digite ID para buscar: "); scanf("%d", &id); getchar();
            Transacao* t = buscarHash(tabela, id);
            if (t != NULL)
                printf("Encontrado: ID %d | Tipo %s | Valor %.2f | Categoria %s\n\n",
                       t->id, t->tipo, t->valor, t->categoria);
            else
                printf("Transacao nao encontrada.\n\n");

        } else if (opcao == 3) {
            // -------- Remover transacao por ID --------
            int id;
            printf("Digite ID para remover: "); scanf("%d", &id); getchar();
            removerHash(tabela, id);
            salvarCSV(tabela);  // Atualiza CSV
            printf("Remocao concluida (se ID existia).\n\n");

        } else if (opcao == 4) {
            // -------- Listar todas as transacoes --------
            listarTransacoes(tabela);

        } else if (opcao == 5) {
            // -------- Mostrar resumo financeiro --------
            mostrarResumo(tabela);

        } else if (opcao != 6) {
            printf("Opcao invalida!\n\n");
        }

    } while (opcao != 6);

    // Libera memória da tabela
    liberarHash(tabela);
    printf("Programa encerrado.\n");
    return 0;
}
