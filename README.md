# ftest — testa os exercícios de C da Piscine 42 com a sua própria main

Na correção, muitos exercícios são só funções, sem `main`. O `ftest` compila o
arquivo do aluno **sozinho** e linka com uma main que vem pronta no tester, ou
com a **sua** main. Se o aluno deixou uma `main` descomentada, ela é renomeada
automaticamente e não atrapalha.

Cobre as listas **C00 a C13** (todos os 109 exercícios), seguindo os subjects:
nomes dos arquivos, protótipos e funções permitidas.

## Instalação

```sh
git clone -b ccr-8fc42148-srl83q https://github.com/guilhermep1/42-ex-compiler.git ~/42-ex-compiler
bash ~/42-ex-compiler/install.sh
source ~/.zshrc        # ou ~/.bashrc, ou abra um terminal novo
ftest --help
```

O `install.sh` só adiciona um alias `ftest` no `~/.zshrc` / `~/.bashrc` (sem
sudo). Para atualizar: `cd ~/42-ex-compiler && git pull`. Para desinstalar:
`bash ~/42-ex-compiler/install.sh --uninstall`.

## Modo "às claras" (para corrigir junto com o aluno)

Você entra na pasta do exercício do aluno e puxa a main de teste. Nada é
compilado nem executado pelo tester: você digita o `cc` na frente da pessoa,
e ela pode ler a main inteira.

```sh
cd ~/correcao/fulano/ex07
ftest pull C00 ex07      # (o ex07 pode ser omitido se a pasta se chama ex07)
```

Isso cria na pasta:

- `ftest_main.c`: uma main **curta**, do jeito que um aluno escreveria (o
  protótipo e algumas chamadas com `printf`/`write`), com a saída esperada
  num comentário no fim do arquivo;
- `ftest_esperado.txt`: a mesma saída esperada, para conferir com `diff`;
- quando precisa: `ftest_comandos.sh` (programas com argumentos),
  `ftest_arquivos/` (arquivos usados nos testes), os arquivos que "nós
  fornecemos" segundo o subject (`ft_stock_str.h`, `ftest_create_elem.c`...).

E mostra os comandos para você digitar, por exemplo:

```sh
cc -Wall -Wextra -Werror ft_putnbr.c ftest_main.c
./a.out | cat -e
./a.out | diff - ftest_esperado.txt && echo OK
```

No `diff`, as linhas com `<` são o que o programa do aluno imprimiu e as com
`>` são o esperado. Sem diferença, aparece `OK`.

A saída esperada é gerada compilando **a mesma `ftest_main.c`** com uma
implementação de referência (ou, nas C10, com o próprio `cat`/`tail`/`hexdump`
do sistema).

Depois da correção:

```sh
ftest clean     # apaga só o que o pull criou (e o a.out)
```

## Modo automático

```sh
./ftest C00 ~/correcao/fulano              # todos os exercícios
./ftest C00 ~/correcao/fulano ex07 ex08    # só alguns
./ftest C00 git@vogsphere...:intra-uuid-x  # clona o repositório e testa
./ftest C00 ~/correcao/fulano ex07 --main minha_main.c   # usa a SUA main
```

Opções: `--main <arquivo.c>`, `--show` (mostra a saída mesmo quando passa),
`--no-norm` (pula a norminette). Variáveis: `CC`, `FTEST_TIMEOUT` (padrão 5s).

## O que é verificado

Para todo exercício:

1. Os arquivos de entrega existem com o nome certo (e avisa se há arquivos extras)
2. `norminette -R CheckForbiddenSourceHeader` (+ `-R CheckDefine` na C08), se instalada
3. Compila com `cc -Wall -Wextra -Werror`
4. Funções proibidas (via `nm`), conforme o subject de cada exercício
5. Roda com timeout (detecta segfault, double free, loop infinito)
6. Compara a saída **byte a byte** com uma implementação de referência rodando
   com os mesmos testes. Com `--main`, a referência também usa a sua main.

E conforme o tipo de exercício:

| Tipo | Listas | Como é testado |
|------|--------|----------------|
| Função | C00–C05, C07, C08, C11, C12, C13 | arquivo do aluno + main do tester (ou a sua) |
| Header (`.h`) | C08 ex00–ex03 | a main do subject inclui o header do aluno e tem que compilar com as flags |
| Programa | C06, C10, C11 ex05 | roda o programa do aluno com vários argumentos e compara cada comando |
| Makefile | C10, C11 ex05 | `make`, executável com o nome certo, `make clean`, `make fclean`, `make` de novo |
| Verificação própria | C09 ex00, ex01 | roda o `libft_creator.sh` / testa o Makefile com os nossos arquivos (veja abaixo) |

### Detalhes por lista

- **C02 ex12 `ft_print_memory`**: o endereço muda a cada execução, então ele é
  trocado por `<base>+deslocamento`, depois de conferir se o aluno imprimiu o
  endereço certo. Se não imprimiu, aparece `ENDERECO_ERRADO(...)`.
- **C03 `strcmp`/`strncmp`**: só o *sinal* do retorno é comparado (é o que o
  `man` garante).
- **C04 `ft_atoi`**: segue o subject (aceita vários `+`/`-`), não o `atoi` da libc.
- **C05**: `ft_sqrt`, `ft_is_prime` e `ft_find_next_prime` são testados com
  valores perto de `INT_MAX`. Solução lenta demais dá TIMEOUT.
- **C08 ex04/ex05**: o tester fornece o `ft_stock_str.h` e o "nosso"
  `ft_show_tab` / `ft_strs_to_tab`, como no subject.
- **C09 ex00**: roda `sh libft_creator.sh`, confere se a `libft.a` tem as 5
  funções e linka uma main com ela.
- **C09 ex01**: pega **só o Makefile** do aluno e testa com os nossos `srcs/` e
  `includes/`. Confere se: exibe os comandos, usa `cc -Wall -Wextra -Werror`
  nessa ordem, `.o` ficam ao lado dos `.c`, **não usa curingas** (há um `.c`
  armadilha em `srcs/`), não recompila sem necessidade (rodar `make` 2x e mudar
  um só `.c`), e as regras `clean`, `fclean`, `re`, `all` e `libft.a`.
- **C10**: `ft_cat`, `ft_tail -c` e `ft_hexdump -C` são comparados com os
  comandos **do próprio sistema** (`cat`, `tail`, `hexdump`). As mensagens de
  erro não são comparadas palavra por palavra (cada um escreve a sua), só se
  saiu alguma coisa no stderr. Elas aparecem na tela para você julgar. O
  `hexdump` precisa estar instalado (no Ubuntu: pacote `bsdextrautils`).
  O limite de ~30 KB do buffer do `ft_cat` não é verificado.
- **C10 ex00**: o subject em português traduziu as mensagens de erro ("Nome do
  arquivo faltando."); o tester mostra o que o aluno escreveu, sem exigir uma
  versão específica.
- **C11 ex04 `ft_is_sort`**: arrays em ordem decrescente contam como ordenados
  (é como a moulinette avalia).
- **C11 ex05 `do-op`**: os casos do exemplo do subject, mais outros.
- **C12 / C13**: a partir do ex01, o tester fornece o próprio `ft_create_elem` /
  `btree_create_node`, como diz o subject. Se o aluno definir a dele também, o
  tester avisa (na moulinette isso dá erro de definição dupla). No C12 ex08 é
  usado o nosso `ft_list.h`.
- **C12 ex10–ex17**: o protótipo do subject (`int (*cmp)()`) dá erro
  `-Wdeprecated-non-prototype` com `-Werror` no clang 15+ (o `cc` do Mac). No
  gcc compila. O tester avisa quando isso acontece; a decisão é sua.
- Alguns testes usam caracteres acima de 127 (ex.: `\x80`, `\xff`). Errar só
  nesses geralmente é por usar `char` em vez de `unsigned char`.

## Sua própria main

Basta declarar o protótipo e chamar a função. Pode usar `printf` à vontade: o
tester deixa o stdout sem buffer, então a ordem com o `write` do aluno fica
certa. Se quiser, inclua `"tlib.h"` para ter `t_str()` / `t_bytes()`, que
mostram strings com os caracteres invisíveis escapados.

```c
#include <unistd.h>

void	ft_putnbr(int nb);

int	main(void)
{
	ft_putnbr(-2147483648);
	write(1, "\n", 1);
	return (0);
}
```

## Estrutura (para adicionar ou mudar testes)

```
ftest                 o script
lib/common.sh         funções compartilhadas
lib/pull.sh           ftest pull / ftest clean
lib/tlib.h            helpers para as mains
lib/unbuffered.c      deixa o stdout sem buffer
lists/<LISTA>/_shared arquivos usados por vários exercícios da lista
lists/<LISTA>/exNN/
  config              configuração do exercício (veja abaixo)
  main.c              main curta, copiada pelo "ftest pull"
  main_full.c         main completa (mais casos de teste), usada pelo modo automático
  ref.c ou ref/       implementação correta (ou ref.sh: comando do sistema)
  tests               (programas) um comando por linha; $P é o programa
  files/              arquivos copiados para a pasta onde o teste roda
  check.sh            (TYPE=custom) verificação própria
```

Variáveis do `config`:

| Variável | Significado |
|----------|-------------|
| `FILE` | arquivos de entrega (separados por espaço) |
| `ALLOWED` | funções permitidas |
| `TYPE` | `func` (padrão), `prog` (programa com main própria) ou `custom` |
| `BUILD` / `BIN` | `BUILD=make` compila com o Makefile do aluno; `BIN` é o nome do executável |
| `PROVIDE` | arquivos que "nós fornecemos" (`.h` entram no include, `.c` são linkados) |
| `PROVIDED_FUNCS` | funções fornecidas pela moulinette (avisa se o aluno definir) |
| `STDERR` | `loose` = só verifica se há mensagem de erro, sem comparar o texto |
| `FILTER` | script aplicado às duas saídas antes de comparar |
| `REQUIRES` | comandos do sistema necessários para a referência |
| `EXTRA_OK` | `1` = não avisa sobre arquivos extras (exercícios com Makefile) |
| `NORM_RULES` | regras `-R` da norminette |
| `TIMEOUT_SECS` | timeout específico do exercício |
