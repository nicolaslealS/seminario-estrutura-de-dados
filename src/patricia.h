#ifndef PATRICIA_H
#define PATRICIA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define true 1	// True é trocado por 1
#define false 0	// false é trocado por 0

#define TAMP 33	//Tamanho da chave 32 + 1 de espaço para o 0 

typedef struct NoPat {
	
	int digito;	
	
	char chave[TAMP];
	
	struct NoPat *esq;	//Ponteiro para esquerda, quando for 0
	
	struct NoPat *dir;	//Ponteiro para direita, quando for 1

} NOP;

typedef NOP* PTP; //PTP significa "ponteiro para NOP" (NOP*)
//deixar mais facil, em vez de escrever NOP *raiz, usar o PTP raiz

PTP criarFolha(char *chave);	//chave vai recer um texto e devolve (PTP), cria uma folhar nova com a chave dentro

//recebe a chave e posiçao d, e devolve um int 0 1 ou -1(se a posiçao for invalida)
int digitoPat(char *chave, int d);

#endif

