# Dicionário do Samuel

Programa em C que lê um texto e gera um **dicionário ordenado** com as palavras distintas e a frequência de cada uma, ignorando *stop words*.

Projeto 2 de Algoritmos e Programação II (FCI).

## Funcionalidades

- **Palavra** = sequência de letras (A–Z, a–z). Números, espaços e pontuação são separadores. Palavras de uma letra são válidas.
- **Case insensitive**: `Apple`, `apple` e `APPLE` são a mesma palavra, guardada em minúsculo.
- **Filtro de stop words**: as palavras da lista informada são descartadas e nunca entram no dicionário.
- **Busca binária recursiva** para verificar se a palavra já existe.
- **Inserção ordenada**: o vetor se mantém ordenado a cada inserção (sem `sort` no final), em no máximo N passos.
- **Relatório de frequência** e total de palavras diferentes (capacidade: até 1000).

## Como funciona

Para cada palavra do texto:

1. converte para minúsculo;
2. se é stop word, descarta;
3. busca no dicionário com busca binária recursiva;
4. se achou, soma 1 na frequência; senão, insere na posição ordenada com frequência 1.

## Compilar e executar

```bash
gcc -Wall -Wextra -std=c99 -o dicionario dicionario.c
```

**Entrada padrão**: stop words (uma por linha), uma linha em branco e o texto.

```bash
./dicionario < entrada.txt
```

**Dois arquivos** (stop words e texto):

```bash
./dicionario stopwords.txt texto.txt
```

## Exemplo

Entrada:

```
the
in
to
a

texT
Adventures in Disneyland
Two blondes were going to Disneyland when
they came to a fork in the road The
sign read disneyland LEFT
So they went home
```

Saída:

```
adventures, 1
blondes, 1
came, 1
disneyland, 3
fork, 1
going, 1
home, 1
left, 1
read, 1
road, 1
sign, 1
so, 1
text, 1
they, 2
two, 1
went, 1
were, 1
when, 1

total de palavras diferentes no dicionario = 18
```

## Estrutura

```
.
├── dicionario.c
└── README.md
```

## Observações

- O formato de saída é exato (incluindo a linha em branco e o texto sem acento em `dicionario`), pois é comparado por script automatizado.
- Palavras com mais de 100 letras são truncadas.
- Não há tratamento de plural: `apple` e `apples` são palavras distintas.
