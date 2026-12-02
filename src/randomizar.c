#include "randomizar.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* Gera um numero aleatorio dentro de um limite */
static unsigned long numeroAleatorio(unsigned long limite)
{
    double fracao;

    fracao = ((double) rand() +
             ((double) rand() / ((double) RAND_MAX + 1.0))) /
             ((double) RAND_MAX + 1.0);

    return (unsigned long) (fracao * limite);
}

/* Compara duas palavras para a ordenacao */
static int compararPalavras(const void *a, const void *b)
{
    return strcmp((const char *) a, (const char *) b);
}

/* Verifica se a linha possui somente letras */
static int palavraValida(char *palavra)
{
    int i;

    if (palavra[0] == '\0') {
        return false;
    }

    for (i = 0; palavra[i] != '\0'; i++) {
        palavra[i] = (char) tolower((unsigned char) palavra[i]);

        if (palavra[i] < 'a' || palavra[i] > 'z') {
            return false;
        }
    }

    return true;
}

/* Embaralha os dados */
static void embaralharDados(char dados[QTD_TOTAL][TAM_DADO])
{
    int i, j;
    char temporario[TAM_DADO];

    for (i = 0; i < QTD_TOTAL - 1; i++) {
        j = i + (int) numeroAleatorio(QTD_TOTAL - i);

        strcpy(temporario, dados[i]);
        strcpy(dados[i], dados[j]);
        strcpy(dados[j], temporario);
    }
}

/* Gera as palavras e os numeros aleatorios */
int gerarDados(char dados[QTD_TOTAL][TAM_DADO], const char *arquivoTxt)
{
    FILE *arquivo;
    char linha[256];

    char (*palavras)[TAM_DADO];
    char (*tempPalavras)[TAM_DADO];

    char temporario[TAM_DADO];

    int capacidade;
    int quantidade;
    int quantidadeUnica;
    int i, j;
    int sementeado;

    int *numerosUsados;

    unsigned long numero;

    static int jaSemeado = 0;

    if (dados == NULL || arquivoTxt == NULL) {
        return 0;
    }

    arquivo = fopen(arquivoTxt, "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo: %s\n", arquivoTxt);
        return 0;
    }

    capacidade = 1024;
    quantidade = 0;

    palavras = (char (*)[TAM_DADO]) malloc(
        capacidade * sizeof(*palavras)
    );

    if (palavras == NULL) {
        printf("Erro ao alocar memoria para as palavras.\n");
        fclose(arquivo);
        return 0;
    }

    /* Le todas as palavras do arquivo */
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        /* Descarta linhas maiores que o limite do buffer */
        if (strchr(linha, '\n') == NULL && !feof(arquivo)) {
            while (fgets(linha, sizeof(linha), arquivo) != NULL) {
                if (strchr(linha, '\n') != NULL) {
                    break;
                }
            }

            continue;
        }

        /* Remove quebra de linha */
        linha[strcspn(linha, "\r\n")] = '\0';

        if (!palavraValida(linha)) {
            continue;
        }

        if (strlen(linha) >= TAM_DADO) {
            continue;
        }

        /* Aumenta o vetor caso nao haja espaco */
        if (quantidade >= capacidade) {
            capacidade = capacidade * 2;

            tempPalavras = (char (*)[TAM_DADO]) realloc(
                palavras,
                capacidade * sizeof(*palavras)
            );

            if (tempPalavras == NULL) {
                printf("Erro ao aumentar memoria das palavras.\n");

                free(palavras);
                fclose(arquivo);

                return 0;
            }

            palavras = tempPalavras;
        }

        strcpy(palavras[quantidade], linha);
        quantidade++;
    }

    fclose(arquivo);

    /* Verifica se encontrou palavras suficientes */
    if (quantidade < QTD_PALAVRAS) {
        printf("O arquivo possui poucas palavras validas.\n");
        free(palavras);
        return 0;
    }

    /* Ordena as palavras */
    qsort(
        palavras,
        quantidade,
        sizeof(*palavras),
        compararPalavras
    );

    /* Remove palavras repetidas */
    quantidadeUnica = 0;

    for (i = 0; i < quantidade; i++) {
        if (quantidadeUnica == 0 ||
            strcmp(palavras[i], palavras[quantidadeUnica - 1]) != 0) {

            strcpy(
                palavras[quantidadeUnica],
                palavras[i]
            );

            quantidadeUnica++;
        }
    }

    if (quantidadeUnica < QTD_PALAVRAS) {
        printf("Nao existem 1000 palavras diferentes no arquivo.\n");
        free(palavras);
        return 0;
    }

    /* Inicializa o gerador aleatorio apenas uma vez */
    if (!jaSemeado) {
        srand((unsigned int) time(NULL));
        jaSemeado = 1;
    }

    /* Seleciona 1000 palavras sem repeticao */
    for (i = 0; i < QTD_PALAVRAS; i++) {
        j = i + (int) numeroAleatorio(quantidadeUnica - i);

        strcpy(temporario, palavras[i]);
        strcpy(palavras[i], palavras[j]);
        strcpy(palavras[j], temporario);

        strcpy(dados[i], palavras[i]);
    }

    free(palavras);

    /* Controla os numeros que ja foram utilizados */
    numerosUsados = (int *) calloc(100001, sizeof(int));

    if (numerosUsados == NULL) {
        printf("Erro ao alocar memoria para os numeros.\n");
        return 0;
    }

    /* Gera 1000 numeros diferentes entre 0 e 100000 */
    for (i = 0; i < QTD_NUMEROS; i++) {

        do {
            numero = numeroAleatorio(100001);
        } while (numerosUsados[numero] == 1);

        numerosUsados[numero] = 1;

        sprintf(
            dados[QTD_PALAVRAS + i],
            "%lu",
            numero
        );
    }

    free(numerosUsados);

    /* Mistura palavras e numeros */
    embaralharDados(dados);

    return 1;
}
