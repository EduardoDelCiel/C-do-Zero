#include <stdio.h>   // printf, scanf
#include <stdlib.h>  // srand, rand
#include <time.h>    // time

int main() {

    // cabecalho do jogo
    printf("************************************\n");
    printf("* Bem vindo ao jogo de adivinhacao *\n");
    printf("************************************\n\n");

    // usa a hora atual como semente para o numero aleatorio mudar a cada jogo
    int segundos = time(0);
    srand(segundos);

    int numerogrande = rand();
    int numerosecreto = numerogrande % 100;  // numero entre 0 e 99

    int chute;
    int tentativas = 1;
    float pontos = 1000;
    float total = pontos;  // comeca com todos os pontos (se acertar de primeira, ganha 1000)
    int acertou = 0;

    int nivel;
    printf("Qual o nivel de dificuldade? \n");
    printf("(1) Facil (2) Medio (3) Dificil \n\n");
    printf("Escolha: ");
    scanf("%d", &nivel);

    int numerodetentativas;

    switch (nivel) {
        case 1:
            numerodetentativas = 20;
            break;
        case 2:
            numerodetentativas = 12;
            break;
        default:
            numerodetentativas = 6;
            break;
    }

    for (int i = 1; i <= numerodetentativas; i++) {

        printf("\nTentativa %d de %d\n", tentativas, numerodetentativas);
        printf("Qual e o seu chute? ");

        scanf("%d", &chute);
        printf("Seu chute foi %d\n", chute);

        if (chute < 0) {
            printf("Voce nao pode chutar numeros negativos! \n");
            i--;  // chute invalido nao gasta tentativa
            continue;
        }

        acertou = (chute == numerosecreto);
        int maior = chute > numerosecreto;

        if (acertou) {
            break;
        } else if (maior) {
            printf("Seu chute foi maior que o numero secreto! \n");
        } else {
            printf("Seu chute foi menor que o numero secreto! \n");
        }

        tentativas++;

        // cada chute errado tira 50 pontos
        float pontosperdidos = (tentativas - 1) * 50;
        total = pontos - pontosperdidos;
    }

    printf("\nFim de jogo! \n");

    if (acertou) {
        printf("Voce ganhou!! \n");
        printf("Voce acertou em %d tentativas! \n", tentativas);
        printf("Total de pontos: %.1f\n", total);
    } else {
        printf("Voce perdeu! Tente de novo! \n");
        printf("O numero secreto era %d\n", numerosecreto);
    }

    return 0;
}
