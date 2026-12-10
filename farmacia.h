#ifndef FARMACIA_H
#define FARMACIA_H

#define ARQUIVO_ESTOQUE "estoque_farma.bin"
#define MAX_TEXTO 100

typedef struct {
    int id;
    char nome[MAX_TEXTO];
    char principioAtivo[MAX_TEXTO];
    char tarja[30];
    int quantidade;
} Medicamento;

Medicamento* carregarEstoque(int *total);
void salvarEstoque(Medicamento *estoque, int total);
Medicamento* cadastrarMedicamento(Medicamento *estoque, int *total);
void listarEstoque(Medicamento *estoque, int total);
void buscarMedicamento(Medicamento *estoque, int total);
void movimentarEstoque(Medicamento *estoque, int total, int entrada);
void liberarMemoria(Medicamento *estoque);

#endif
