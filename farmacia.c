#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "farmacia.h"

Medicamento* carregarEstoque(int *total) {
    FILE *fp = fopen(ARQUIVO_ESTOQUE, "rb");
    if (fp == NULL) {
        *total = 0;
        return NULL;
    }

    fread(total, sizeof(int), 1, fp);
    if (*total <= 0) {
        *total = 0;
        fclose(fp);
        return NULL;
    }

    Medicamento *estoque = malloc((*total) * sizeof(Medicamento));
    if (estoque == NULL) {
        printf("Erro ao alocar memoria.\n");
        fclose(fp);
        return NULL;
    }

    fread(estoque, sizeof(Medicamento), *total, fp);
    fclose(fp);
    return estoque;
}

void salvarEstoque(Medicamento *estoque, int total) {
    FILE *fp = fopen(ARQUIVO_ESTOQUE, "wb");
    if (fp == NULL) {
        printf("Erro ao salvar arquivo.\n");
        return;
    }

    fwrite(&total, sizeof(int), 1, fp);
    if (total > 0) {
        fwrite(estoque, sizeof(Medicamento), total, fp);
    }
    fclose(fp);
}

Medicamento* cadastrarMedicamento(Medicamento *estoque, int *total) {
    estoque = realloc(estoque, (*total + 1) * sizeof(Medicamento));
    if (estoque == NULL) {
        printf("Erro ao aumentar memoria.\n");
        return NULL;
    }

    int i = *total;
    if (i == 0) {
        estoque[i].id = 1;
    } else {
        estoque[i].id = estoque[i - 1].id + 1;
    }

    printf("\n--- NOVO MEDICAMENTO (ID %d) ---\n", estoque[i].id);
    printf("Nome comercial: ");
    scanf(" %99[^\n]", estoque[i].nome);

    printf("Principio ativo: ");
    scanf(" %99[^\n]", estoque[i].principioAtivo);

    printf("Tarja (Livre, Vermelha, Preta): ");
    scanf(" %29[^\n]", estoque[i].tarja);

    printf("Quantidade inicial: ");
    scanf("%d", &estoque[i].quantidade);

    *total = *total + 1;
    salvarEstoque(estoque, *total);
    printf("Medicamento cadastrado!\n");
    return estoque;
}

void listarEstoque(Medicamento *estoque, int total) {
    if (total == 0) {
        printf("\nEstoque vazio.\n");
        return;
    }

    printf("\n=== ESTOQUE DA FARMACIA ===\n");
    for (int i = 0; i < total; i++) {
        printf("ID %d | %s (%s) | Tarja: %s | Qtd: %d",
               estoque[i].id,
               estoque[i].nome,
               estoque[i].principioAtivo,
               estoque[i].tarja,
               estoque[i].quantidade);

        if (estoque[i].quantidade < 5) {
            printf(" [ESTOQUE BAIXO]");
        }
        printf("\n");
    }
}

void buscarMedicamento(Medicamento *estoque, int total) {
    if (total == 0) {
        printf("\nNenhum medicamento cadastrado.\n");
        return;
    }

    char termo[MAX_TEXTO];
    int achou = 0;

    printf("\nBuscar por nome ou principio ativo: ");
    scanf(" %99[^\n]", termo);

    for (int i = 0; i < total; i++) {
        if (strstr(estoque[i].nome, termo) != NULL ||
            strstr(estoque[i].principioAtivo, termo) != NULL) {
            printf("ID %d: %s (%s) - Qtd: %d\n",
                   estoque[i].id,
                   estoque[i].nome,
                   estoque[i].principioAtivo,
                   estoque[i].quantidade);
            achou = 1;
        }
    }

    if (achou == 0) {
        printf("Nada encontrado para '%s'.\n", termo);
    }
}

void movimentarEstoque(Medicamento *estoque, int total, int entrada) {
    if (total == 0) {
        printf("\nEstoque vazio.\n");
        return;
    }

    int id, qtd;
    printf("\nID do medicamento: ");
    scanf("%d", &id);

    for (int i = 0; i < total; i++) {
        if (estoque[i].id == id) {
            printf("Quantidade: ");
            scanf("%d", &qtd);

            if (qtd <= 0) {
                printf("Quantidade invalida.\n");
                return;
            }

            if (entrada == 1) {
                estoque[i].quantidade += qtd;
                printf("Entrada registrada! Novo saldo: %d\n", estoque[i].quantidade);
            } else {
                if (qtd > estoque[i].quantidade) {
                    printf("Saldo insuficiente!\n");
                    return;
                }
                estoque[i].quantidade -= qtd;
                printf("Saida registrada! Novo saldo: %d\n", estoque[i].quantidade);
            }

            salvarEstoque(estoque, total);
            return;
        }
    }

    printf("ID nao encontrado.\n");
}

void liberarMemoria(Medicamento *estoque) {
    if (estoque != NULL) {
        free(estoque);
    }
}
