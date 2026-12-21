#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

Head *criaLista(void)
{
    Head *lista = malloc(sizeof *lista);
    if (lista != NULL)
        lista->pFirst = NULL;
    return lista;
}

int listaVazia(Head *lista)
{
    return lista == NULL || lista->pFirst == NULL;
}

int inserirInicio(Head *lista, Info dado)
{
    if (lista == NULL)
        return 0;
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return 0;
    *novo = (No){.info = dado, .prox = lista->pFirst};
    lista->pFirst = novo;
    return 1;
}

int inserirFinal(Head *lista, Info dado)
{
    if (lista == NULL)
        return 0;
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return 0;
    *novo = (No){.info = dado, .prox = NULL};

    No **atual = &lista->pFirst;
    while (*atual != NULL)
        atual = &(*atual)->prox;
    *atual = novo;
    return 1;
}

int buscar(Head *lista, int valor, Info *resultado)
{
    if (lista == NULL)
        return 0;
    for (No *atual = lista->pFirst; atual != NULL; atual = atual->prox) {
        if (atual->info.valor == valor) {
            if (resultado != NULL)
                *resultado = atual->info;
            return 1;
        }
    }
    return 0;
}

int removerInicio(Head *lista)
{
    if (listaVazia(lista))
        return 0;
    No *atual = lista->pFirst;
    lista->pFirst = atual->prox;
    free(atual);
    return 1;
}

int removerFinal(Head *lista)
{
    if (listaVazia(lista))
        return 0;

    No **atual = &lista->pFirst;
    while ((*atual)->prox != NULL)
        atual = &(*atual)->prox;

    free(*atual);
    *atual = NULL;
    return 1;
}

void imprimirLista(Head *lista)
{
    if (lista != NULL) {
        for (No *atual = lista->pFirst; atual != NULL; atual = atual->prox)
            printf("%d ", atual->info.valor);
    }
    putchar('\n');
}

void liberaLista(Head *lista)
{
    if (lista == NULL)
        return;
    while (removerInicio(lista))
        ;
    free(lista);
}
