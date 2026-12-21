#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Produto {
    char nome[80];
    float valor;
    int quantidade;
    float valor_total;
} Produto;

static int ler_linha(const char *prompt, char *buffer, size_t tamanho)
{
    fputs(prompt, stdout);
    if (fgets(buffer, tamanho, stdin) == NULL)
        return 0;
    size_t n = strcspn(buffer, "\n");
    if (buffer[n] == '\n') {
        buffer[n] = '\0';
        return 1;
    }
    if (feof(stdin))
        return 1;
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    return 0;
}

static int ler_inteiro(const char *prompt, int *saida)
{
    char buffer[80], *fim;
    if (!ler_linha(prompt, buffer, sizeof buffer))
        return 0;
    errno = 0;
    long valor = strtol(buffer, &fim, 10);
    if (errno || fim == buffer || *fim != '\0' || valor < 0 || valor > INT_MAX)
        return 0;
    *saida = (int)valor;
    return 1;
}

static int ler_preco(float *saida)
{
    char buffer[80], *fim;
    if (!ler_linha("Valor unitário: ", buffer, sizeof buffer))
        return 0;
    errno = 0;
    float valor = strtof(buffer, &fim);
    if (errno || fim == buffer || *fim != '\0' || !isfinite(valor) || valor < 0)
        return 0;
    *saida = valor;
    return 1;
}

static int cadastrarProduto(Produto *produto)
{
    if (!ler_linha("Nome: ", produto->nome, sizeof produto->nome) ||
        produto->nome[0] == '\0' || !ler_preco(&produto->valor) ||
        !ler_inteiro("Quantidade: ", &produto->quantidade))
        return 0;
    produto->valor_total = produto->quantidade * produto->valor;
    return isfinite(produto->valor_total);
}

static void exibirRelatorio(const Produto *produto)
{
    printf("%s | R$ %.2f | %d unidades | total R$ %.2f\n",
           produto->nome, produto->valor, produto->quantidade, produto->valor_total);
}

int main(void)
{
    Produto *produtos = NULL;
    size_t cont = 0;

    for (;;) {
        int opcao;
        puts("\nCONTROLE DE ESTOQUE\n1 - Adicionar produto\n2 - Listar produtos\n0 - Sair");
        if (!ler_inteiro("Opção: ", &opcao)) {
            if (feof(stdin))
                break;
            puts("Opção inválida.");
            continue;
        }
        if (opcao == 0)
            break;
        if (opcao == 2) {
            for (size_t i = 0; i < cont; i++)
                exibirRelatorio(&produtos[i]);
        } else if (opcao == 1) {
            Produto novo;
            if (!cadastrarProduto(&novo)) {
                puts("Dados inválidos.");
                continue;
            }
            Produto *memoria = realloc(produtos, (cont + 1) * sizeof *produtos);
            if (memoria == NULL) {
                puts("Não foi possível adicionar o produto.");
                break;
            }
            produtos = memoria;
            produtos[cont++] = novo;
        } else {
            puts("Opção inválida.");
        }
    }
    free(produtos);
    return 0;
}
