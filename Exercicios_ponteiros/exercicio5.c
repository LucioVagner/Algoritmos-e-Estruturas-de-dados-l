/* Implemente uma função void inverter(int *v, int n) que receba um vetor
de inteiros e seu tamanho e inverta a ordem de seus elementos */

#include <stdio.h>


void inverter(int *v, int n);


int main(){

    int vetor[5] = {1,2,3,4,5};
    int tamanho = 5;
    for(int c = 0; c< tamanho; c++){
        printf("%d ", vetor[c]);
    }

    int *v = vetor;
    printf("\n");
    inverter(v,tamanho);

    for(int c = 0; c< tamanho; c++){
        printf("%d ", v[c]);
    }
}

void inverter(int *v, int n) {
        int aux;
       int cont = n/2;
        for(int c =0; c<cont; c++){
            aux = v[c];
            v[c]= v[n-c-1];
            v[n-c-1] = aux;
        }
}
