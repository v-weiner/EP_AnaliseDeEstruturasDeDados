# Indexador e Buscador de Palavras — AED I

## Descrição

Este projeto foi desenvolvido como parte do Exercício da matéria  Algoritmos e Estruturas de Dados I.

O objetivo é implementar um programa capaz de indexar palavras de arquivos de texto e realizar buscas eficientes, utilizando duas estruturas de dados diferentes: Lista Sequencial Ordenada e Árvore Binária de Busca.

## Funcionalidades

- Leitura e armazenamento do conteúdo de arquivos de texto.
- Indexação de palavras utilizando Lista Sequencial Ordenada ou Árvore Binária de Busca.
- Contabilização das ocorrências de cada palavra.
- Armazenamento das linhas em que cada palavra aparece.
- Busca de palavras sem percorrer o arquivo linha por linha.
- Contagem de comparações realizadas durante a construção do índice e nas operações de busca.
- Normalização de palavras, desconsiderando diferenças entre letras maiúsculas e minúsculas.
- Ignorar sinais de pontuação durante a indexação.

## Estruturas de Dados

**1. Lista Sequencial Ordenada**

As palavras são armazenadas em um vetor ordenado alfabeticamente. A busca por palavras utiliza o algoritmo de Busca Binária.

**2. Árvore Binária de Busca**

As palavras são armazenadas em uma árvore binária de busca, organizadas de acordo com a comparação entre strings.

## Compilação

Para compilar o programa, é necessário possuir um compilador C, como o GCC.

Utilize o seguinte comando no terminal, dentro do diretório do projeto:

```bash
gcc -Wall -Wextra -std=c11 ep.c -o ep
```

Caso esteja utilizando Windows, o executável gerado será `ep.exe`.

**Observação:** substitua `ep.c` pelo nome real do arquivo-fonte, caso seja diferente.

## Execução

O programa recebe dois parâmetros pela linha de comando:

1. Nome do arquivo de texto que será indexado.
2. Estrutura de dados que será utilizada (`lista` ou `arvore`).

**Exemplos de execução:**

No Linux:

```bash
./ep texto.txt lista
```

```bash
./ep texto.txt arvore
```

No Windows:

```bash
ep.exe texto.txt lista
```

```bash
ep.exe texto.txt arvore
```

## Comandos disponíveis

Após carregar o arquivo e construir o índice, o programa aguarda comandos do usuário.

**Buscar uma palavra:**

```text
busca palavra
```

O programa informa a quantidade de ocorrências da palavra, as linhas em que ela aparece e o número de comparações realizadas na busca.

**Finalizar o programa:**

```text
fim
```

## Disciplina

ACH2023 — Algoritmos e Estruturas de Dados I

Escola de Artes, Ciências e Humanidades — Universidade de São Paulo (EACH-USP).

2º semestre de 2026.
