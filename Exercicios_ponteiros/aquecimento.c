#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct{

    int id;
    char descricao[50];
    int status;

}Tarefa;

Tarefa* criar_tarefa(int id, const char* desc);
void concluir_tarefa(Tarefa *t);

int main(){

    Tarefa *t1 = criar_tarefa(1, "Configurar o ambiente Linux");

        printf("Status inicial: %d\n", t1->status);



        concluir_tarefa(t1);

        printf("Status apos conclusao: %d\n", t1->status);


        free(t1);

}


Tarefa* criar_tarefa(int id, const char* desc){

    Tarefa *nova = malloc(sizeof(Tarefa));

    if (nova != NULL){
        nova->id = id;
        strcpy(nova->descricao, desc);
        nova->status = 0;
    }
    return nova;

}

void concluir_tarefa(Tarefa *t){

    t->status = 1;


}
