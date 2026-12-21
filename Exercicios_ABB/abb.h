#ifndef ABB_H
#define ABB_H

typedef struct node {
    int value;
    struct node *left;
    struct node *right;
} Node;

Node *create_node(int value);
Node *insert(Node *root, int value);
Node *insert_node(Node *root, int value);
Node *search(Node *root, int target);
void print_in_order(Node *root);
int height(Node *root);
Node *inverter(Node *root);
int identicas(Node *a, Node *b);
void liberar_arvore(Node *root);

#endif
