/*
 * Gerador de Labirinto - Projeto Ciência da Computação
 * Cria um labirinto com tamanho escolhido e mostra a construção no terminal.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#define LIMPAR_TELA() system("cls")
#define ESPERAR(ms) Sleep(ms)
#else
#include <unistd.h>
#define LIMPAR_TELA() system("clear")
#define ESPERAR(ms) usleep((ms) * 1000)
#endif

#define PAREDE 1
#define CORREDOR 0
#define MIN_TAMANHO 5
#define MAX_TAMANHO 81  /* ímpar para ter bordas e células bem definidas */

/* Labirinto: altura e largura totais (sempre ímpares) */
int largura, altura;
int **labirinto;

/* Desenha o labirinto no terminal */
void desenhar_labirinto(void) {
    int i, j;
    for (i = 0; i < altura; i++) {
        for (j = 0; j < largura; j++) {
            if (labirinto[i][j] == PAREDE)
                printf("%c%c", 219, 219);  /* bloco sólido */
            else
                printf("  ");               /* espaço = corredor */
        }
        printf("\n");
    }
}

/* Verifica se (y, x) está dentro dos limites e é uma célula de parede (não visitada) */
int valido(int y, int x) {
    if (y <= 0 || y >= altura - 1 || x <= 0 || x >= largura - 1)
        return 0;
    return labirinto[y][x] == PAREDE;
}

/* Conta quantos vizinhos são corredor (para não conectar câmaras) */
int vizinhos_corredor(int y, int x) {
    int count = 0;
    if (labirinto[y - 1][x] == CORREDOR) count++;
    if (labirinto[y + 1][x] == CORREDOR) count++;
    if (labirinto[y][x - 1] == CORREDOR) count++;
    if (labirinto[y][x + 1] == CORREDOR) count++;
    return count;
}

/* Gera o labirinto com backtracking e mostra cada passo */
void cavar(int y, int x, int mostrar_passos, int delay_ms) {
    int dy[] = { -2, 2, 0, 0 };
    int dx[] = { 0, 0, -2, 2 };
    int ordem[4] = { 0, 1, 2, 3 };
    int i, j, n, aux;

    labirinto[y][x] = CORREDOR;

    if (mostrar_passos && delay_ms > 0) {
        LIMPAR_TELA();
        printf("\n  Criando labirinto %d x %d ...\n\n", largura, altura);
        desenhar_labirinto();
        ESPERAR(delay_ms);
    }

    /* Embaralha direções para variar o labirinto */
    for (i = 0; i < 4; i++) {
        n = rand() % 4;
        aux = ordem[i];
        ordem[i] = ordem[n];
        ordem[n] = aux;
    }

    for (i = 0; i < 4; i++) {
        int ny = y + dy[ordem[i]];
        int nx = x + dx[ordem[i]];
        if (valido(ny, nx) && vizinhos_corredor(ny, nx) == 0) {
            /* Abre passagem entre (y,x) e (ny,nx) */
            labirinto[(y + ny) / 2][(x + nx) / 2] = CORREDOR;
            cavar(ny, nx, mostrar_passos, delay_ms);
        }
    }
}

/* Aloca e inicializa a matriz com paredes */
void criar_grid(void) {
    int i, j;
    labirinto = (int **)malloc(altura * sizeof(int *));
    if (!labirinto) {
        fprintf(stderr, "Erro ao alocar memoria.\n");
        exit(1);
    }
    for (i = 0; i < altura; i++) {
        labirinto[i] = (int *)malloc(largura * sizeof(int));
        if (!labirinto[i]) {
            fprintf(stderr, "Erro ao alocar memoria.\n");
            exit(1);
        }
        for (j = 0; j < largura; j++)
            labirinto[i][j] = PAREDE;
    }
}

void liberar_grid(void) {
    int i;
    if (labirinto) {
        for (i = 0; i < altura; i++)
            free(labirinto[i]);
        free(labirinto);
    }
}

/* Garante que o tamanho seja ímpar e dentro dos limites */
int ajustar_impar(int v, int min_v, int max_v) {
    if (v < min_v) v = min_v;
    if (v > max_v) v = max_v;
    if (v % 2 == 0) v++;
    return v;
}

/*
 * Valida o labirinto gerado:
 * - Todas as bordas devem ser parede
 * - (1,1) deve ser corredor
 * - Todos os corredores devem ser alcançáveis a partir de (1,1) (labirinto conexo)
 * Retorna 1 se válido, 0 se inválido.
 */
int validar_labirinto(void) {
    int i, j, count_corredor = 0, count_alcancavel = 0;
    int **visitado;
    int fila_y[MAX_TAMANHO * MAX_TAMANHO], fila_x[MAX_TAMANHO * MAX_TAMANHO];
    int ini = 0, fim = 0;
    int dy[] = { -1, 1, 0, 0 }, dx[] = { 0, 0, -1, 1 };

    /* Bordas devem ser parede */
    for (j = 0; j < largura; j++) {
        if (labirinto[0][j] != PAREDE || labirinto[altura - 1][j] != PAREDE)
            return 0;
    }
    for (i = 0; i < altura; i++) {
        if (labirinto[i][0] != PAREDE || labirinto[i][largura - 1] != PAREDE)
            return 0;
    }

    /* (1,1) deve ser corredor */
    if (labirinto[1][1] != CORREDOR)
        return 0;

    /* Conta corredores e verifica conectividade com BFS a partir de (1,1) */
    visitado = (int **)malloc(altura * sizeof(int *));
    if (!visitado) return 0;
    for (i = 0; i < altura; i++) {
        visitado[i] = (int *)calloc(largura, sizeof(int));
        if (!visitado[i]) {
            for (j = 0; j < i; j++) free(visitado[j]);
            free(visitado);
            return 0;
        }
    }

    for (i = 1; i < altura - 1; i++)
        for (j = 1; j < largura - 1; j++)
            if (labirinto[i][j] == CORREDOR) count_corredor++;

    fila_y[fim] = 1;
    fila_x[fim] = 1;
    fim++;
    visitado[1][1] = 1;
    while (ini < fim) {
        int y = fila_y[ini], x = fila_x[ini];
        ini++;
        count_alcancavel++;
        for (i = 0; i < 4; i++) {
            int ny = y + dy[i], nx = x + dx[i];
            if (ny >= 1 && ny < altura - 1 && nx >= 1 && nx < largura - 1 &&
                labirinto[ny][nx] == CORREDOR && !visitado[ny][nx]) {
                visitado[ny][nx] = 1;
                fila_y[fim] = ny;
                fila_x[fim] = nx;
                fim++;
            }
        }
    }

    for (i = 0; i < altura; i++) free(visitado[i]);
    free(visitado);

    /* Todo corredor deve ser alcançável a partir de (1,1) */
    if (count_alcancavel != count_corredor)
        return 0;
    /* Deve ter pelo menos alguns corredores (não só o (1,1)) */
    if (count_corredor < 2)
        return 0;
    return 1;
}

int main(int argc, char **argv) {
    int tamanho, mostrar_passos = 1, delay_ms = 30;
    char opcao[10];
    int modo_teste = 0;

    srand((unsigned)time(NULL));

    /* Modo teste: labirinto <tamanho> -> gera, valida e imprime resultado sem interação */
    if (argc >= 2) {
        int n = atoi(argv[1]);
        if (n > 0) {
            modo_teste = 1;
            tamanho = n;
            mostrar_passos = 0;
        }
    }

    if (!modo_teste) {
        printf("\n  === GERADOR DE LABIRINTO ===\n\n");
        printf("  Digite o tamanho do labirinto (lado do quadrado, entre %d e %d): ", MIN_TAMANHO, MAX_TAMANHO);
        if (scanf("%d", &tamanho) != 1) {
            printf("  Entrada invalida. Usando tamanho %d.\n", MIN_TAMANHO);
            tamanho = MIN_TAMANHO;
        }

        largura = ajustar_impar(tamanho, MIN_TAMANHO, MAX_TAMANHO);
        altura = largura;

        printf("  Mostrar criacao passo a passo? (s/n) [s]: ");
        getchar();
        if (fgets(opcao, sizeof(opcao), stdin)) {
            if (opcao[0] == 'n' || opcao[0] == 'N')
                mostrar_passos = 0;
        }

        if (mostrar_passos) {
            printf("  Velocidade (1=lento, 5=medio, 10=rapido) [5]: ");
            if (fgets(opcao, sizeof(opcao), stdin) && opcao[0] >= '1' && opcao[0] <= '9') {
                int v = opcao[0] - '0';
                delay_ms = 60 - v * 5;
                if (delay_ms < 5) delay_ms = 5;
            }
        }
    } else {
        largura = ajustar_impar(tamanho, MIN_TAMANHO, MAX_TAMANHO);
        altura = largura;
    }

    criar_grid();

    /* Mostra o labirinto "do zero" (só paredes) antes de começar */
    if (mostrar_passos) {
        LIMPAR_TELA();
        printf("\n  Criando labirinto %d x %d ...\n\n", largura, altura);
        desenhar_labirinto();
        printf("\n  Iniciando em (1,1)...");
        ESPERAR(800);
    }

    cavar(1, 1, mostrar_passos, delay_ms);

    if (modo_teste) {
        int ok = validar_labirinto();
        if (ok)
            printf("TESTE OK tamanho=%dx%d\n", largura, altura);
        else
            printf("TESTE FALHOU tamanho=%dx%d\n", largura, altura);
        liberar_grid();
        return ok ? 0 : 1;
    }

    LIMPAR_TELA();
    printf("\n  Labirinto final (%d x %d):\n\n", largura, altura);
    desenhar_labirinto();
    printf("\n  Pressione Enter para sair.");
    fflush(stdout);
    while (getchar() != '\n');

    liberar_grid();
    return 0;
}
