"""
Algoritmo: Insertion Sort


    - Complexidade de Tempo:
        * Melhor caso: O(n) -> Lista já ordenada (apenas 1 comparação por item).
        * Caso médio:  O(n²) -> Elementos em ordem aleatória.
        * Pior caso:   O(n²) -> Lista totalmente invertida (ordem decrescente).

"""


def insertion_sort(lista: list) -> list:
    # Começa do índice 1 (2º item), pois o índice 0 sozinho já está "ordenado"
    for i in range(1, len(lista)):
        mao = lista[i]  # Pega o número atual na "mão" para encaixar
        j = i - 1       # Aponta para o vizinho imediatamente à esquerda

        # Vai andando para trás enquanto não chegar no início (j >= 0)
        # e enquanto o número de trás for MAIOR que o número na mão
        while j >= 0 and lista[j] > mao:
            lista[j + 1] = lista[j]  # Empurra o número maior uma casa para a direita
            j -= 1                   # Anda uma casa para trás

        # Achou alguém menor (ou chegou no início): encaixa o número da mão na vaga
        lista[j + 1] = mao

    return lista

if __name__ == "__main__":
    numeros = [9, 4, 7, 2, 5]
    print("Antes: ", numeros)

    insertion_sort(numeros)

    print("Depois:", numeros)