# Algoritmos e Estruturas de Dados

**Computer Engineering — UFPel**

Implementações e exercícios da disciplina de Algoritmos e Estruturas de Dados I, com foco em ordenação, análise de complexidade, gerenciamento de memória e estruturas dinâmicas.

**English:** A study repository featuring six sorting algorithms in Python, a reproducible performance benchmark, and C implementations of a binary search tree, linked list and stack.

## Ordenação em Python

As funções recebem uma lista, ordenam seus elementos em ordem crescente e devolvem a própria lista. As implementações não usam a ordenação nativa para realizar o algoritmo.

| Algoritmo | Melhor caso | Caso médio | Pior caso | Memória auxiliar | Estável |
|---|---|---|---|---|---|
| [Bubble Sort](sorting/bubble_sort.py) | O(n) | O(n²) | O(n²) | O(1) | Sim |
| [Selection Sort](sorting/selection_sort.py) | O(n²) | O(n²) | O(n²) | O(1) | Não |
| [Insertion Sort](sorting/insertion_sort.py) | O(n) | O(n²) | O(n²) | O(1) | Sim |
| [Merge Sort](sorting/merge_sort.py) | O(n log n) | O(n log n) | O(n log n) | O(n) | Sim |
| [Quick Sort](sorting/quick_sort.py) | O(n)* | O(n log n) | O(n²) | O(log n) | Não |
| [Heap Sort](sorting/heap_sort.py) | O(n)* | O(n log n) | O(n log n) | O(1) | Não |

\* Nas implementações de Quick Sort com partição em três vias e Heap Sort com parada antecipada, entradas com todos os elementos iguais resultam em tempo linear. Para elementos distintos e partições equilibradas, Quick Sort leva O(n log n); Heap Sort usualmente também leva O(n log n).

### Exemplo

```python
from sorting import quick_sort, merge_sort

values = [19, 4, -3, 4, 10]
print(quick_sort(values))  # [-3, 4, 4, 10, 19]
```

## Benchmark

O desempenho é comparado em listas aleatórias, ordenadas, invertidas e com muitos valores repetidos. Cada combinação usa os mesmos dados para todos os algoritmos; a cópia de entrada e a validação do resultado são feitas fora da medição.

![Benchmark: tempo mediano de ordenação por tamanho e cenário, em escala logarítmica](reports/benchmark.png)

### Resultado registrado: 2.000 elementos aleatórios

| Algoritmo | Mediana (ms) |
|---|---:|
| Bubble Sort | 124,450 |
| Selection Sort | 51,688 |
| Insertion Sort | 59,446 |
| Merge Sort | 2,197 |
| Quick Sort | 2,258 |
| Heap Sort | 2,785 |
| `list.sort()` | 0,093 |

São 112 combinações medidas (7 algoritmos, 4 cenários, 4 tamanhos), com 5 repetições por combinação. O método utiliza `perf_counter_ns`, mediana das repetições e seed 42 para geração de dados. Todos os resultados são comparados com `sorted()` para verificar correção.

O resultado evidencia o crescimento quadrático de Bubble, Selection e Insertion em entradas aleatórias, enquanto os demais crescem muito mais lentamente. A ordenação nativa do Python é uma referência prática, não uma comparação de implementações equivalentes: ela é otimizada em código nativo.

Os tempos refletem uma execução em Python 3.12.16 em Linux e não são garantias universais. Consulte os [dados brutos](reports/benchmark.csv) e [metadados do ambiente](reports/benchmark.json).

### Reproduzir

Não são necessárias dependências externas para os algoritmos, testes e benchmark.

```bash
python3 -m unittest discover -s tests -v
python3 -m sorting.benchmark --sizes 100 500 1000 2000 --repeats 5
```

Para gerar novamente o gráfico:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements-plot.txt
python -m sorting.plot_benchmark
```

## Estruturas de dados em C

| Módulo | Operações |
|---|---|
| [Árvore binária de busca](Exercicios_ABB/) | Inserção, busca, percurso in-order, altura, espelhamento, comparação e liberação. |
| [Lista simplesmente encadeada](Exercicios_lista_encadeada/) | Inserção e remoção no início/final, busca, impressão e liberação. |
| [Pilha encadeada](Exercicios_PIlha/) | Push, pop, peek, verificação de pilha vazia e limpeza. |
| [Exercícios de ponteiros](Exercicios_ponteiros/) | Alocação dinâmica, alteração de estruturas e inversão de vetores. |
| [Nivelamento](nivelamento_AED.c) | Cadastro de produtos em memória, relatório e realocação dinâmica. |

A árvore de busca ignora duplicatas; espelhar a árvore altera sua ordenação, portanto a busca por propriedade de ABB só é válida antes do espelhamento ou após restaurá-la. Altura de árvore vazia é -1.

### Compilar e testar

Requer compilador C11 e GNU Make.

```bash
make test
make examples
./build/aquecimento
./build/inverter
./build/nivelamento
```

`make test` executa os testes Python e o programa C com assertivas para ABB, lista e pilha. `make examples` compila os três exercícios executáveis.

## Organização

```text
sorting/                    Implementações Python e benchmark
reports/                    CSV, metadados e visualização
tests/                      Testes Python e C
Exercicios_ABB/             Árvore binária de busca
Exercicios_lista_encadeada/ Lista encadeada
Exercicios_PIlha/           Pilha
Exercicios_ponteiros/       Exercícios de ponteiros
nivelamento_AED.c           Exercício de alocação e cadastro
Makefile                    Compilação e testes
```

Os PDFs e enunciados originais permanecem como material de estudo; os executáveis agora são gerados na pasta `build/` e não fazem parte do código-fonte.

## Escopo

Repositório didático, não uma biblioteca de ordenação otimizada para produção. As implementações priorizam clareza e comparação de algoritmos. A validação foi realizada em Python 3.12 e GCC 14 no Linux.

**Lúcio Vagner** — Engenharia de Computação, Universidade Federal de Pelotas.
