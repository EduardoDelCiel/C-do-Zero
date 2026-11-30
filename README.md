# C do Zero

Repositório onde eu guardo meus estudos de **Linguagem C**: exercícios, jogos e projetos que fiz enquanto aprendo a linguagem.

Ele junta os meus antigos repositórios `C` (jogo da forca) e `Jogo_de_adivinhacao.C` num lugar só, **com o histórico de commits original preservado**.

---

## Estrutura

```
c-do-zero/
├── jogos/
│   ├── 01-adivinhacao/
│   │   └── adivinhacao.c
│   └── 02-forca/
│       ├── forca.c
│       ├── forca.h
│       └── palavras.txt
├── .gitignore
└── README.md
```

---

## Projetos

### 01 · Jogo de Adivinhação

O computador sorteia um número secreto entre **0 e 99** e você tenta adivinhar. A cada chute o jogo diz se o número secreto é maior ou menor.

| Nível       | Tentativas |
|-------------|:----------:|
| (1) Fácil   | 20         |
| (2) Médio   | 12         |
| (3) Difícil | 6          |

**Pontuação:** você começa com **1000 pontos** e perde **50 a cada chute errado**. Chute negativo não vale e não gasta tentativa.

**O que usei:** `printf`/`scanf`, variáveis `int` e `float`, números aleatórios com `srand(time(0))` e `rand() % 100`, `switch/case` para os níveis, laço `for` com `break` e `continue`, `if / else if / else`, operadores relacionais e expressões que viram 0 ou 1 (`acertou = (chute == numerosecreto)`).

#### Como o jogo evoluiu

Dá pra ver a evolução nos commits:

1. **`jogo de adivinhaçao`**: primeira versão com `while` que só terminava quando o jogador acertava. Os pontos eram calculados pela distância do chute ao número secreto, usando `double` e casting (`(double)2`).
2. **`fix:game`** (feito numa branch `fix-game` e entregue por **Pull Request**): adicionei os níveis de dificuldade com `switch`, troquei o `while` por um `for` com limite de tentativas e mostrei vitória/derrota no final.
3. **`pontos fixed`**: ajustei o cálculo dos pontos para tirar 50 por erro.

### 02 · Jogo da Forca

O jogo sorteia uma palavra do arquivo `palavras.txt` e você chuta uma letra por vez. Com **5 erros** o boneco é enforcado. No final, dá para **adicionar uma palavra nova** ao banco de palavras.

**O que usei:**
- **Separação em arquivos:** `forca.h` com os protótipos e a constante `tamanho_palavra` (`#define`), e `forca.c` com a implementação.
- **Funções** com e sem retorno (`abertura`, `chuta`, `ganhou`, `enforcou`, `jachutou`...), usando `int` como verdadeiro/falso.
- **Variáveis globais** (`palavrasecreta`, `chutes`, `tentativas`) compartilhadas entre as funções.
- **Arrays e strings:** vetor de `char`, `strlen` e percorrer a palavra letra por letra.
- **Laços** `for` aninhados e `do { } while` no loop principal do jogo.
- **Operador ternário** (`erros >= 1 ? '(' : ' '`) para desenhar a forca aos poucos.
- **Arquivos:** `FILE *`, `fopen` nos modos `"r"` e `"r+"`, `fscanf`, `fprintf`, `fseek` com `SEEK_SET` e `SEEK_END`, `fclose` e tratamento de erro com `exit(1)`.
- **Caracteres:** `toupper` e `isalpha` da `ctype.h`.

---

## Tudo o que aprendi até aqui

| Assunto | Onde usei |
|---|---|
| Estrutura de um programa (`#include`, `main`, `return 0`) | Os dois jogos |
| Tipos `int`, `float`, `double` e `char` | Os dois jogos |
| `printf` com `%d`, `%f`, `%.1f`, `%c`, `%s` | Os dois jogos |
| `scanf` e o `&` (endereço da variável) | Os dois jogos |
| `scanf(" %c")`: o espaço antes do `%c` ignora o Enter que sobrou | Forca |
| Operadores aritméticos, `%` (resto da divisão), relacionais e lógicos (`&&`, `\|\|`, `!`) | Os dois jogos |
| Casting de tipos (`(double)2`) | Adivinhação (1ª versão) |
| `if / else if / else` | Os dois jogos |
| `switch / case / default` | Adivinhação |
| `while`, `for` e `do-while` | Os dois jogos |
| `break` e `continue` | Os dois jogos |
| Operador ternário `? :` | Forca |
| Números aleatórios (`srand`, `rand`, `time`) | Os dois jogos |
| Funções, parâmetros, retorno e protótipos | Forca |
| Arquivo de cabeçalho `.h` e constantes com `#define` | Forca |
| Variáveis globais | Forca |
| Arrays e strings (`char[]`, `strlen`, o `'\0'` no final) | Forca |
| Ponteiros (`FILE *f`) | Forca |
| Leitura e escrita de arquivos (`fopen`, `fscanf`, `fprintf`, `fseek`, `fclose`) | Forca |
| Bibliotecas `stdio.h`, `stdlib.h`, `time.h`, `string.h`, `ctype.h` | Os dois jogos |
| Git e GitHub: commits, branch e Pull Request | Adivinhação |

### Lições que os bugs me ensinaram

Ao organizar este repositório, alguns bugs foram corrigidos. Cada um ensina alguma coisa:

- **C diferencia maiúsculas de minúsculas:** as palavras da forca estão em maiúsculo, então chutar `a` contava como erro mesmo a palavra tendo `A`. A solução foi usar `toupper`.
- **Vetores não crescem sozinhos:** `chutes[26]` estourava se o jogador repetisse letras. Agora letra repetida não é aceita.
- **Sempre limite o `scanf` de string:** `scanf("%s")` escreve além do vetor se a palavra for grande. Com `%19s` ele lê no máximo 19 letras (sobra 1 lugar para o `'\0'`).
- **Valor inicial importa:** no jogo de adivinhação, quem acertava de primeira ficava com 0 pontos, porque o total só era calculado depois de um erro.
- **`continue` dentro do `for` ainda conta a volta:** o chute negativo gastava uma tentativa sem o jogador perceber.
- **Acentos ocupam mais de um `char`:** em UTF-8 o `Ç` usa 2 bytes, então não dá para chutá-lo com `scanf(" %c")`. Por isso o `palavras.txt` usa palavras sem acento.
- **Executável não vai pro Git:** `.exe` é gerado ao compilar, por isso agora está no `.gitignore`.

---

## Como compilar e jogar

Você precisa de um compilador C, como o **GCC** (no Windows dá para usar o MinGW).

### Jogo de Adivinhação

```bash
cd jogos/01-adivinhacao
```

```bash
gcc adivinhacao.c -o adivinhacao
```

```bash
./adivinhacao
```

> No Windows, rode `adivinhacao.exe`.

### Jogo da Forca

O jogo lê o `palavras.txt` da pasta atual, então ele precisa rodar **dentro da pasta `02-forca`**.

```bash
cd jogos/02-forca
```

```bash
gcc forca.c -o forca
```

```bash
./forca
```

> No Windows, rode `forca.exe`.

### Formato do `palavras.txt`

A primeira linha é a quantidade de palavras e depois vem uma palavra por linha, em maiúsculo e sem acento:

```
31
ABACAXIZEIRO
AERONAUTICA
...
```

---

## Próximos passos

Ideias para continuar evoluindo:

- [ ] Tratar entradas inválidas no `scanf` (por exemplo, digitar uma letra quando o jogo pede um número)
- [ ] Mostrar na forca as letras que já foram chutadas
- [ ] Corrigir a contagem do `palavras.txt` quando ela ganha um dígito (de 99 para 100 palavras), já que o `fprintf` escreve por cima da quebra de linha
- [ ] Novos exercícios: ponteiros, `struct`, alocação dinâmica (`malloc`/`free`)
