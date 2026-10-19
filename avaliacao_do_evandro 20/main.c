#include <stdio.h>
#include <stdlib.h>
#include "memoria.h"

// Função para limpar o buffer de entrada do teclado (evita loops infinitos no scanf)
static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(void) {
    GerenciadorMemoria gm;
    inicializar_gerenciador(&gm);

    int opcao = -1;

    do {
        printf("\n========== GERENCIADOR DE MEMÓRIA ==========\n");
        printf("1 - Alocar bloco de memória\n");
        printf("2 - Liberar bloco de memória\n");
        printf("3 - Exibir estado da memória\n");
        printf("4 - Exibir resumo da memória\n");
        printf("0 - Encerrar\n");
        printf("Escolha uma opção: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Erro: Opção inválida! Digite apenas números inteiros.\n");
            limpar_buffer();
            continue;
        }

        switch (opcao) {
            case 1: {
                long int tamanho_input;
                printf("Informe o tamanho do bloco em bytes: ");
                if (scanf("%ld", &tamanho_input) != 1 || tamanho_input <= 0) {
                    printf("Erro: Tamanho de bloco inválido. Informe um valor inteiro positivo.\n");
                } else {
                    alocar_bloco(&gm, (size_t)tamanho_input);
                }
                limpar_buffer();
                break;
            }
            case 2: {
                int id;
                printf("Informe o identificador do bloco: ");
                if (scanf("%d", &id) != 1 || id <= 0) {
                    printf("Erro: Identificador inválido.\n");
                } else {
                    liberar_bloco(&gm, id);
                }
                limpar_buffer();
                break;
            }
            case 3:
                exibir_estado_memoria(&gm);
                break;

            case 4:
                exibir_resumo_memoria(&gm);
                break;

            case 0:
                finalizar_gerenciador(&gm);
                break;

            default:
                printf("Opção inválida! Digite uma das opções do menu.\n");
                break;
        }

    } while (opcao != 0);

    return 0;
}