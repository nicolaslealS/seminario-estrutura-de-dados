#include "digital.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

/* Insere novas informacoes na arvore */ 
int inserir(PT raiz, char *palavra){
	PT atual = raiz;
	int i, pos;
	
	// Verifica se a raiz ou string sao validas
	if(raiz == NULL || palavra == NULL){
		return -1; // Retorna -1, pois a raiz ou string sao invalidas
	}
	
	// Verifica toda a palavra antes de alterar a arvore
	for(i = 0; palavra[i] != '\0'; i++){
		if(i >= TAM - 1 || posicao(palavra[i]) == -1){
			printf("Caracter invalido encontrado ou palavra longa. Insercao interrompida");
			return -1;
		}
	}
	
	// Vai do primeiro ao ultimo caracter da polavra ate o \0 para terminar a busca
	for(i = 0; palavra[i] != '\0'; i++){
		pos = posicao(palavra[i]);
		
		// Cria um novo caminho para a arvore caso nao exista para esse caracter
		if(atual ->c[pos] == NULL){
			atual->c[pos] =  criarNo();
		}
		
		// Avanca para um proximo nivel da arvores
		atual = atual ->c[pos];
	}
	// Verifica se a palavra ja existe
	if(atual->fim == true){
		printf("A palavra ja esta inserida na arvore.\n");
		return 0; // Retorna 0, ja que o valor ja existe
	}
	
	// Coloca o ultimo no como fim da palavra e armazena toda a string
	atual->fim = true;
	strcpy(atual->palavra, palavra);
	
	return 1; // Retorna 1 para indicar que a insercao foi bem sucedida
}

//Busca algum elemento na arvore. Retorna 1 se for encontrado, 0 se nao encontrar e -1 se tiver caracter invalido
int buscar(PT r, char *palavra){
	PT atual = r;
	int i, pos;
	
	// Olha se esta vazia ou a string e invalida retornando -1
	if(r == NULL || palavra ==  NULL){
		return -1;
	}
	
	//Percorre do inicio ao fim da string
	for(i = 0; palavra[i] != '\0'; i++){
		pos = posicao(palavra[i]);
		
		// Se houver caracter invalido retorna -1
		if(pos == -1){
			return -1;
		}
		
		// Se o caminho para a palavra nao existe, ela nao esta na arvore, assim retornando 0
		if(atual->c[pos] == NULL){
			return 0;
		}
		
		// Avanca o no
		atual = atual->c[pos];
	}
	
	// Verifica se o final e o encerramento da palavra procurada, retornando 1 caso seja verdade
	if(atual->fim == true){
		return 1;
	}
	// Retorna 0 se a palavra nao for encontrada
	return 0;
}



