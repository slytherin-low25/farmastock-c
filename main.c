#include <stdio.h>
#include "farmacia.h"

int main(void) {
    int total = 0;
    int opcao;

    Medicamento *estoque = carregarEstoque(&total);

    do {
        printf("\n=== FARMASTOCK-C ===\n");
        printf("1. Cadastrar medicamento\n");
        printf("2. Listar estoque\n");
        printf("3. Buscar medicamento\n");
        printf("4. Registrar entrada\n");
        printf("5. Registrar saida\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                estoque = cadastrarMedicamento(estoque, &total);
                break;
            case 2:
                listarEstoque(estoque, total);
                break;
            case 3:
                buscarMedicamento(estoque, total);
                break;
            case 4:
                movimentarEstoque(estoque, total, 1);
                break;
            case 5:
                movimentarEstoque(estoque, total, 0);
                break;
            case 0:
                printf("\nEncerrando...\n");
                break;
            default:
                printf("\nOpcao invalida.\n");
        }
    } while (opcao != 0);

    liberarMemoria(estoque);
    return 0;
}
