#include <stdio.h>

void inverter(int *v, int n)
{
    for (int i = 0; i < n / 2; ++i) {
        int aux = v[i];
        v[i] = v[n - i - 1];
        v[n - i - 1] = aux;
    }
}

int main(void)
{
    int vetor[] = {1, 2, 3, 4, 5};
    int tamanho = sizeof vetor / sizeof vetor[0];

    for (int i = 0; i < tamanho; ++i)
        printf("%d ", vetor[i]);
    putchar('\n');

    inverter(vetor, tamanho);

    for (int i = 0; i < tamanho; ++i)
        printf("%d ", vetor[i]);
    putchar('\n');
    return 0;
}
