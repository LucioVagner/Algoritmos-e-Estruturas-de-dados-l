#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char descricao[50];
    int status;
} Tarefa;

Tarefa *criar_tarefa(int id, const char *desc)
{
    Tarefa *nova = malloc(sizeof *nova);
    if (nova != NULL) {
        nova->id = id;
        snprintf(nova->descricao, sizeof nova->descricao, "%s", desc);
        nova->status = 0;
    }
    return nova;
}

void concluir_tarefa(Tarefa *t)
{
    t->status = 1;
}

int main(void)
{
    Tarefa *t1 = criar_tarefa(1, "Configurar o ambiente Linux");
    if (t1 == NULL)
        return EXIT_FAILURE;

    printf("Status inicial: %d\n", t1->status);
    concluir_tarefa(t1);
    printf("Status apos conclusao: %d\n", t1->status);
    free(t1);
    return 0;
}
