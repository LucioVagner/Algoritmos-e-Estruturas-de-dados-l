def merge_sort(lista: list) -> list:
    if len(lista) < 2:
        return lista

    meio = len(lista) // 2
    esquerda = merge_sort(lista[:meio])
    direita = merge_sort(lista[meio:])
    i = j = k = 0

    while i < len(esquerda) and j < len(direita):
        if direita[j] < esquerda[i]:
            lista[k] = direita[j]
            j += 1
        else:
            lista[k] = esquerda[i]
            i += 1
        k += 1

    lista[k:] = esquerda[i:] if i < len(esquerda) else direita[j:]
    return lista
