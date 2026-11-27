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
2. `norminette -R CheckForbiddenSourceHeader`, se estiver instalada (igual à Moulinette)
3. Avisa se o aluno deixou uma `main` ativa
4. Compila com `-Wall -Wextra -Werror`
5. Funções proibidas (via `nm`), conforme o subject de cada exercício
   ("Nenhuma" ou só `write`)
6. Roda com timeout (detecta segfault, loop infinito etc.)
7. Compara a saída **byte a byte** com uma implementação de referência rodando
   com a mesma main. Com `--main`, a referência também usa a sua main, então
   você pode escrever o teste que quiser e ainda saber se o resultado está certo.

### Detalhes de alguns exercícios

- **strcmp / strncmp (C03)**: o `man` só garante o *sinal* do retorno, então é
  o sinal que é comparado (o valor exato pode variar entre implementações).
- **ft_print_memory (C02 ex12)**: o endereço muda a cada execução, então o
  tester troca o endereço por `<base>+deslocamento`, conferindo antes se o
  aluno imprimiu o endereço certo. Se não imprimiu, aparece `ENDERECO_ERRADO(...)`.
- **ft_atoi (C04)**: segue o subject (aceita vários `+`/`-`), não o `atoi` da libc.
- Alguns testes usam caracteres acima de 127 (ex.: `\x80`, `\xff`); erro só
  nesses casos geralmente é por usar `char` em vez de `unsigned char`.

## Sua própria main

Basta declarar o protótipo e chamar a função. Pode usar `printf` à vontade:
o tester deixa o stdout sem buffer, então a ordem com o `write` do aluno fica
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

## Adicionar novas listas (C01, C02...)

Crie `lists/<LISTA>/exNN/` com:

- `config` — `FILE=nome_do_arquivo.c` e `ALLOWED="write"` (funções permitidas)
- `main.c` — a main padrão de teste
- `ref.c` — implementação correta (opcional; sem ela o tester só mostra a saída)
- opcional no config: `FILTER=script.sh` — filtro aplicado às duas saídas antes
  de comparar (usado no `ft_print_memory`)

## Listas disponíveis

| Lista | Exercícios |
|-------|-----------|
| C00 | ft_putchar, ft_print_alphabet, ft_print_reverse_alphabet, ft_print_numbers, ft_is_negative, ft_print_comb, ft_print_comb2, ft_putnbr, ft_print_combn |
| C01 | ft_ft, ft_ultimate_ft, ft_swap, ft_div_mod, ft_ultimate_div_mod, ft_putstr, ft_strlen, ft_rev_int_tab, ft_sort_int_tab |
| C02 | ft_strcpy, ft_strncpy, ft_str_is_alpha, ft_str_is_numeric, ft_str_is_lowercase, ft_str_is_uppercase, ft_str_is_printable, ft_strupcase, ft_strlowcase, ft_strcapitalize, ft_strlcpy, ft_putstr_non_printable, ft_print_memory |
| C03 | ft_strcmp, ft_strncmp, ft_strcat, ft_strncat, ft_strstr, ft_strlcat |
| C04 | ft_strlen, ft_putstr, ft_putnbr, ft_atoi, ft_putnbr_base, ft_atoi_base |
