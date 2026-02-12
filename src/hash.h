#ifndef HASH_H
#define HASH_H

#include "lista.h"

// Estrutura da tabela hash
typedef struct {
    Transacao** buckets;  // Vetor de ponteiros para listas encadeadas (cada bucket)
    int tamanho;          // Tamanho do vetor (quantidade de buckets)
    int quantidade;       // Total de elementos inseridos
} HashTable;

// Funções da tabela hash
HashTable* criarTabela(int tamanho);
void inserirHash(HashTable* tabela, int id, char* tipo, float valor, char* categoria);
Transacao* buscarHash(HashTable* tabela, int id);
void removerHash(HashTable* tabela, int id);
void liberarHash(HashTable* tabela);

#endif
