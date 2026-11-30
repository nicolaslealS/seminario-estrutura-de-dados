#include "digital.h"

// Cria e inicializa um novo no
PT criarNo(void)
{
    PT novo;
    int i;

    novo = (PT) malloc(sizeof(NO));

    // Se nao houver memoria, o programa encerra
    if (novo == NULL) {
        printf("Erro: memoria insuficiente\n");
        exit(1);
    }

    /* 	Comeca com a palavra vazia, sem fim de palavra
    	e com os 36 filhos apontando para NULL. */
    novo->palavra[0] = '\0';
    novo->fim = false;
    for (i = 0; i < MAX; i++)
        novo->c[i] = NULL;

    return novo;
}

/* 	Converte um caractere na posicao do vetor.
	'a'...'z' = 0...25 e '0'...'9' = 26...35.
	Retorna -1 se o caractere for invalido (acento, espaco, simbolo). */
int posicao(char d)
{
    /* 	Converte maiuscula em minuscula. O evita erro
    	com letras acentuadas, que no Windows viram valores negativos. */
    d = (char) tolower((unsigned char) d);

    // Letras: 'a' - 'a' = 0, 'b' - 'a' = 1, ..., 'z' - 'a' = 25
    if (d >= 'a' && d <= 'z')
        return d - 'a';

    // Numeros: vem depois das 26 letras, entao '0' = 26, ..., '9' = 35
    if (d >= '0' && d <= '9')
        return d - '0' + 26;

    return -1;
}
