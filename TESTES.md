# Testes do Gerador de Labirinto

## Cenários testados

| # | Cenário | Entrada | Resultado esperado | Status |
|---|---------|---------|--------------------|--------|
| 1 | Tamanho mínimo | `5` | Labirinto 5×5 válido | OK |
| 2 | Número par → ímpar | `6` | Labirinto 7×7 (6 ajustado) | OK |
| 3 | Abaixo do mínimo | `4` | Labirinto 5×5 (4 → 5) | OK |
| 4 | Tamanho médio | `21` | Labirinto 21×21 válido | OK |
| 5 | Tamanho máximo | `81` | Labirinto 81×81 válido | OK |
| 6 | Acima do máximo | `100` | Labirinto 81×81 (100 → 81) | OK |
| 7 | Tamanho 1 → mínimo | `1` | Labirinto 5×5 (1 → 5) | OK |
| 8 | Entrada inválida (interativo) | pipe `abc` | Mensagem "Entrada invalida", usa 5 | OK |

## Validação interna

O programa, em **modo teste** (`labirinto.exe <número>`), valida o labirinto gerado:

- **Bordas**: todas as células da borda são parede.
- **Início**: a célula (1,1) é corredor.
- **Conectividade**: todo corredor é alcançável a partir de (1,1) (BFS).
- **Tamanho**: há pelo menos 2 células de corredor.

Se algo falhar, o programa imprime `TESTE FALHOU` e encerra com código 1.

## Como rodar os testes

### Modo teste (automático)

```powershell
.\labirinto.exe 5
.\labirinto.exe 6
.\labirinto.exe 21
.\labirinto.exe 100
```

Cada comando deve imprimir `TESTE OK tamanho=NxN` e terminar com código 0.

### Teste manual rápido (todos os cenários)

```powershell
.\labirinto.exe 5; .\labirinto.exe 6; .\labirinto.exe 4; .\labirinto.exe 21; .\labirinto.exe 81; .\labirinto.exe 100; .\labirinto.exe 1
```

### Entrada inválida (modo interativo)

```powershell
"abc`nn`n" | .\labirinto.exe
```

Deve aparecer "Entrada invalida. Usando tamanho 5." e o labirinto 5×5 deve ser gerado.

## Compilação

Antes de testar, recompile se alterar o código:

```powershell
gcc -o labirinto.exe labirinto.c
```
