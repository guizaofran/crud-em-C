# Sistema de Gerenciamento de Biblioteca

Projeto da AV3 de Lógica de Programação II, desenvolvido em linguagem C.

**Equipe:** Guilherme Crispim, Ian Maciel, Breno Barros, Felipe Alexandrino, Ryan Robert, Murilo Novaes e Joao Pedro.

## Funcionalidades

- Cadastro, listagem, edição e remoção de livros.
- Busca por código e busca parcial por título ou autor.
- Controle de empréstimos e devoluções, com identificação do leitor.
- Limite de 3 empréstimos ativos por leitor.
- Gravação e leitura dos dados em arquivo binário (`biblioteca.dat`).
- Consulta de um livro direto no arquivo com `fseek` e `ftell`.
- Relatório em texto (`relatorio_biblioteca.txt`).

## Dados de cada livro

| Campo | Tipo |
|---|---|
| código, ano, exemplares totais, disponíveis, empréstimos ativos | `int` |
| preço | `float` |
| título, autor, nomes dos leitores | `char[]` |
| observações | `char *` (alocado com `malloc`) |

## Regras de negócio

- Cada leitor pode ter no máximo **3** empréstimos ativos (somando todos os livros).
- O leitor é identificado pelo nome, sem diferenciar maiúsculas de minúsculas.
- Cada livro pode ter no máximo **10** exemplares.
- Não é possível remover um livro com empréstimo ativo.
- O novo total de exemplares, na edição, não pode ser menor que a quantidade emprestada.
- O vetor começa com capacidade 2 e dobra com `realloc` quando enche.

## Compilação e execução

```bash
gcc -Wall -Wextra -o programa main.c
./programa
```

No Windows (MinGW): `programa.exe`.

Mantenha `biblioteca.dat` na mesma pasta do executável para que os dados sejam carregados.

## Arquivos gerados

- `biblioteca.dat`: dados em formato binário.
- `relatorio_biblioteca.txt`: relatório em texto.

Exemplos de ambos estão na pasta `exemplos/`.

## Análise de memória

Compilação com AddressSanitizer (Linux ou WSL):

```bash
gcc -Wall -Wextra -fsanitize=address -g -o programa_asan main.c
ASAN_OPTIONS=detect_leaks=1 ./programa_asan
```

Cenários testados: cadastro (com expansão do vetor), entrada inválida, código duplicado, listagem, buscas, edição, empréstimos, limite por leitor, devolução, remoção, salvar, carregar, consulta no arquivo e relatório. O resultado está em `exemplos/evidencia_memoria_asan.txt`: nenhum erro de acesso e nenhum vazamento.

## Capturas de tela

### Menu principal
![Menu principal](prints/Inicio.png)

### Cadastro de livros
![Cadastro de livros](prints/Cadastro.png)

### Listagem do acervo
![Listagem de livros e exemplares](prints/LivroseExemplares.png)

### Busca por código e por título/autor
![Busca por código e título](prints/BuscaporCodigoeTitulo.png)

### Edição e remoção de livros
![Adicionar e remover livros](prints/AdicianareRemover.png)

### Realização de empréstimo
![Realização de empréstimo](prints/Emprestimo.png)

### Consulta de empréstimos ativos e devolução
![Consulta e devolução](prints/ConsultaeDevolucao.png)

### Consulta direta no arquivo binário (`fseek` e `ftell`)
![Consulta direta no arquivo](prints/Consulta.png)

### Relatório gerado (`relatorio_biblioteca.txt`)
![Relatório da biblioteca](prints/Realatorio.png)

## Contribuição de cada integrante

| Integrante | Contribuição |
|---|---|
| Guilherme Crispim | Modelagem das estruturas de dados (`Livro` e `Biblioteca`), constantes e organização modular do código. |
| Ian Maciel | Persistência em arquivo binário (`fwrite`/`fread`), consulta direta com `fseek`/`ftell` e geração do relatório em TXT. |
| Breno Barros | Ponteiros e alocação dinâmica (`malloc`/`realloc`/`free`), liberação de memória e análise com AddressSanitizer. |
| Felipe Alexandrino | Implementação do CRUD de livros (cadastro, listagem, buscas por código e texto, edição, remoção) e validação de entradas. |
| Ryan Robert | Definição do escopo, documentação inicial, estruturação do menu interativo e revisão dos conceitos de ponteiros. |
| Murilo Novaes | Demonstração prática do sistema e testes finais. |
| Joao Pedro | Implementação das regras de negócio de empréstimos, devoluções, consulta de ativos e controle de limite por leitor. |