#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>

typedef struct PilhaNo PilhaNo;

typedef struct {
    PilhaNo *topo;
} Pilha;

void pilha_init(Pilha *pilha);
bool pilha_vazia(const Pilha *pilha);
bool pilha_push(Pilha *pilha, int valor);
bool pilha_pop(Pilha *pilha, int *valor);
bool pilha_peek(const Pilha *pilha, int *valor);
void pilha_limpar(Pilha *pilha);

#endif
