def _descer(lista, raiz, fim):
    while 2 * raiz + 1 < fim:
        filho = 2 * raiz + 1
        if filho + 1 < fim and lista[filho] < lista[filho + 1]:
            filho += 1
        if not lista[raiz] < lista[filho]:
            break
        lista[raiz], lista[filho] = lista[filho], lista[raiz]
        raiz = filho


def heap_sort(lista: list) -> list:
    n = len(lista)
    for raiz in range(n // 2 - 1, -1, -1):
        _descer(lista, raiz, n)

    for fim in range(n - 1, 0, -1):
        lista[0], lista[fim] = lista[fim], lista[0]
        _descer(lista, 0, fim)
    return lista
