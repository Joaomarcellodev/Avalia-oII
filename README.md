# Analisador de código HTML com Flex

Trabalho Prático II da disciplina de Compiladores: um analisador de documentos
HTML construído com a ferramenta **Flex**. O programa percorre o documento,
exibe a sua **estrutura hierárquica** (tags, atributos e conteúdos) e, ao
final, as estatísticas pedidas:

- quantidade de pares de tags HTML;
- quantidade de linhas do arquivo;
- quantidade de caracteres do conteúdo exibido pela página.

## Requisitos

- `flex`
- `gcc`
- `make`

No Debian/Ubuntu: `sudo apt install flex gcc make`.

## Compilação

```sh
make
```

Gera o executável `html_analyzer`. Para apagar os arquivos gerados:

```sh
make clean
```

## Uso

Passando um arquivo `.html` como argumento:

```sh
./html_analyzer tests/complete.html
```

Sem argumento, o documento é lido da entrada padrão (teclado ou pipe).
Ao digitar, finalize com `Ctrl+D`:

```sh
./html_analyzer
./html_analyzer < tests/simple.html
```

`./html_analyzer --help` mostra a ajuda.

## Exemplo de saída

```
===== ESTRUTURA HIERÁRQUICA =====

<html>
├── <head>
│   └── <title>
│       └── "Simple page"
└── <body>
    ├── <h1>
    │   └── "Hello"
    └── <p>
        └── "First paragraph."

=========== ESTATÍSTICAS ===========

● Quantidade de pares de tags HTML: 6;
● Quantidade de linhas: 9;
● Quantidade de caracteres do conteúdo: 32.
```

Na árvore:

- `<tag atributo="valor">` é um elemento, com seus atributos;
- `"texto"` é um conteúdo textual exibido pela página;
- `[texto]` é o conteúdo de `<script>` ou `<style>`, que não é exibido;
- a declaração `<!DOCTYPE ...>` aparece no topo, quando existir.

## Testes

```sh
make test
```

Executa o analisador sobre cada arquivo de `tests/*.html` e compara a saída
com o resultado esperado em `tests/expected/`. Também verifica que a leitura
pela entrada padrão produz o mesmo resultado que a leitura pelo arquivo.

## Entrega

```sh
make dist
```

Gera `trabalho-pratico-2-html-analyzer.zip` com os arquivos-fonte, o
`Makefile` e os testes.

## Organização do código

| Arquivo | Responsabilidade |
| --- | --- |
| `lexer.l` | Especificação do Flex: reconhece tags, atributos, textos, comentários, DOCTYPE, `<script>` e `<style>`. |
| `html_builder.c/.h` | Monta a árvore do documento a partir dos eventos do analisador léxico (pilha de tags abertas). |
| `html_tree.c/.h` | Estrutura de dados da árvore e impressão hierárquica. |
| `text_utils.c/.h` | Normalização de espaços e contagem de caracteres (UTF-8 e entidades). |
| `stats.c/.h` | Contagem de linhas, pares de tags e caracteres do conteúdo. |
| `main.c` | Leitura do arquivo ou da entrada padrão e exibição dos resultados. |

### Estados do Flex

| Estado | Uso |
| --- | --- |
| `INITIAL` | Texto do documento e início das tags. |
| `TAG` | Interior de uma tag de abertura: nomes de atributos, `>` e `/>`. |
| `ATTR_VALUE` | Valor de um atributo: entre aspas duplas, simples ou sem aspas. |
| `COMMENT` | Comentários `<!-- ... -->`, descartados (inclusive as tags dentro deles). |
| `SCRIPT` / `STYLE` | Conteúdo bruto de `<script>` e `<style>`, onde `<` e `>` não são tags. |

## Critérios adotados

- **Linhas:** número de quebras de linha do arquivo; uma última linha sem
  `\n` no final também é contada.
- **Pares de tags:** cada tag de fechamento que fecha um elemento aberto conta
  um par. As tags `<br>` e `<img>`, que não têm fechamento, contam um par cada,
  como pede o enunciado. Os demais elementos vazios (`meta`, `link`, `input`,
  `hr`...) aparecem na árvore mas não são contados como par.
- **Caracteres do conteúdo:** soma dos caracteres dos textos exibidos, depois
  de remover os espaços de indentação e de reduzir sequências de espaços e
  quebras de linha a um único espaço, como faz o navegador. Marcações,
  comentários e o conteúdo de `<script>` e `<style>` não são contados.
  Letras acentuadas contam como um caractere (UTF-8), assim como as entidades
  (`&amp;`, `&copy;`, `&#169;`).
- Nomes de tags e de atributos são reconhecidos sem diferenciar maiúsculas e
  minúsculas.
- Conforme o enunciado, o documento não é validado: considera-se que os
  arquivos de entrada estão bem formados.
