#ifndef RANDOMIZAR_H
#define RANDOMIZAR_H

#define QTD_PALAVRAS 1000
#define QTD_NUMEROS 1000
#define QTD_TOTAL (QTD_PALAVRAS + QTD_NUMEROS)

#define TAM_DADO 47

#define true 1
#define false 0

/* Gera 1000 palavras e 1000 numeros aleatorios.
   Os dados sao armazenados em um vetor embaralhado.
   Retorna 1 se conseguir gerar os dados e 0 se ocorrer erro. */
int gerarDados(char dados[QTD_TOTAL][TAM_DADO], const char *arquivoTxt);

#endif
