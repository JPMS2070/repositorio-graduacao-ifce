#ifndef MEMORIA_H
#define MEMORIA_H

#include <stddef.h>

#define CAPACIDADE_INICIAL 10

typedef struct {
    int id;             
    void *endereco;     
    size_t tamanho;     
    int ocupado;        
} BlocoMemoria;

typedef struct {
    BlocoMemoria *blocos;
    int quantidade;       
    int capacidade;       
    int proximo_id;       
} GerenciadorMemoria;


void inicializar_gerenciador(GerenciadorMemoria *gm);
int alocar_bloco(GerenciadorMemoria *gm, size_t tamanho);
int liberar_bloco(GerenciadorMemoria *gm, int id);
void exibir_estado_memoria(const GerenciadorMemoria *gm);
void exibir_resumo_memoria(const GerenciadorMemoria *gm);
void finalizar_gerenciador(GerenciadorMemoria *gm);

#endif 