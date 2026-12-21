CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
PYTHON ?= python3

SOURCES = Exercicios_ABB/abb.c Exercicios_lista_encadeada/lista.c Exercicios_PIlha/pilha.c
HEADERS = Exercicios_ABB/abb.h Exercicios_lista_encadeada/lista.h Exercicios_PIlha/pilha.h

.PHONY: test test-python test-c clean

test: test-python test-c

test-python:
	$(PYTHON) -m unittest discover -s tests -v

test-c: build/test_structures
	./build/test_structures

build/test_structures: tests/test_structures.c $(SOURCES) $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) tests/test_structures.c $(SOURCES) -o $@

clean:
	rm -rf build

.PHONY: examples
examples: build/aquecimento build/inverter build/nivelamento

build/aquecimento: Exercicios_ponteiros/aquecimento.c
	mkdir -p build
	$(CC) $(CFLAGS) $< -o $@

build/inverter: Exercicios_ponteiros/exercicio5.c
	mkdir -p build
	$(CC) $(CFLAGS) $< -o $@

build/nivelamento: nivelamento_AED.c
	mkdir -p build
	$(CC) $(CFLAGS) $< -o $@
