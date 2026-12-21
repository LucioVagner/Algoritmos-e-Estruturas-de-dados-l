def insertion_sort(lista: list) -> list:
    for i in range(1, len(lista)):
        chave = lista[i]
        j = i - 1
        while j >= 0 and chave < lista[j]:
            lista[j + 1] = lista[j]
            j -= 1
        lista[j + 1] = chave
    return lista


if __name__ == "__main__":
    numeros = [9, 4, 7, 2, 5]
    print("Antes:", numeros)
    print("Depois:", insertion_sort(numeros))
