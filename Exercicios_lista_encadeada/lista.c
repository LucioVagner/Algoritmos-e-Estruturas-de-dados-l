#include <stdio.h>
#include<stdlib.h>
#include "lista.h"





Head *criaLista(){

    Head *l = (Head*) malloc(sizeof(Head));
     l->pFirst = NULL;

     return l;

};
int listaVazia(Head *lista){

    if(lista->pFirst == NULL){
        printf("Lista vazia");
        return 1;
    }
    return 0;
};

void inserirInicio(Head *lista, Info dado){
      
    No *l = (No*) malloc(sizeof(No));

    l->info = dado;
    l->prox = lista->pFirst;
    lista->pFirst = l;

}

void inserirFinal(Head *lista, Info dado){

    No *l = (No*) malloc(sizeof(No));

    l->info = dado;
    l->prox = NULL;

    No *atual = lista->pFirst;

    if(lista->pFirst == NULL){
        lista->pFirst = l;
               return;
    }
    else{    

        while(atual->prox != NULL){
         
        atual = atual->prox;
    }
    atual->prox = l;
}
}

int buscar(Head *lista, int valor, Info *resultado){


    if(listaVazia(lista) == 1){
        printf("Valor não encontrado");
        return 0;
    }

    No* aux = lista->pFirst;

        while(aux!= NULL){

            if(aux->info.valor == valor){
                printf("Valor encontrado!");
                *resultado = aux->info;
                    return 1;
            }
            aux = aux->prox;
        }

        printf("valor não encontrado!");
            return 0;
}

int removerInicio(Head *lista){


    if(lista->pFirst == NULL){
        printf("lista vazia");
        return 0;
    }

    No *atual = lista->pFirst;
    No *l = atual->prox; 
    free(atual);

    lista->pFirst = l;

    return 1;
}

int removerFinal(Head *lista){

    if(listaVazia(lista) == 1)
        return 0;

    int cont = 0;

    No* anterior = lista->pFirst;
    No* atual = lista->pFirst;

    while(atual->prox != NULL){
        anterior = atual;
        atual = atual->prox;
        cont ++;

    } 
    anterior->prox = NULL;
    free(atual);
    if(cont == 0)
        lista->pFirst = NULL;
    return 1;
}


void liberaLista(Head *lista){

    if(listaVazia(lista) ==1){
        free(lista);
        return;
    }
    No *aux = lista->pFirst;
    No* atual = lista->pFirst;

    while(atual!= NULL){
        aux = atual->prox;
        free(atual);
        atual = aux;
    }
    free(aux);
    free(lista);

}





