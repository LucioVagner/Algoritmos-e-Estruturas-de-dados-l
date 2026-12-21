#include <assert.h>
#include <stdio.h>
#include "../Exercicios_ABB/abb.h"
#include "../Exercicios_lista_encadeada/lista.h"
#include "../Exercicios_PIlha/pilha.h"

static void test_abb(void)
{
    Node *root = NULL;
    assert(height(root) == -1);
    assert(inverter(root) == NULL);
    assert(search(root, 2) == NULL);

    int valores[] = {5, 3, 8, 1, 4, 7, 9};
    Node *outra = NULL;
    for (size_t i = 0; i < sizeof valores / sizeof valores[0]; ++i) {
        root = insert(root, valores[i]);
        outra = insert_node(outra, valores[i]);
        assert(root != NULL && outra != NULL);
    }

    assert(height(root) == 2);
    assert(search(root, 1)->value == 1);
    assert(search(root, 6) == NULL);
    assert(identicas(root, outra));
    assert(insert(root, 5) == root);
    assert(identicas(root, outra));
    inverter(root);
    assert(root->left->value == 8 && root->right->value == 3);
    assert(!identicas(root, outra));
    inverter(root);
    assert(identicas(root, outra));
    liberar_arvore(root);
    liberar_arvore(outra);
}

static void test_lista(void)
{
    Head *lista = criaLista();
    Info resultado;
    assert(lista != NULL && listaVazia(lista));
    assert(!removerFinal(lista));
    assert(!removerInicio(lista));
    assert(inserirInicio(lista, (Info){2}));
    assert(inserirInicio(lista, (Info){1}));
    assert(inserirFinal(lista, (Info){3}));
    assert(lista->pFirst->info.valor == 1);
    assert(lista->pFirst->prox->info.valor == 2);
    assert(buscar(lista, 3, &resultado) && resultado.valor == 3);
    assert(!buscar(lista, 4, &resultado));
    assert(removerFinal(lista));
    assert(removerInicio(lista));
    assert(removerFinal(lista));
    assert(listaVazia(lista));
    assert(!removerFinal(lista));
    assert(inserirFinal(lista, (Info){10}));
    liberaLista(lista);
}

static void test_pilha(void)
{
    Pilha pilha;
    int resultado;
    pilha_init(&pilha);
    assert(pilha_vazia(&pilha));
    assert(!pilha_pop(&pilha, &resultado));
    assert(!pilha_peek(&pilha, &resultado));
    assert(pilha_push(&pilha, 10));
    assert(pilha_push(&pilha, 20));
    assert(pilha_peek(&pilha, &resultado) && resultado == 20);
    assert(pilha_pop(&pilha, &resultado) && resultado == 20);
    assert(pilha_pop(&pilha, &resultado) && resultado == 10);
    assert(pilha_vazia(&pilha));
    assert(pilha_push(&pilha, -1));
    pilha_limpar(&pilha);
    assert(pilha_vazia(&pilha));
}

int main(void)
{
    test_abb();
    test_lista();
    test_pilha();
    puts("ABB, lista e pilha: testes aprovados.");
    return 0;
}
