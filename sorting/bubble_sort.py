def bubble_sort(lista: list) -> list:
    n = len(lista)
    for i in range(n - 1):
        trocou = False
        for j in range(n - i - 1):
            if lista[j + 1] < lista[j]:
                lista[j], lista[j + 1] = lista[j + 1], lista[j]
                trocou = True
        if not trocou:
            break
    return lista


if __name__ == "__main__":
    numeros = [64, 34, 25, 12, 22, 11, 90]
    print("Antes:", numeros)
    print("Depois:", bubble_sort(numeros))
