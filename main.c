/* ==================================================================
 * 1. CABECALHO DE IDENTIFICACAO
 * ==================================================================
 * Autores : Guilherme Crispim, Ian Maciel, Breno Barros,
 *           Felipe Alexandrino, Ryan Robert, Murilo Novaes
 *           e Joao Pedro
 * Curso   : Engenharia de Software
 * Data    : 01/12/2026
 * Programa: Sistema de Gerenciamento de Biblioteca (AV3 - Logica de
 *           Programacao II). Cadastro, busca, edicao, remocao,
 *           emprestimos, devolucoes, arquivo binario e relatorio.
 *
 * Anotacoes gerais:
 *  - Tema: Biblioteca (entidade principal: Livro).
 *  - Regra de negocio: cada leitor pode ter ate 3 emprestimos ativos.
 *  - Cada livro pode ter no maximo 10 exemplares (e 10 emprestimos).
 *  - Os dados ficam no arquivo "biblioteca.dat" entre execucoes.
 * ================================================================== */

/* ==================================================================
 * 2. BIBLIOTECAS E CONSTANTES
 * ================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAM_TITULO 100
#define TAM_AUTOR 80
#define TAM_LEITOR 60
#define TAM_OBS 500
#define MAX_EXEMPLARES 10
#define LIMITE_EMPRESTIMOS_LEITOR 3
#define CAPACIDADE_INICIAL 2
#define CODIGO_MAXIMO 999999
#define ARQUIVO_DADOS "biblioteca.dat"
#define ARQUIVO_RELATORIO "relatorio_biblioteca.txt"

/* ==================================================================
 * 3. DEFINICAO DOS TIPOS
 * ================================================================== */
typedef struct {
    int codigo;
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    int ano;
    float preco;
    int totalExemplares;
    int disponiveis;
    int quantidadeEmprestimos;
    char leitores[MAX_EXEMPLARES][TAM_LEITOR]; /* quem esta com cada exemplar */
    char *observacoes;                         /* campo dinamico */
} Livro;

typedef struct {
    Livro *livros;
    size_t quantidade;
    size_t capacidade;
} Biblioteca;

/* ==================================================================
 * 4. PROTOTIPOS DAS FUNCOES
 * ================================================================== */
int lerLinha(char *destino, size_t tamanho);
void lerTexto(const char *mensagem, char *destino, size_t tamanho);
int lerInteiro(const char *mensagem, int minimo, int maximo);
float lerReal(const char *mensagem, float minimo, float maximo);
void minusculo(const char *origem, char *destino);
int iguaisIgnorandoCaso(const char *a, const char *b);
int contemTexto(const char *texto, const char *busca);
char *copiarTexto(const char *texto);
Livro *buscarPorCodigo(const Biblioteca *biblioteca, int codigo);
int expandirBiblioteca(Biblioteca *biblioteca);
void cadastrarLivro(Biblioteca *biblioteca);
void listarLivros(const Biblioteca *biblioteca);
void buscarLivroCodigo(const Biblioteca *biblioteca);
void buscarLivroTexto(const Biblioteca *biblioteca);
void editarLivro(Biblioteca *biblioteca);
void removerLivro(Biblioteca *biblioteca);
int emprestimosDoLeitor(const Biblioteca *biblioteca, const char *leitor);
void realizarEmprestimo(Biblioteca *biblioteca);
void registrarDevolucao(Biblioteca *biblioteca);
void consultarEmprestimos(const Biblioteca *biblioteca);
void salvarDados(const Biblioteca *biblioteca);
void carregarDados(Biblioteca *biblioteca);
void consultarArquivo(void);
void gerarRelatorio(const Biblioteca *biblioteca);
void liberarBiblioteca(Biblioteca *biblioteca);
void exibirMenu(void);

/* ==================================================================
 * 5. FUNCAO PRINCIPAL
 * ================================================================== */
int main(void) {
    Biblioteca biblioteca = {NULL, 0, 0};
    int opcao;

    carregarDados(&biblioteca);

    do {
        exibirMenu();
        opcao = lerInteiro("Escolha uma opcao: ", 0, 11);
        printf("\n");

        switch (opcao) {
            case 1:  cadastrarLivro(&biblioteca);       break;
            case 2:  listarLivros(&biblioteca);         break;
            case 3:  buscarLivroCodigo(&biblioteca);    break;
            case 4:  buscarLivroTexto(&biblioteca);     break;
            case 5:  editarLivro(&biblioteca);          break;
            case 6:  removerLivro(&biblioteca);         break;
            case 7:  realizarEmprestimo(&biblioteca);   break;
            case 8:  registrarDevolucao(&biblioteca);   break;
            case 9:  consultarEmprestimos(&biblioteca); break;
            case 10: consultarArquivo();                break;
            case 11: gerarRelatorio(&biblioteca);       break;
            case 0:
                salvarDados(&biblioteca);
                printf("Encerrando o sistema...\n");
                break;
        }

        if (opcao != 0) {
            printf("\nPressione ENTER para continuar...");
            getchar();
        }
    } while (opcao != 0);

    liberarBiblioteca(&biblioteca);
    return 0;
}

/* ==================================================================
 * 6. IMPLEMENTACAO DAS FUNCOES
 * ================================================================== */

/* ---------- Entrada de dados ---------- */

/* Le uma linha e descarta o excesso se ela for maior que o buffer. */
int lerLinha(char *destino, size_t tamanho) {
    int c;

    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        return 0;
    }
    if (strchr(destino, '\n') == NULL) {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    } else {
        destino[strcspn(destino, "\n")] = '\0';
    }
    return 1;
}

void lerTexto(const char *mensagem, char *destino, size_t tamanho) {
    for (;;) {
        printf("%s", mensagem);
        if (!lerLinha(destino, tamanho)) {
            destino[0] = '\0';
            return;
        }
        if (strspn(destino, " \t") != strlen(destino)) {
            return;
        }
        printf("O campo nao pode ficar vazio.\n");
    }
}

int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char linha[100], sobra;
    int valor;

    for (;;) {
        printf("%s", mensagem);
        if (!lerLinha(linha, sizeof(linha))) {
            return minimo;
        }
        /* Retorno 1 = leu so o numero, sem letras sobrando. */
        if (sscanf(linha, "%d %c", &valor, &sobra) == 1 &&
            valor >= minimo && valor <= maximo) {
            return valor;
        }
        printf("Entrada invalida. Digite um numero de %d a %d.\n",
               minimo, maximo);
    }
}

float lerReal(const char *mensagem, float minimo, float maximo) {
    char linha[100], sobra;
    float valor;

    for (;;) {
        printf("%s", mensagem);
        if (!lerLinha(linha, sizeof(linha))) {
            return minimo;
        }
        if (sscanf(linha, "%f %c", &valor, &sobra) == 1 &&
            valor >= minimo && valor <= maximo) {
            return valor;
        }
        printf("Entrada invalida. Digite um valor de %.2f a %.2f.\n",
               minimo, maximo);
    }
}

/* ---------- Textos ---------- */

/* Copia para minusculo (destino com TAM_TITULO posicoes). */
void minusculo(const char *origem, char *destino) {
    size_t i;

    for (i = 0; origem[i] != '\0'; i++) {
        destino[i] = (char)tolower((unsigned char)origem[i]);
    }
    destino[i] = '\0';
}

int iguaisIgnorandoCaso(const char *a, const char *b) {
    char x[TAM_TITULO], y[TAM_TITULO];

    minusculo(a, x);
    minusculo(b, y);
    return strcmp(x, y) == 0;
}

/* Busca parcial: 1 se "busca" aparece dentro de "texto". */
int contemTexto(const char *texto, const char *busca) {
    char x[TAM_TITULO], y[TAM_TITULO];

    minusculo(texto, x);
    minusculo(busca, y);
    return strstr(x, y) != NULL;
}

/* Devolve uma copia alocada do texto (ou NULL se faltar memoria). */
char *copiarTexto(const char *texto) {
    char *copia = malloc(strlen(texto) + 1);

    if (copia != NULL) {
        strcpy(copia, texto);
    }
    return copia;
}

/* ---------- Ponteiros e memoria dinamica ---------- */

Livro *buscarPorCodigo(const Biblioteca *biblioteca, int codigo) {
    size_t i;
    Livro *p;

    if (biblioteca == NULL || biblioteca->livros == NULL) {
        return NULL;
    }
    p = biblioteca->livros;
    for (i = 0; i < biblioteca->quantidade; i++, p++) {
        if (p->codigo == codigo) {
            return p;
        }
    }
    return NULL;
}

/* Dobra a capacidade com realloc quando o vetor esta cheio. */
int expandirBiblioteca(Biblioteca *biblioteca) {
    size_t novaCapacidade;
    Livro *temporario;

    if (biblioteca->quantidade < biblioteca->capacidade) {
        return 1;
    }
    novaCapacidade = (biblioteca->capacidade == 0)
                         ? CAPACIDADE_INICIAL
                         : biblioteca->capacidade * 2;

    /* Ponteiro temporario: se o realloc falhar, os dados antigos ficam. */
    temporario = realloc(biblioteca->livros, novaCapacidade * sizeof(Livro));
    if (temporario == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return 0;
    }
    biblioteca->livros = temporario;
    biblioteca->capacidade = novaCapacidade;
    return 1;
}

/* ---------- Cadastro, listagem e buscas ---------- */

void cadastrarLivro(Biblioteca *biblioteca) {
    Livro *novo;
    char observacoes[TAM_OBS];
    int codigo;

    if (biblioteca == NULL) {
        return;
    }

    printf("===== CADASTRO DE LIVRO =====\n");
    codigo = lerInteiro("Codigo: ", 1, CODIGO_MAXIMO);
    if (buscarPorCodigo(biblioteca, codigo) != NULL) {
        printf("Ja existe um livro com esse codigo.\n");
        return;
    }
    if (!expandirBiblioteca(biblioteca)) {
        return;
    }

    novo = biblioteca->livros + biblioteca->quantidade;
    memset(novo, 0, sizeof(Livro));
    novo->codigo = codigo;
    lerTexto("Titulo: ", novo->titulo, TAM_TITULO);
    lerTexto("Autor: ", novo->autor, TAM_AUTOR);
    novo->ano = lerInteiro("Ano de publicacao: ", 1, 3000);
    novo->preco = lerReal("Preco (R$): ", 0, 100000);
    novo->totalExemplares = lerInteiro("Exemplares (1 a 10): ",
                                       1, MAX_EXEMPLARES);
    novo->disponiveis = novo->totalExemplares;

    lerTexto("Observacoes: ", observacoes, sizeof(observacoes));
    novo->observacoes = copiarTexto(observacoes);
    if (novo->observacoes == NULL) {
        printf("Erro ao alocar memoria. Livro nao cadastrado.\n");
        return;
    }

    biblioteca->quantidade++;
    printf("Livro cadastrado com sucesso!\n");
}

void listarLivros(const Biblioteca *biblioteca) {
    size_t i;
    const Livro *livro;

    if (biblioteca == NULL) {
        return;
    }

    printf("===== ACERVO =====\n");
    if (biblioteca->quantidade == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;
        printf("\nCodigo: %d\n", livro->codigo);
        printf("Titulo: %s\n", livro->titulo);
        printf("Autor: %s\n", livro->autor);
        printf("Ano: %d | Preco: R$ %.2f\n", livro->ano, livro->preco);
        printf("Exemplares: %d | Disponiveis: %d | Emprestados: %d\n",
               livro->totalExemplares, livro->disponiveis,
               livro->quantidadeEmprestimos);
        printf("Observacoes: %s\n", livro->observacoes);
        printf("--------------------------------\n");
    }
}

void buscarLivroCodigo(const Biblioteca *biblioteca) {
    const Livro *livro;

    if (biblioteca == NULL) {
        return;
    }

    livro = buscarPorCodigo(biblioteca,
                            lerInteiro("Codigo do livro: ", 1, CODIGO_MAXIMO));
    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }
    printf("\nEncontrado: %s | %s | Ano %d | Disponiveis: %d\n",
           livro->titulo, livro->autor, livro->ano, livro->disponiveis);
}

void buscarLivroTexto(const Biblioteca *biblioteca) {
    char busca[TAM_TITULO];
    size_t i;
    int encontrados = 0;
    const Livro *livro;

    if (biblioteca == NULL) {
        return;
    }

    lerTexto("Parte do titulo ou do autor: ", busca, sizeof(busca));
    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;
        if (contemTexto(livro->titulo, busca) ||
            contemTexto(livro->autor, busca)) {
            printf("Codigo %d | %s | %s | Disponiveis: %d\n",
                   livro->codigo, livro->titulo, livro->autor,
                   livro->disponiveis);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("Nenhum resultado.\n");
    }
}

/* ---------- Edicao e remocao ---------- */

void editarLivro(Biblioteca *biblioteca) {
    Livro *livro;
    char texto[TAM_OBS];
    char *novaObservacao;
    int emprestados;

    if (biblioteca == NULL) {
        return;
    }

    livro = buscarPorCodigo(biblioteca,
                            lerInteiro("Codigo do livro a editar: ",
                                       1, CODIGO_MAXIMO));
    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }

    printf("Editando: %s\n", livro->titulo);
    lerTexto("Novo titulo: ", livro->titulo, TAM_TITULO);
    lerTexto("Novo autor: ", livro->autor, TAM_AUTOR);
    livro->ano = lerInteiro("Novo ano: ", 1, 3000);
    livro->preco = lerReal("Novo preco (R$): ", 0, 100000);

    /* O total nao pode ficar abaixo do que esta emprestado. */
    emprestados = livro->quantidadeEmprestimos;
    livro->totalExemplares = lerInteiro("Novo total de exemplares: ",
                                        emprestados > 0 ? emprestados : 1,
                                        MAX_EXEMPLARES);
    livro->disponiveis = livro->totalExemplares - emprestados;

    lerTexto("Novas observacoes: ", texto, sizeof(texto));
    novaObservacao = copiarTexto(texto);
    if (novaObservacao == NULL) {
        printf("Sem memoria: observacoes mantidas como antes.\n");
        return;
    }
    free(livro->observacoes);
    livro->observacoes = novaObservacao;
    printf("Livro atualizado!\n");
}

void removerLivro(Biblioteca *biblioteca) {
    Livro *livro;
    size_t posicao;

    if (biblioteca == NULL) {
        return;
    }

    livro = buscarPorCodigo(biblioteca,
                            lerInteiro("Codigo do livro a remover: ",
                                       1, CODIGO_MAXIMO));
    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }
    if (livro->quantidadeEmprestimos > 0) {
        printf("Nao pode remover: ha emprestimos ativos.\n");
        return;
    }

    posicao = (size_t)(livro - biblioteca->livros);
    free(livro->observacoes);

    /* Compactacao: os livros seguintes voltam uma posicao. */
    memmove(livro, livro + 1,
            (biblioteca->quantidade - posicao - 1) * sizeof(Livro));
    biblioteca->quantidade--;
    printf("Livro removido!\n");
}

/* ---------- Regra de negocio: emprestimos e devolucoes ---------- */

/* Conta os emprestimos ativos do leitor somando todos os livros. */
int emprestimosDoLeitor(const Biblioteca *biblioteca, const char *leitor) {
    size_t i;
    int j, total = 0;
    const Livro *livro;

    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;
        for (j = 0; j < livro->quantidadeEmprestimos; j++) {
            if (iguaisIgnorandoCaso(livro->leitores[j], leitor)) {
                total++;
            }
        }
    }
    return total;
}

void realizarEmprestimo(Biblioteca *biblioteca) {
    Livro *livro;
    char leitor[TAM_LEITOR];
    int ativos;

    if (biblioteca == NULL) {
        return;
    }

    printf("===== EMPRESTIMO =====\n");
    livro = buscarPorCodigo(biblioteca,
                            lerInteiro("Codigo do livro: ", 1, CODIGO_MAXIMO));
    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }
    if (livro->disponiveis <= 0) {
        printf("Nao ha exemplares disponiveis.\n");
        return;
    }

    lerTexto("Nome completo do leitor: ", leitor, sizeof(leitor));
    ativos = emprestimosDoLeitor(biblioteca, leitor);
    if (ativos >= LIMITE_EMPRESTIMOS_LEITOR) {
        printf("Leitor ja tem %d emprestimos (limite %d).\n",
               ativos, LIMITE_EMPRESTIMOS_LEITOR);
        return;
    }

    strcpy(livro->leitores[livro->quantidadeEmprestimos], leitor);
    livro->quantidadeEmprestimos++;
    livro->disponiveis--;
    printf("Emprestimo registrado para %s!\n", leitor);
}

void registrarDevolucao(Biblioteca *biblioteca) {
    Livro *livro;
    char leitor[TAM_LEITOR];
    int i;

    if (biblioteca == NULL) {
        return;
    }

    printf("===== DEVOLUCAO =====\n");
    livro = buscarPorCodigo(biblioteca,
                            lerInteiro("Codigo do livro: ", 1, CODIGO_MAXIMO));
    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }
    if (livro->quantidadeEmprestimos == 0) {
        printf("Este livro nao tem emprestimos ativos.\n");
        return;
    }

    lerTexto("Nome do leitor: ", leitor, sizeof(leitor));
    for (i = 0; i < livro->quantidadeEmprestimos; i++) {
        if (iguaisIgnorandoCaso(livro->leitores[i], leitor)) {
            memmove(livro->leitores[i], livro->leitores[i + 1],
                    (size_t)(livro->quantidadeEmprestimos - i - 1) *
                        TAM_LEITOR);
            livro->quantidadeEmprestimos--;
            livro->leitores[livro->quantidadeEmprestimos][0] = '\0';
            livro->disponiveis++;
            printf("Devolucao registrada!\n");
            return;
        }
    }
    printf("Esse leitor nao tem este livro emprestado.\n");
}

void consultarEmprestimos(const Biblioteca *biblioteca) {
    size_t i;
    int j, encontrados = 0;
    const Livro *livro;

    if (biblioteca == NULL) {
        return;
    }

    printf("===== EMPRESTIMOS ATIVOS =====\n");
    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;
        for (j = 0; j < livro->quantidadeEmprestimos; j++) {
            printf("Livro: %s (codigo %d) | Leitor: %s\n",
                   livro->titulo, livro->codigo, livro->leitores[j]);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("Nao ha emprestimos ativos.\n");
    }
}

/* ---------- Arquivo binario ----------
 * Formato: [quantidade] e, para cada livro:
 * [struct Livro] [tamanho das observacoes] [texto das observacoes]. */

void salvarDados(const Biblioteca *biblioteca) {
    FILE *arquivo;
    size_t i;
    unsigned int quantidade, tamanho;
    Livro copia;
    int erro = 0;

    if (biblioteca == NULL) {
        return;
    }

    arquivo = fopen(ARQUIVO_DADOS, "wb");
    if (arquivo == NULL) {
        printf("Erro ao abrir '%s' para gravacao.\n", ARQUIVO_DADOS);
        return;
    }

    quantidade = (unsigned int)biblioteca->quantidade;
    if (fwrite(&quantidade, sizeof(quantidade), 1, arquivo) != 1) {
        erro = 1;
    }

    for (i = 0; i < biblioteca->quantidade && !erro; i++) {
        const Livro *livro = biblioteca->livros + i;

        copia = *livro;
        copia.observacoes = NULL; /* o endereco de memoria nao e gravado */
        tamanho = (unsigned int)strlen(livro->observacoes);

        if (fwrite(&copia, sizeof(Livro), 1, arquivo) != 1 ||
            fwrite(&tamanho, sizeof(tamanho), 1, arquivo) != 1 ||
            fwrite(livro->observacoes, 1, tamanho, arquivo) != tamanho) {
            erro = 1;
        }
    }

    if (fclose(arquivo) != 0) {
        erro = 1;
    }
    if (erro) {
        printf("Erro ao gravar os dados.\n");
    } else {
        printf("Dados gravados em '%s'.\n", ARQUIVO_DADOS);
    }
}

void carregarDados(Biblioteca *biblioteca) {
    FILE *arquivo;
    unsigned int quantidade, tamanho, i;
    Livro *novo;
    int j;

    arquivo = fopen(ARQUIVO_DADOS, "rb");
    if (arquivo == NULL) {
        printf("Primeira execucao: iniciando biblioteca vazia.\n");
        return;
    }
    if (fread(&quantidade, sizeof(quantidade), 1, arquivo) != 1) {
        printf("Arquivo vazio ou invalido. Iniciando vazio.\n");
        fclose(arquivo);
        return;
    }

    for (i = 0; i < quantidade; i++) {
        if (!expandirBiblioteca(biblioteca)) {
            break;
        }
        novo = biblioteca->livros + biblioteca->quantidade;

        if (fread(novo, sizeof(Livro), 1, arquivo) != 1 ||
            fread(&tamanho, sizeof(tamanho), 1, arquivo) != 1 ||
            tamanho > TAM_OBS - 1 ||
            novo->quantidadeEmprestimos < 0 ||
            novo->quantidadeEmprestimos > MAX_EXEMPLARES) {
            printf("Registro invalido ou incompleto. Carga interrompida.\n");
            break;
        }

        /* Garante o fim das strings caso o arquivo esteja corrompido. */
        novo->titulo[TAM_TITULO - 1] = '\0';
        novo->autor[TAM_AUTOR - 1] = '\0';
        for (j = 0; j < MAX_EXEMPLARES; j++) {
            novo->leitores[j][TAM_LEITOR - 1] = '\0';
        }

        /* Reserva memoria de novo: o ponteiro antigo nao foi gravado. */
        novo->observacoes = malloc((size_t)tamanho + 1);
        if (novo->observacoes == NULL) {
            printf("Memoria insuficiente.\n");
            break;
        }
        if (fread(novo->observacoes, 1, tamanho, arquivo) != tamanho) {
            free(novo->observacoes);
            printf("Erro ao ler observacoes.\n");
            break;
        }
        novo->observacoes[tamanho] = '\0';
        biblioteca->quantidade++;
    }

    fclose(arquivo);
    printf("%zu livro(s) carregado(s).\n", biblioteca->quantidade);
}

/* Consulta um livro direto no arquivo, sem carregar tudo na memoria.
 * As observacoes tem tamanho variavel, entao a posicao nao pode ser
 * indice * sizeof: o fseek pula o texto dos livros que nao interessam. */
void consultarArquivo(void) {
    FILE *arquivo;
    unsigned int quantidade, tamanho, i;
    int codigo, encontrado = 0;
    long posicao;
    Livro registro;
    char observacao[TAM_OBS];

    arquivo = fopen(ARQUIVO_DADOS, "rb");
    if (arquivo == NULL) {
        printf("O arquivo de dados ainda nao existe.\n");
        return;
    }
    if (fread(&quantidade, sizeof(quantidade), 1, arquivo) != 1) {
        printf("Nao foi possivel ler o arquivo.\n");
        fclose(arquivo);
        return;
    }

    codigo = lerInteiro("Codigo para consultar no arquivo: ",
                        1, CODIGO_MAXIMO);

    for (i = 0; i < quantidade && !encontrado; i++) {
        posicao = ftell(arquivo);

        if (fread(&registro, sizeof(Livro), 1, arquivo) != 1 ||
            fread(&tamanho, sizeof(tamanho), 1, arquivo) != 1 ||
            tamanho > TAM_OBS - 1) {
            printf("Erro ao percorrer o arquivo.\n");
            break;
        }

        if (registro.codigo != codigo) {
            if (fseek(arquivo, (long)tamanho, SEEK_CUR) != 0) {
                printf("Erro ao posicionar no arquivo.\n");
                break;
            }
            continue;
        }

        if (fread(observacao, 1, tamanho, arquivo) != tamanho) {
            printf("Erro ao ler observacoes.\n");
            break;
        }
        observacao[tamanho] = '\0';
        printf("\nRegistro encontrado no arquivo (posicao %ld):\n", posicao);
        printf("Codigo: %d\nTitulo: %s\nAutor: %s\n",
               registro.codigo, registro.titulo, registro.autor);
        printf("Ano: %d | Preco: R$ %.2f | Disponiveis: %d\n",
               registro.ano, registro.preco, registro.disponiveis);
        printf("Observacoes: %s\n", observacao);
        encontrado = 1;
    }

    if (!encontrado) {
        printf("Codigo nao encontrado no arquivo.\n");
    }
    fclose(arquivo);
}

/* ---------- Relatorio em arquivo texto ---------- */

void gerarRelatorio(const Biblioteca *biblioteca) {
    FILE *arquivo;
    size_t i;
    int totalExemplares = 0, totalDisponiveis = 0, totalEmprestados = 0;
    float valorAcervo = 0;
    const Livro *livro;

    if (biblioteca == NULL) {
        return;
    }

    arquivo = fopen(ARQUIVO_RELATORIO, "w");
    if (arquivo == NULL) {
        printf("Nao foi possivel criar o relatorio.\n");
        return;
    }

    fprintf(arquivo, "===== RELATORIO DA BIBLIOTECA =====\n\n");
    fprintf(arquivo, "Titulos cadastrados: %zu\n\n", biblioteca->quantidade);
    fprintf(arquivo, "%-7s | %-28s | %-20s | %-9s | %-5s | %-7s\n",
            "CODIGO", "TITULO", "AUTOR", "PRECO", "TOTAL", "DISPON.");
    fprintf(arquivo, "---------------------------------------------"
                     "---------------------------------------\n");

    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;
        fprintf(arquivo, "%-7d | %-28.28s | %-20.20s | %-9.2f | %-5d | %-7d\n",
                livro->codigo, livro->titulo, livro->autor, livro->preco,
                livro->totalExemplares, livro->disponiveis);

        totalExemplares += livro->totalExemplares;
        totalDisponiveis += livro->disponiveis;
        totalEmprestados += livro->quantidadeEmprestimos;
        valorAcervo += livro->preco * (float)livro->totalExemplares;
    }

    fprintf(arquivo, "\nTOTAL DE EXEMPLARES: %d\n", totalExemplares);
    fprintf(arquivo, "EXEMPLARES DISPONIVEIS: %d\n", totalDisponiveis);
    fprintf(arquivo, "EMPRESTIMOS ATIVOS: %d\n", totalEmprestados);
    fprintf(arquivo, "VALOR TOTAL DO ACERVO: R$ %.2f\n", valorAcervo);

    if (fclose(arquivo) != 0) {
        printf("Erro ao fechar o relatorio.\n");
        return;
    }
    printf("Relatorio gerado em '%s'.\n", ARQUIVO_RELATORIO);
}

/* ---------- Liberacao de memoria e menu ---------- */

void liberarBiblioteca(Biblioteca *biblioteca) {
    size_t i;

    if (biblioteca == NULL) {
        return;
    }
    for (i = 0; i < biblioteca->quantidade; i++) {
        free(biblioteca->livros[i].observacoes);
    }
    free(biblioteca->livros);

    biblioteca->livros = NULL;
    biblioteca->quantidade = 0;
    biblioteca->capacidade = 0;
}

void exibirMenu(void) {
    printf("\n============================================\n");
    printf("   SISTEMA DE GERENCIAMENTO DE BIBLIOTECA\n");
    printf("============================================\n");
    printf(" 1 - Cadastrar livro\n");
    printf(" 2 - Listar livros\n");
    printf(" 3 - Buscar por codigo\n");
    printf(" 4 - Buscar por titulo ou autor\n");
    printf(" 5 - Editar livro\n");
    printf(" 6 - Remover livro\n");
    printf(" 7 - Realizar emprestimo\n");
    printf(" 8 - Registrar devolucao\n");
    printf(" 9 - Consultar emprestimos ativos\n");
    printf("10 - Consultar registro direto no arquivo\n");
    printf("11 - Gerar relatorio em TXT\n");
    printf(" 0 - Salvar e sair\n");
    printf("============================================\n");
}
