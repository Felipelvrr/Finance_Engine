# Finance Engine

## Introdução
O **Finance Engine** é um projeto em C que permite gerenciar transações financeiras de forma simples, utilizando uma **tabela hash com encadeamento** para armazenar e organizar os dados.  
O sistema lê um arquivo CSV contendo transações e oferece um **menu interativo no console** para inserir, buscar, remover, listar transações e calcular o resumo financeiro (receitas, despesas e saldo).  

Este projeto é ideal para estudo de **estruturas de dados**, **ponteiros**, **listas encadeadas** e **hash tables** em C, além de permitir extensões futuras, como integração com interfaces web ou Python.

---

## Funcionalidades implementadas até o momento
- Leitura de transações de um arquivo CSV (`dados.csv`)  
- Armazenamento em **tabela hash** com encadeamento simples  
- Menu interativo no console para:
  - Inserir novas transações
  - Buscar transações por ID
  - Remover transações por ID
  - Listar todas as transações
  - Mostrar resumo financeiro (total de receitas, despesas e saldo)
- Persistência automática das alterações no arquivo CSV
- Tratamento de linhas vazias e formatação incorreta no CSV

---

## Tecnologias e conceitos utilizados
- Linguagem **C**
- Estruturas de dados:
  - **Lista encadeada**
  - **Tabela hash** (com encadeamento e rehash)
- Manipulação de arquivos (`fopen`, `fclose`, `fgets`, `fprintf`)
- Funções de string (`strcmp`, `strcpy`, `fgets`)
- Conceitos de memória dinâmica (`malloc` e `free`)
- Modularização: múltiplos arquivos (`main.c`, `lista.c`, `hash.c`, `lista.h`, `hash.h`)  

---


---

## Como executar
1. Abra o terminal ou PowerShell na pasta `src/`  
2. Compile o projeto:

```powershell
gcc main.c lista.c hash.c -o programa.exe

Execute o programa: .\programa.exe

Utilize o menu para inserir, buscar, remover, listar transações e visualizar o resumo financeiro.
Todas as alterações são salvas automaticamente em data/dados.csv.