#ifndef PATRICIA_H
#define PATRICIA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define true 1	// True é trocado por 1
#define false 0	// false é trocado por 0

#define TAMP 47	//Tamanho da palavra: 46 caracteres + 1 para o \0 

typedef struct NoPat {
	
	int digito;	
	
	char chave[TAMP];
	
	struct NoPat *esq;	//Ponteiro para esquerda, quando for 0
	
	struct NoPat *dir;	//Ponteiro para direita, quando for 1

} NOP;

typedef NOP* PTP;  //PTP significa "ponteiro para NOP" (NOP*)
//deixar mais facil, em vez de escrever NOP *raiz, usar o PTP raiz

PTP criarFolha(char *chave);  //chave vai recer um texto e devolve (PTP), cria uma folhar nova com a chave dentro

//recebe a chave e posiçao d, e devolve um int 0 1 ou -1(se a posiçao for invalida)

int validarPat(char *chave);

int buscarPat(PTP r, char *chave);	//Funcao buscar, recebe a raiz da arvoree e a chave procurada
//vai devolver 1 se encontrou e 0 se nao encontrar nada, o PTP nao vai mudar na raiz

int inserirPat(PTP *r, char *chave);  //Funcao inserir, recebe o endereco da raiz e a  chave
//aqui a insercao vai poder trocar a raiz
// vai devolver 1 se inseriu, 0 se ja existe e -1 se for invalida

void listarPat(PTP pt);  //Funcao listar, recebe um nó e mostra todas as chaves
//nao vai devolver nada, so imprimir na tela

void liberarPat(PTP pt);  //Funcao liberar, devolve para o sistema a memoria 
//de todas os nos abaixo de pt, incluindo ele mesmo. nao devolve nada


int removerPat(PTP *r, char *chave);  //Funcao remover, remove uma chave da arvore
//retorn q se removeu e 0 se a chave nao estava na arvore
//desce até a folha, igual na busca, guardando o pai e o avô;
//se a chave da folha for diferente da procurada, ela não está na árvore e retorna 0;
//o irmão da folha, que é o outro filho do pai, sobe para o lugar do pai;
//libera a folha e o pai.

void numeroParaBinario(int numero, char *chave);  //Converte um numero (0 a 100000) para uma chave binaria
//com 17 digitos, completando com zeros a esquerda.
//enquanto a digital recebe palavras e numeros
//a Patricia recebe os numeros em binario.

int contarNosPat(PTP pt);  //Conta quantos nos a arvore tem (internos e folhas)

int somaVisitasPat(PTP pt, int nivel);  //Soma quantos nos a busca visita para achar cada chave
//usada na comparacao com a digital, para calcular a media

#endif

