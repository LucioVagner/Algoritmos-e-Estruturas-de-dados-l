'''
Este arquivo implementa o algortimo Bubble Sort com para estudo
    Melhor caso: O(n) -> Lista já ordenada (requer flag de parada antecipada).
        * Caso médio:  O(n²) -> Elementos distribuídos aleatoriamente.
        * Pior caso:   O(n²) -> Lista ordenada de forma inversa.
'''

def bubble_sort(lista: list) -> list:
    n = len(lista)
    for i in range(n - 1):
        trocou = False
        for j in range(n - i - 1):
            if lista[j] > lista[j + 1]:
                lista[j], lista[j + 1] = lista[j + 1], lista[j]
                trocou = True
        if not trocou:
            break
    return lista

if __name__ == "__main__":
    numeros = [64, 34, 25, 12, 22, 11, 90]
    print("Antes:", numeros)
    
    bubble_sort(numeros)
    
    print("Depois:", numeros)

