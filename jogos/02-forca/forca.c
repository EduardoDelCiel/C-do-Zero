#include <stdio.h>    // printf, scanf, FILE, fopen, fclose, fscanf, fprintf
#include <string.h>   // strlen
#include <stdlib.h>   // srand, rand, exit
#include <time.h>     // time
#include "forca.h"    // protótipos e constantes do jogo

char palavrasecreta[tamanho_palavra];
char chutes[26];
int tentativas = 0;

void abertura() {
    printf("/****************/\n");
    printf("/ Jogo de Forca */\n");
    printf("/****************/\n\n");
}

void chuta() {
    char chute;
    printf("Qual letra? ");
    scanf(" %c", &chute);

    chutes[tentativas] = chute;
    tentativas++;
}

int jachutou(char letra) {
    for(int j = 0; j < tentativas; j++) {
        if(chutes[j] == letra) return 1;
    }
    return 0;
}

void desenhaforca() {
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

    for(int i = 0; i < strlen(palavrasecreta); i++) {
        if(jachutou(palavrasecreta[i])) {
            printf("%c ", palavrasecreta[i]);
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

void adicionapalavra() {
    char quer;
    printf("Deseja adicionar uma nova palavra? (S/N)\n ");
    scanf(" %c", &quer);

    if(quer == 'S') {
        char novapalavra[tamanho_palavra];
        printf("Qual a nova palavra? ");
        scanf("%s", novapalavra);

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
    }
}

void escolhepalavra() {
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
        fscanf(f, "%s", palavrasecreta);
    }

    fclose(f);
}

int ganhou() {
    for(int i = 0; i < strlen(palavrasecreta); i++) {
        if(!jachutou(palavrasecreta[i])) return 0;
    }
    return 1;
}

int chuteserrados() {
    int erros = 0;
    for (int i = 0; i < tentativas; i++) {
        int existe = 0;
        for (int j = 0; j < strlen(palavrasecreta); j++) {
            if (chutes[i] == palavrasecreta[j]){
                existe = 1;
                break;
            }
        }
        if(!existe) erros++;
    }
    return erros;
}

int enforcou() {
    return chuteserrados() >= 5;
}

int main() {
    abertura();
    escolhepalavra();

    do {
        desenhaforca();
        chuta();
    } while (!ganhou() && !enforcou());

    if (ganhou()) {
        desenhaforca();
        printf("\nParabens, voce ganhou!\n");
        printf("A palavra secreta eh %s", palavrasecreta);

        
    } else {
        printf("\nVoce perdeu! A palavra secreta era **%s**\n\n", palavrasecreta);
    }

    adicionapalavra();
}
