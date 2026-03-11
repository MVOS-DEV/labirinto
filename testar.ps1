# Script de testes - Gerador de Labirinto
# Executa varios cenarios e verifica se o programa se comporta corretamente
# Uso: .\testar.ps1   (compile antes: gcc -o labirinto.exe labirinto.c)

$exe = if (Test-Path ".\labirinto.exe") { ".\labirinto.exe" } else { ".\labirinto_new.exe" }
$resultados = @()
$erros = 0

function Testar-Cenario {
    param([string]$Nome, [string]$Args, [string]$InputPipe = $null)
    Write-Host "----------------------------------------" -ForegroundColor Cyan
    Write-Host "Cenario: $Nome" -ForegroundColor Cyan
    $cmd = if ($InputPipe) { $InputPipe | & $exe $Args 2>&1 } else { & $exe $Args 2>&1 }
    $saida = $cmd | Out-String
    $exitCode = $LASTEXITCODE
    Write-Host $saida
    return @{ Nome = $Nome; Saida = $saida; ExitCode = $exitCode }
}

# 1. Tamanho minimo (5)
$r = Testar-Cenario "Tamanho minimo (5)" "5"
if ($r.Saida -match "TESTE OK tamanho=5x5" -and $r.ExitCode -eq 0) {
    Write-Host "[ OK ] Tamanho 5" -ForegroundColor Green
} else {
    Write-Host "[ FALHA ] Tamanho 5" -ForegroundColor Red
    $erros++
}

# 2. Numero par -> deve virar impar (6 -> 7)
$r = Testar-Cenario "Tamanho par 6 -> 7" "6"
if ($r.Saida -match "TESTE OK tamanho=7x7" -and $r.ExitCode -eq 0) {
    Write-Host "[ OK ] 6 ajustado para 7" -ForegroundColor Green
} else {
    Write-Host "[ FALHA ] 6 -> 7" -ForegroundColor Red
    $erros++
}

# 3. Tamanho abaixo do minimo (4 -> 5)
$r = Testar-Cenario "Abaixo do minimo (4 -> 5)" "4"
if ($r.Saida -match "TESTE OK tamanho=5x5" -and $r.ExitCode -eq 0) {
    Write-Host "[ OK ] 4 ajustado para 5" -ForegroundColor Green
} else {
    Write-Host "[ FALHA ] 4 -> 5" -ForegroundColor Red
    $erros++
}

# 4. Tamanho medio (21)
$r = Testar-Cenario "Tamanho medio (21)" "21"
if ($r.Saida -match "TESTE OK tamanho=21x21" -and $r.ExitCode -eq 0) {
    Write-Host "[ OK ] Tamanho 21" -ForegroundColor Green
} else {
    Write-Host "[ FALHA ] Tamanho 21" -ForegroundColor Red
    $erros++
}

# 5. Tamanho maximo (81)
$r = Testar-Cenario "Tamanho maximo (81)" "81"
if ($r.Saida -match "TESTE OK tamanho=81x81" -and $r.ExitCode -eq 0) {
    Write-Host "[ OK ] Tamanho 81" -ForegroundColor Green
} else {
    Write-Host "[ FALHA ] Tamanho 81" -ForegroundColor Red
    $erros++
}

# 6. Acima do maximo (100 -> 81)
$r = Testar-Cenario "Acima do maximo (100 -> 81)" "100"
if ($r.Saida -match "TESTE OK tamanho=81x81" -and $r.ExitCode -eq 0) {
    Write-Host "[ OK ] 100 ajustado para 81" -ForegroundColor Green
} else {
    Write-Host "[ FALHA ] 100 -> 81" -ForegroundColor Red
    $erros++
}

# 7. Tamanho 1 -> ajustado para minimo 5
$r = Testar-Cenario "Tamanho 1 -> 5 (min)" "1"
if ($r.Saida -match "TESTE OK tamanho=5x5" -and $r.ExitCode -eq 0) {
    Write-Host "[ OK ] Tamanho 1 ajustado para 5" -ForegroundColor Green
} else {
    Write-Host "[ FALHA ] Tamanho 1 -> 5" -ForegroundColor Red
    $erros++
}

Write-Host "----------------------------------------" -ForegroundColor Cyan
if ($erros -eq 0) {
    Write-Host "Todos os testes automatizados passaram." -ForegroundColor Green
} else {
    Write-Host "Falhas: $erros" -ForegroundColor Red
}
exit $erros
