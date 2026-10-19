#include <stdio.h>
#include <stdlib.h>
#include "memoria.h"

void inicializar_gerenciador(GerenciadorMemoria *gm) {
    gm->capacidade = CAPACIDADE_INICIAL;
    gm->quantidade = 0;
    gm->proximo_id = 1;
    gm->blocos = (BlocoMemoria *)malloc(gm->capacidade * sizeof(BlocoMemoria));
    
    if (gm->blocos == NULL) {
        fprintf(stderr, "Erro crítico: Falha ao inicializar a estrutura do gerenciador.\n");
        exit(EXIT_FAILURE);
    }
}

int alocar_bloco(GerenciadorMemoria *gm, size_t tamanho) {
    if (tamanho == 0) {
        printf("Erro: O tamanho do bloco deve ser maior que zero.\n");
        return 0;
    }

    void *ptr = malloc(tamanho);
    if (ptr == NULL) {
        printf("Erro: Falha na alocação dinâmica de %zu bytes.\n", tamanho);
        return 0;
    }

    if (gm->quantidade >= gm->capacidade) {
        int nova_capacidade = gm->capacidade * 2;
        BlocoMemoria *temp = (BlocoMemoria *)realloc(gm->blocos, nova_capacidade * sizeof(BlocoMemoria));
        if (temp == NULL) {
            printf("Erro: Não foi possível expandir o vetor de registros.\n");
            free(ptr);
            return 0;
        }
        gm->blocos = temp;
        gm->capacidade = nova_capacidade;
    }

    int id_atribuido = gm->proximo_id++;
    gm->blocos[gm->quantidade].id = id_atribuido;
    gm->blocos[gm->quantidade].endereco = ptr;
    gm->blocos[gm->quantidade].tamanho = tamanho;
    gm->blocos[gm->quantidade].ocupado = 1;
    gm->quantidade++;

    printf("\nBloco alocado com sucesso!\n");
    printf("Identificador: %d\n", id_atribuido);
    printf("Endereço: %p\n", ptr);
    printf("Tamanho: %zu bytes\n", tamanho);
    printf("Estado: OCUPADO\n");

    return 1;
}

int liberar_bloco(GerenciadorMemoria *gm, int id) {
    for (int i = 0; i < gm->quantidade; i++) {
        if (gm->blocos[i].id == id) {
        
            if (gm->blocos[i].ocupado == 0) {
                printf("Erro: O bloco %d já está livre.\n", id);
                return 0;
            }

        
            free(gm->blocos[i].endereco);
            gm->blocos[i].endereco = NULL;
            gm->blocos[i].ocupado = 0;

            printf("Bloco %d liberado com sucesso.\n", id);
            return 1;
        }
    }

    printf("Erro: Bloco com identificador %d não encontrado.\n", id);
    return 0;
}

void exibir_estado_memoria(const GerenciadorMemoria *gm) {
    if (gm->quantidade == 0) {
        printf("\nNenhum bloco registrado até o momento.\n");
        return;
    }

    printf("\n%-6s %-18s %-14s %-10s\n", "ID", "ENDEREÇO", "TAMANHO", "ESTADO");
    printf("---------------------------------------------------\n");

    for (int i = 0; i < gm->quantidade; i++) {
        if (gm->blocos[i].ocupado) {
            printf("%-6d %-18p %-10zu bytes %-10s\n",
                   gm->blocos[i].id,
                   gm->blocos[i].endereco,
                   gm->blocos[i].tamanho,
                   "OCUPADO");
        } else {
            printf("%-6d %-18s %-10zu bytes %-10s\n",
                   gm->blocos[i].id,
                   "(liberado)",
                   gm->blocos[i].tamanho,
                   "LIVRE");
        }
    }
}

void exibir_resumo_memoria(const GerenciadorMemoria *gm) {
    int ocupados = 0;
    int livres = 0;
    size_t bytes_alocados = 0;

    for (int i = 0; i < gm->quantidade; i++) {
        if (gm->blocos[i].ocupado) {
            ocupados++;
            bytes_alocados += gm->blocos[i].tamanho;
        } else {
            livres++;
        }
    }

    printf("\nTotal de registros: %d\n", gm->quantidade);
    printf("Blocos ocupados: %d\n", ocupados);
    printf("Blocos livres: %d\n", livres);
    printf("Bytes atualmente alocados: %zu\n", bytes_alocados);
}

void finalizar_gerenciador(GerenciadorMemoria *gm) {
    printf("\nLiberando blocos restantes...\n");

    for (int i = 0; i < gm->quantidade; i++) {
        if (gm->blocos[i].ocupado && gm->blocos[i].endereco != NULL) {
            free(gm->blocos[i].endereco);
            gm->blocos[i].endereco = NULL;
            gm->blocos[i].ocupado = 0;
        }
    }

    
    if (gm->blocos != NULL) {
        free(gm->blocos);
        gm->blocos = NULL;
    }

    gm->quantidade = 0;
    gm->capacidade = 0;

    printf("Todos os recursos foram liberados.\n");
    printf("Programa encerrado.\n");
}