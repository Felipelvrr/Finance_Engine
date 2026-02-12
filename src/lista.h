#ifndef LISTA_H
#define LISTA_H

// Estrutura que representa uma transação
typedef struct Transacao {
    int id;                  // Identificador único da transação
    char tipo[20];           // Tipo: Receita ou Despesa
    float valor;             // Valor da transação
    char categoria[30];      // Categoria da transação (Salario, Internet, etc)
    struct Transacao* prox;  // Ponteiro para o próximo nó da lista (encadeamento)
} Transacao;

// Funções da lista encadeada
Transacao* inserirLista(Transacao* lista, int id, char* tipo, float valor, char* categoria);
Transacao* buscarLista(Transacao* lista, int id);
Transacao* removerLista(Transacao* lista, int id);
void liberarLista(Transacao* lista);

#endif
