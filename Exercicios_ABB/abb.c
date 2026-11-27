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