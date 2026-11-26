# ftest — testa exercícios de C da 42 com a sua própria main

Na correção, muitos exercícios são só funções, sem `main`. O `ftest` compila o
arquivo do aluno **sozinho** e linka com uma main que vem pronta no tester, ou
com a **sua** main. Se o aluno deixou uma `main` descomentada, ela é renomeada
automaticamente (`-Dmain=...`) e não atrapalha.

## Uso

```sh
./ftest C00 ~/correcao/fulano              # todos os exercícios
./ftest C00 ~/correcao/fulano ex07 ex08    # só alguns
./ftest C00 git@vogsphere...:intra-uuid-x  # clona o repositório e testa
./ftest C00 ~/correcao/fulano ex07 --main minha_main.c   # usa a SUA main
```

Opções: `--main <arquivo.c>`, `--show` (mostra a saída mesmo quando passa),
`--no-norm` (pula a norminette). Variáveis: `CC`, `FTEST_TIMEOUT` (padrão 5s).

## O que é verificado em cada exercício

1. O arquivo existe com o nome certo (e avisa se tem arquivos extras na pasta)
2. `norminette`, se estiver instalada
3. Avisa se o aluno deixou uma `main` ativa
4. Compila com `-Wall -Wextra -Werror`
5. Funções proibidas (via `nm`; na C00 só `write` é permitida)
6. Roda com timeout (detecta segfault, loop infinito etc.)
7. Compara a saída **byte a byte** com uma implementação de referência rodando
   com a mesma main. Com `--main`, a referência também usa a sua main, então
   você pode escrever o teste que quiser e ainda saber se o resultado está certo.

## Sua própria main

Basta declarar o protótipo e chamar a função:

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

## Adicionar novas listas (C01, C02...)

Crie `lists/<LISTA>/exNN/` com:

- `config` — `FILE=nome_do_arquivo.c` e `ALLOWED="write"` (funções permitidas)
- `main.c` — a main padrão de teste
- `ref.c` — implementação correta (opcional; sem ela o tester só mostra a saída)

## Listas disponíveis

- **C00**: ft_putchar, ft_print_alphabet, ft_print_reverse_alphabet,
  ft_print_numbers, ft_is_negative, ft_print_comb, ft_print_comb2, ft_putnbr,
  ft_print_combn
