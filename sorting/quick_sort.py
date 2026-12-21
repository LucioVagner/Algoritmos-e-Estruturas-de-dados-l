def quick_sort(lista: list) -> list:
    pilha = [(0, len(lista) - 1)]
    while pilha:
        inicio, fim = pilha.pop()
        if inicio >= fim:
            continue

        pivo = lista[(inicio + fim) // 2]
        esquerda, i, direita = inicio, inicio, fim

        while i <= direita:
            if lista[i] < pivo:
                lista[esquerda], lista[i] = lista[i], lista[esquerda]
                esquerda += 1
                i += 1
            elif pivo < lista[i]:
                lista[i], lista[direita] = lista[direita], lista[i]
                direita -= 1
            else:
                i += 1

        primeira = (inicio, esquerda - 1)
        segunda = (direita + 1, fim)
        if primeira[1] - primeira[0] < segunda[1] - segunda[0]:
            primeira, segunda = segunda, primeira
        if primeira[0] < primeira[1]:
            pilha.append(primeira)
        if segunda[0] < segunda[1]:
            pilha.append(segunda)
    return lista
