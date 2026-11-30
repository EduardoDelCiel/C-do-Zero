#include <stdio.h>    // printf, scanf, FILE, fopen, fclose, fscanf, fprintf
#include <string.h>   // strlen
#include <stdlib.h>   // srand, rand, exit
#include <time.h>     // time
#include <ctype.h>    // toupper, isalpha
#include "forca.h"    // protótipos e constantes do jogo

char palavrasecreta[tamanho_palavra];
char chutes[26];      // no máximo 26 letras diferentes (A-Z)
int tentativas = 0;

void abertura(void) {
    printf("/****************/\n");
    printf("/ Jogo de Forca */\n");
    printf("/****************/\n\n");
}

void chuta(void) {
    char chute;
    printf("Qual letra? ");
    scanf(" %c", &chute);

    // as palavras estão em maiúsculo, então 'a' e 'A' contam como a mesma letra
    chute = toupper(chute);

    if(!isalpha(chute)) {
        printf("Digite apenas letras!\n\n");
        return;
    }

    // não deixa repetir letra (e garante que o vetor chutes nunca estoura)
    if(jachutou(chute)) {
        printf("Voce ja chutou a letra %c!\n\n", chute);
        return;
    }

    chutes[tentativas] = chute;
    tentativas++;
}

int jachutou(char letra) {
    for(int j = 0; j < tentativas; j++) {
        if(chutes[j] == letra) return 1;
    }
    return 0;
}

void desenhaforca(void) {
    int erros = chuteserrados();

    printf("  _______       \n");
    printf(" |/      |      \n");
    printf(" |      %c%c%c  \n", (erros>=1?'(':' '), (erros>=1?'_':' '), (erros>=1?')':' '));
    printf(" |      %c%c%c  \n", (erros>=3?'\\':' '), (erros>=2?'|':' '), (erros>=3?'/': ' '));
    printf(" |       %c     \n", (erros>=2?'|':' '));
    printf(" |      %c %c   \n", (erros>=4?'/':' '), (erros>=4?'\\':' '));
    printf(" |              \n");
    printf("_|___           \n\n");

    printf("Voce ja deu %d chutes\n", tentativas);

    int tamanho = strlen(palavrasecreta);
    for(int i = 0; i < tamanho; i++) {
        if(jachutou(palavrasecreta[i])) {
            printf("%c ", palavrasecreta[i]);
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

void adicionapalavra(void) {
    char quer;
    printf("\nDeseja adicionar uma nova palavra? (S/N) ");
    scanf(" %c", &quer);

    if(toupper(quer) == 'S') {
        char novapalavra[tamanho_palavra];
        printf("Qual a nova palavra? ");
        scanf("%19s", novapalavra);  // lê no máximo 19 letras (+ o '\0')

        // salva sempre em maiúsculo, igual às outras palavras
        int tamanho = strlen(novapalavra);
        for(int i = 0; i < tamanho; i++) {
            novapalavra[i] = toupper(novapalavra[i]);
        }

        FILE *f = fopen("palavras.txt", "r+");
        if(f == 0){
            printf("Erro ao abrir o banco de palavras\n");
            exit(1);
        }

        int qtd;
        fscanf(f, "%d", &qtd);
        qtd++;

        fseek(f, 0, SEEK_SET);
        fprintf(f, "%d", qtd);

        fseek(f, 0, SEEK_END);
        fprintf(f, "\n%s", novapalavra);

        fclose(f);
        printf("Palavra %s adicionada!\n", novapalavra);
    }
}

void escolhepalavra(void) {
    FILE *f = fopen("palavras.txt", "r");
    if(f == 0){
        printf("Erro ao abrir o banco de palavras\n");
        exit(1);
    }

    int qtd;
    fscanf(f, "%d", &qtd);

    srand(time(0));
    int idx = rand() % qtd;

    for (int i = 0; i <= idx; i++) {
        fscanf(f, "%19s", palavrasecreta);
    }

    fclose(f);
}

int ganhou(void) {
    int tamanho = strlen(palavrasecreta);
    for(int i = 0; i < tamanho; i++) {
        if(!jachutou(palavrasecreta[i])) return 0;
    }
    return 1;
}

int chuteserrados(void) {
    int erros = 0;
    int tamanho = strlen(palavrasecreta);
    for (int i = 0; i < tentativas; i++) {
        int existe = 0;
        for (int j = 0; j < tamanho; j++) {
            if (chutes[i] == palavrasecreta[j]){
                existe = 1;
                break;
            }
        }
        if(!existe) erros++;
    }
    return erros;
}

int enforcou(void) {
    return chuteserrados() >= 5;
}

int main() {
    abertura();
    escolhepalavra();

    do {
        desenhaforca();
        chuta();
    } while (!ganhou() && !enforcou());

    desenhaforca();

    if (ganhou()) {
        printf("\nParabens, voce ganhou!\n");
        printf("A palavra secreta eh %s\n", palavrasecreta);
    } else {
        printf("\nVoce perdeu! A palavra secreta era **%s**\n", palavrasecreta);
    }

    adicionapalavra();

    return 0;
}
