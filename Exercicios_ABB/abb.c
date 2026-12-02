#include<stdio.h>
#include<stdlib.h>
#include  "abb.h"







Node* insert_node(Node* root, int value){


    if(root == NULL){        
        Node *new = malloc(sizeof(Node));

        new->value = value;
        new->left = NULL;
        new->right = NULL;

        

            return new;
    }

    if(value < root->value){
        root->left = insert_node(root->left, value);
    } 

    else if(value > root->value){
        root->right = insert_node(root->right, value);
    }

}

Node* search(Node* root, int target){

    if(root == NULL){
        return NULL;
    }

    if(root->value == target){
    
            return root;
    }
    if(target > root->value){
        return search(root->right, target);
    }

    return search(root->left, target);
}

void print_in_order(Node* root){

    if(root == NULL){
        return;
    }

     print_in_order(root->left);
     printf("%d", root->value);
     print_in_order(root->right);

}

Node* inverter(Node* root){
    
    if(root == NULL){
        return;
    }
    Node *esq = inverter(root->left);
    Node *dir = inverter(root->right);

    root->left = dir;
    root->right = esq;

    return root;

}
int height(Node* root){


    if(root == NULL){
        return -1;
    }

    int alt_esq = height(root->left);
    int alt_dir = height(root->right);

      if (alt_esq > alt_dir) {
        return 1 + alt_esq;
    } else {
        return 1 + alt_dir;
    }




}

int identicas(Node* a, Node* b){


    if(a == NULL && b == NULL){
        return 1;
    }

     if (a == NULL || b == NULL) {
        return 0;
    }

    if(a->value != b->value){
        return 0;
    }

    return identicas(a->left, b->left) && identicas(a->right, b->right);




}