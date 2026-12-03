def insertion_sort(lista: list) -> list:
    # Começa do índice 1, pois o elemento do índice 0 já forma uma sublista ordenada de 1 item
    for i in range(1, len(lista)):
        chave = lista[i]  # Elemento atual que será inserido na parte ordenada
        j = i - 1         # Aponta para o último elemento da parte já ordenada à esquerda

        # Recua para a esquerda enquanto não chegar ao início da lista (j >= 0)
        # e enquanto os elementos forem maiores que a 'chave'.
        # A ordem 'j >= 0' antes de 'lista[j]' evita acessar índice negativo inválido.
        while j >= 0 and lista[j] > chave:
            lista[j + 1] = lista[j]  # Empurra o elemento maior uma casa para a direita
            j -= 1                   

        # O laço parou porque j virou -1 (início da lista) ou lista[j] <= chave.
        
        lista[j + 1] = chave

    return lista