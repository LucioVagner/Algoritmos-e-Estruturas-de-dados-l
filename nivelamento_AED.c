#include<stdio.h>
#include<stdlib.h>

typedef struct Produto{

    char nome[20];
    float valor;
    int quantidade;
    float valor_total;

}Produto;

void menu(int *opcao);
void cadastrarProduto(Produto *produto);
void exbirRelatorio(Produto *produto);

int main(){

    int opcao = -1;

    menu(&opcao);


    return 0;
}
void cadastrarProduto(Produto *produto){
        getchar();

    printf("Insira o nome do produto:");
       fgets(produto->nome, 20, stdin);
    printf("Qual o valor do produto ?:");
        scanf("%f", &produto->valor);
    printf("Qual a quantidade que você quer armazenar deste produto?:");
        scanf("%d", &produto->quantidade);

    produto->valor_total = produto->quantidade * produto->valor;

    return;
}


void menu(int *opcao){
    Produto *produto = NULL;
    int cont = 0;
    do{

    printf("###### CONTROLE DE ESTOQUE ######\n");
    printf("1- Adicionar produtos\n");
    printf("2- Listas produtos\n");
    printf("0- Sair\n");
    scanf("%d",opcao);

   switch(*opcao){
        case 1:
             if(produto == NULL)
                produto =(Produto*) malloc(sizeof(Produto));
             else
                 produto = (Produto*) realloc(produto, (cont + 1) * sizeof(Produto));
             cadastrarProduto(&produto[cont]);
             cont++;
                break;
   case 2:
       for(int c = 0; c<cont; c++){
           exbirRelatorio(&produto[c]);
       }
       break;

    case 0:
            printf("Encerrando...");
            free(produto);
            return;

}
    }while(opcao != 0);


}

void exbirRelatorio(Produto *produto){
    printf("==============================\n");
    printf("Nome: %s", produto->nome);
    printf("Valor: %.2f\n", produto->valor);
    printf("Quantidade: %d\n", produto->quantidade);
    printf("Valor total: %.2f\n", produto->valor_total);
    printf("==============================\n");
}
