#include <stdio.h>
#include <stdlib.h>
#include "hash.h"

#define FATOR_CARGA_MAX 0.75  // Limite de fator de carga antes de rehash

// Função hash simples usando módulo
static int hash(int id, int tamanho) {
    return id % tamanho;
}

// Declaração de rehash (privada)
static void rehash(HashTable* tabela);

// Cria uma tabela hash vazia
HashTable* criarTabela(int tamanho) {
    HashTable* tabela = malloc(sizeof(HashTable));
    tabela->tamanho = tamanho;
    tabela->quantidade = 0;

    tabela->buckets = malloc(tamanho * sizeof(Transacao*));

    // Inicializa todos os buckets como NULL
    for (int i = 0; i < tamanho; i++)
        tabela->buckets[i] = NULL;

    return tabela;
}

// Insere um elemento na tabela hash
void inserirHash(HashTable* tabela, int id, char* tipo, float valor, char* categoria) {
    float fator = (float)tabela->quantidade / tabela->tamanho;

    // Se o fator de carga exceder o limite, faz rehash
    if (fator > FATOR_CARGA_MAX)
        rehash(tabela);

    int indice = hash(id, tabela->tamanho);

    // Insere a transação na lista do bucket
    tabela->buckets[indice] =
        inserirLista(tabela->buckets[indice], id, tipo, valor, categoria);

    tabela->quantidade++;
}

// Busca um elemento pelo ID
Transacao* buscarHash(HashTable* tabela, int id) {
    int indice = hash(id, tabela->tamanho);
    return buscarLista(tabela->buckets[indice], id);
}

// Remove um elemento pelo ID
void removerHash(HashTable* tabela, int id) {
    int indice = hash(id, tabela->tamanho);

    tabela->buckets[indice] =
        removerLista(tabela->buckets[indice], id);

    tabela->quantidade--;
}

// Rehash da tabela: cria uma tabela maior e reinserir todos os elementos
static void rehash(HashTable* tabela) {
    int novoTamanho = tabela->tamanho * 2 + 1; // Novo tamanho (preferir primo)

    HashTable* novaTabela = criarTabela(novoTamanho);

    // Percorre cada bucket antigo
    for (int i = 0; i < tabela->tamanho; i++) {
        Transacao* atual = tabela->buckets[i];

        while (atual != NULL) {
            // Insere na nova tabela (rehash)
            inserirHash(novaTabela,
                        atual->id,
                        atual->tipo,
                        atual->valor,
                        atual->categoria);

            atual = atual->prox;
        }
    }

    // Libera listas antigas
    for (int i = 0; i < tabela->tamanho; i++)
        liberarLista(tabela->buckets[i]);

    free(tabela->buckets);

    // Substitui os dados antigos pelos novos
    tabela->buckets = novaTabela->buckets;
    tabela->tamanho = novaTabela->tamanho;
    tabela->quantidade = novaTabela->quantidade;

    free(novaTabela); // Libera estrutura temporária
}

// Libera toda a tabela hash
void liberarHash(HashTable* tabela) {
    for (int i = 0; i < tabela->tamanho; i++)
        liberarLista(tabela->buckets[i]);

    free(tabela->buckets);
    free(tabela);
}
