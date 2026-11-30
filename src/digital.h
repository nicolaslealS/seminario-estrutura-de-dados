
#ifndef DIGITAL_H
#define DIGITAL_H

#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

#define MAX 36 //26 letras do alfabeto + 10 numeros (0 a 9)
#define TAM 46 //Adotamos tamanho maximo igual a 46 devido ao tamanho da
               //maior palavra do portugues

//Estrutura do no da arvore digital
typedef struct NoDig{
    char palavra[TAM];
    struct NoDig *c[MAX];
    int fim; //Se uma palavra termina nesse no
}NO;

typedef NO* PT;

//Cria e inicializa um novo no
PT criarNo(void);

//Converte um caractere na posicao do vetor
//'a'...'z' = 0...25 e '0'...'9' = 26...35
int posicao(char d);

//Retorna 1 se inseriu, 0 se o No ja existia e -1 se o caractere for invalido
int inserir(PT r, char *palavra);

//Mostra todas as palavras guardadas
void listar(PT pt);

//Libera memoria da subarvore
void liberar(PT pt);

#endif