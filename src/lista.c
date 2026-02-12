#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

// Inserir no início da lista encadeada
Transacao* inserirLista(Transacao* lista, int id, char* tipo, float valor, char* categoria) {
    Transacao* nova = malloc(sizeof(Transacao));  // Aloca memória para a nova transação

    nova->id = id;
    strcpy(nova->tipo, tipo);
    nova->valor = valor;
    strcpy(nova->categoria, categoria);

    nova->prox = lista;  // Aponta para o antigo início da lista
    return nova;         // Nova cabeça da lista
}

// Buscar uma transação pelo ID
Transacao* buscarLista(Transacao* lista, int id) {
    while (lista != NULL) {
        if (lista->id == id)
            return lista;  // Encontrou
        lista = lista->prox;  // Avança para o próximo nó
    }
    return NULL;  // Não encontrou
}

// Remover uma transação pelo ID
Transacao* removerLista(Transacao* lista, int id) {
    Transacao* atual = lista;
    Transacao* anterior = NULL;

    while (atual != NULL) {
        if (atual->id == id) {
            if (anterior == NULL)
                lista = atual->prox;   // Removendo a primeira posição
            else
                anterior->prox = atual->prox; // Remove do meio/fim

            free(atual);  // Libera memória do nó removido
            return lista; // Retorna a nova cabeça da lista
        }
        anterior = atual;
        atual = atual->prox;
    }
    return lista; // Se não encontrou, retorna lista original
}

// Libera toda a lista
void liberarLista(Transacao* lista) {
    Transacao* temp;
    while (lista != NULL) {
        temp = lista;
        lista = lista->prox;
        free(temp);  // Libera cada nó
    }
}
