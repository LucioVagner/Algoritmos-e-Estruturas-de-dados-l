#ifndef LISTA_H
#define LISTA_H

typedef struct {
    int valor;
} Info;

typedef struct No {
    struct No *prox;
    Info info;
} No;

typedef struct {
    No *pFirst;
} Head;

Head *criaLista(void);
int listaVazia(Head *lista);
int inserirInicio(Head *lista, Info dado);
int inserirFinal(Head *lista, Info dado);
int removerInicio(Head *lista);
int removerFinal(Head *lista);
int buscar(Head *lista, int valor, Info *resultado);
void imprimirLista(Head *lista);
void liberaLista(Head *lista);

#endif
