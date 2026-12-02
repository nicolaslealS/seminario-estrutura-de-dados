
#ifndef DIGITAL_H
#define DIGITAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define true 1
#define false 0

#define MAX 36
#define TAM 47

// Estrutura do no da arvore digital
typedef struct NoDig {
    char palavra[TAM];
    struct NoDig *c[MAX];
    int fim;
} NO;

typedef NO* PT;

// Cria e inicializa um novo no
PT criarNo(void);

/* Converte um caractere na posicao do vetor.
   'a'...'z' = 0...25 e '0'...'9' = 26...35.
   Alem disso, tambem tratei da questao das letras maiusculas, 
   ao adicionar a funcao para converte-las para minusculas. */
int posicao(char d);

/* 	Realiza a insercao. Retorna 1 se inseriu, 0 se ja existia e -1 se
	o caractere for invalido. */
int inserir(PT r, char *palavra);

/* 	Realiza a busca. Retorna 1 se encontrou, 0 se nao encontrou e -1 se
	o caractere for invalido. */
int buscar(PT r, char *palavra);

/* 	Realiza a remocao. Retorna 1 se removeu, 0 se a palavra nao existia e 
	-1 se o caractere for invalido. */
int remover(PT r, char *palavra);

// Mostra todas as palavras guardadas
void listar(PT pt);

// Libera memoria da subarvore
void liberar(PT pt);

// Conta quantos nos a arvore tem, incluindo a raiz
int contarNos(PT pt);

#endif
