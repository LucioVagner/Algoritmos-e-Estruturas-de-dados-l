def selection_sort(lista: list) -> list:
    for i in range(len(lista) - 1):
        menor = i
        for j in range(i + 1, len(lista)):
            if lista[j] < lista[menor]:
                menor = j
        if menor != i:
            lista[i], lista[menor] = lista[menor], lista[i]
    return lista


if __name__ == "__main__":
    numeros = [9, 4, 7, 2, 5]
    print("Antes:", numeros)
    print("Depois:", selection_sort(numeros))
