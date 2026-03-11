# Gerador de Labirinto (C)

Projeto em C que gera um labirinto com tamanho escolhido pelo usuário e **mostra a criação passo a passo no terminal**, do zero até o labirinto final.

## Como compilar

No terminal, na pasta do projeto:

```bash
gcc -o labirinto labirinto.c
```

No Windows, se usar **Visual Studio** ou **Developer Command Prompt**:

```bash
cl labirinto.c
```

## Como executar

```bash
./labirinto
```

No Windows (cmd/PowerShell):

```bash
labirinto.exe
```

## Funcionalidades

- **Tamanho**: você escolhe o tamanho do labirinto (ex.: 21 para um labirinto 21×21). O programa aceita valores entre 5 e 81 e ajusta para número ímpar.
- **Criação no terminal**: o programa mostra o labirinto sendo criado do zero (primeiro só paredes, depois os corredores sendo abertos).
- **Passo a passo**: você pode optar por ver a animação ou só o resultado final.
- **Velocidade**: se escolher ver a criação, pode ajustar a velocidade (1 = mais lento, 10 = mais rápido).

## Algoritmo

Foi usado o **Recursive Backtracking** (retrocesso recursivo):

1. Começa com uma grade cheia de paredes.
2. Escolhe um ponto inicial (por exemplo, canto superior esquerdo) e “cava” um corredor.
3. De forma aleatória, escolhe uma direção (cima, baixo, esquerda, direita) e, se a célula dois passos à frente ainda for parede, abre a passagem e continua recursivamente a partir dela.
4. Quando não há mais onde cavar, volta (backtrack) e tenta outras direções até explorar tudo.

Assim o labirinto fica com um único caminho entre quaisquer dois pontos (sem “salas” isoladas).

## Estrutura do projeto

- `labirinto.c` – código fonte completo (entrada, geração e exibição).
- `README.md` – este arquivo.

## Observação

No terminal, **paredes** são desenhadas com blocos (caracteres 219) e **corredores** com espaços. Em terminais que não exibem bem esses caracteres, você pode trocar no código `219` por `'#'` para usar `#` como parede.
