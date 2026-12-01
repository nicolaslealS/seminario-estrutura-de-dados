#include "patricia.h"

//Cria uma folha com a chave, a chave vai ter digito = 0 e nao tem filhos ainda
PTP criarFolha(char *chave){
	
	PTP novo;
	
	novo = (PTP) malloc(sizeof(NOP));
	
	//Em caso de nao haver memoria, encerra
	if(novo == NULL){
		printf("Memoria Insuficiente\n");
		exit(1); //
	}
	
	novo ->digito = 0; //0 indica que o no é uma folha
	
	strcpy(novo->chave, chave); 
	
	//Caso aa folha nao tenha filhos
	novo->esq = NULL;
	novo->dir = NULL;
	
	return novo;
}
