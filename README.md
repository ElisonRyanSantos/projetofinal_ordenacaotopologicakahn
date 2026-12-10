# Ordenação Topológica (Algoritmo de Kahn)

**Nome:** Élison Ryan Do Nascimento Santos
**Matrícula:** 20250018314
**Algoritmo:** 7. Ordenação topológica (algoritmo de Kahn)
**Vídeo:** <link do vídeo>

## O que o programa faz

Lê um grafo direcionado de dependências (por exemplo, disciplinas e seus
pré-requisitos) e mostra uma ordem em que cada tarefa vem depois das que ela
exige. Se houver dependência circular, avisa que existe ciclo.

## Arquivos

- `fila.h` / `fila.c`: fila de inteiros.
- `grafo.h` / `grafo.c`: grafo com listas de adjacência e a função `grafo_kahn`.
- `main.c`: lê a entrada e imprime o resultado.

O código foi escrito por mim, sem usar bibliotecas externas.

## Como compilar

```
gcc fila.c grafo.c main.c -o kahn
```

## Como executar

Com um arquivo de entrada:

```
.\kahn.exe exemplos\exemplo.txt     (Windows, PowerShell)
./kahn exemplos/exemplo.txt         (Linux e Mac)
```

Sem argumento, o programa lê do teclado.

A pasta `exemplos` tem arquivos de entrada prontos para teste. Para usar uma
entrada própria, crie um `.txt` no formato descrito abaixo e passe o caminho
dele no lugar de `exemplos\exemplo.txt`.

## Formato da entrada

```
n m
u v
u v
...
```

- `n` é o número de tarefas, numeradas de `0` a `n-1`.
- `m` é o número de dependências.
- Cada linha `u v` quer dizer que `u` vem antes de `v`.

Quando existe mais de uma ordem válida, o programa mostra sempre a mesma:
as tarefas sem pré-requisito entram em ordem crescente e os vizinhos são
visitados na ordem em que aparecem na entrada.

## Exemplo 1: sem ciclo

Entrada:
```
5 5
0 2
0 3
1 3
2 4
3 4
```

Saída:
```
Ordenacao topologica: 0 1 2 3 4
```

## Exemplo 2: com ciclo

Entrada (a tarefa 4 agora também vem antes da 1):
```
5 6
0 2
0 3
1 3
2 4
3 4
4 1
```

Saída:
```
Existe ciclo: nao ha ordenacao topologica.
```

## Complexidade

O(V + E), em que V é o número de tarefas e E é o número de dependências.