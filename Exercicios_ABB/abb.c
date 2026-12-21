#include <stdio.h>
#include <stdlib.h>
#include "abb.h"

Node *create_node(int value)
{
    Node *node = malloc(sizeof *node);
    if (node != NULL)
        *node = (Node){.value = value, .left = NULL, .right = NULL};
    return node;
}

Node *insert(Node *root, int value)
{
    if (root == NULL)
        return create_node(value);

    if (value < root->value)
        root->left = insert(root->left, value);
    else if (value > root->value)
        root->right = insert(root->right, value);

    return root;
}

Node *insert_node(Node *root, int value)
{
    return insert(root, value);
}

Node *search(Node *root, int target)
{
    while (root != NULL && root->value != target)
        root = target < root->value ? root->left : root->right;
    return root;
}

void print_in_order(Node *root)
{
    if (root == NULL)
        return;
    print_in_order(root->left);
    printf("%d ", root->value);
    print_in_order(root->right);
}

Node *inverter(Node *root)
{
    if (root == NULL)
        return NULL;

    Node *esq = inverter(root->left);
    Node *dir = inverter(root->right);
    root->left = dir;
    root->right = esq;
    return root;
}

int height(Node *root)
{
    if (root == NULL)
        return -1;
    int esq = height(root->left);
    int dir = height(root->right);
    return 1 + (esq > dir ? esq : dir);
}

int identicas(Node *a, Node *b)
{
    if (a == NULL || b == NULL)
        return a == b;
    return a->value == b->value &&
           identicas(a->left, b->left) &&
           identicas(a->right, b->right);
}

void liberar_arvore(Node *root)
{
    if (root == NULL)
        return;
    liberar_arvore(root->left);
    liberar_arvore(root->right);
    free(root);
}
