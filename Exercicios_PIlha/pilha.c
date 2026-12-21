#include <stdlib.h>
#include "pilha.h"

struct PilhaNo {
    int valor;
    PilhaNo *prox;
};

void pilha_init(Pilha *pilha)
{
    pilha->topo = NULL;
}

bool pilha_vazia(const Pilha *pilha)
{
    return pilha->topo == NULL;
}

bool pilha_push(Pilha *pilha, int valor)
{
    PilhaNo *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return false;
    *novo = (PilhaNo){.valor = valor, .prox = pilha->topo};
    pilha->topo = novo;
    return true;
}

bool pilha_peek(const Pilha *pilha, int *valor)
{
    if (pilha_vazia(pilha))
        return false;
    if (valor != NULL)
        *valor = pilha->topo->valor;
    return true;
}

bool pilha_pop(Pilha *pilha, int *valor)
{
    if (!pilha_peek(pilha, valor))
        return false;
    PilhaNo *antigo = pilha->topo;
    pilha->topo = antigo->prox;
    free(antigo);
    return true;
}

void pilha_limpar(Pilha *pilha)
{
    while (pilha_pop(pilha, NULL))
        ;
}
