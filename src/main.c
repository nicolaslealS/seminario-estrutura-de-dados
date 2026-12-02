
#include <time.h>
#include "digital.h"
#include "digital.c"
#include "randomizar.h"
#include "randomizar.c"
#include "patricia.h"
#include "patricia.c"

// Caminho do arquivo de palavras, a partir da pasta onde o programa roda
#define ARQUIVO_PALAVRAS "../testes/palavras.txt"

// Palavras e numeros sorteados do arquivo (preenchido so na primeira vez)
char dados[QTD_TOTAL][TAM_DADO];
int dadosCarregados = false;

/* 	Sorteia uma palavra (ou numero) do arquivo e copia para palavra.
	Na primeira vez, le o arquivo com o gerarDados.
	Retorna 1 se conseguiu e 0 se o arquivo nao abriu. */
int sortearDado(char *palavra){

	// Le o arquivo so uma vez
	if(!dadosCarregados){
		if(!gerarDados(dados, ARQUIVO_PALAVRAS)){
			return 0;
		}
		dadosCarregados = true;
	}

	// Sorteia uma posicao de 0 a QTD_TOTAL - 1
	strcpy(palavra, dados[rand() % QTD_TOTAL]);
	return 1;
}

/* 	Menu da arvore Patricia.
	Recebe o endereco da raiz, porque inserir, remover e liberar
	podem trocar a raiz. */
static void MenuPatricia(PTP *raiz){
	int op, res;
	char chave[100]; // Maior que TAMP, para o inserirPat poder recusar chave longa

	do{
		printf("\n--- ARVORE PATRICIA ---\n");
		printf("1 - Inserir\n");
		printf("2 - Inserir palavras ou numeros aleatorias(os)\n");
		printf("3 - Buscar\n");
		printf("4 - Remover\n");
		printf("5 - Listar\n");
		printf("6 - Liberar\n");
		printf("0 - Voltar\n");
		printf("Opcao: ");
		scanf("%d", &op);

		switch(op){
			case 1:
				printf("Palavra ou numero (a-z e 0-9): ");
				scanf("%99s", chave);
				res = inserirPat(raiz, chave);
				if(res == 1){
					printf("Palavra ou numero \"%s\" inserida(o).\n", chave);
				}
				else if(res == 0){
					printf("A palavra ou numero \"%s\" ja existe.\n", chave);
				}
				else{
					printf("Palavra ou numero invalida(o) (so a-z e 0-9, ate %d caracteres).\n", TAMP - 1);
				}
				break;

			case 2:
			{
				int x, j;

				printf("Digite a quantidade de chaves aleatorias que deseja adicionar: ");
				scanf("%d", &x);

				for(j = 0; j < x; j++){
					// Sorteia uma palavra do arquivo e insere na arvore
					if(sortearDado(chave)){
						res = inserirPat(raiz, chave);
						if(res == 1){
							printf("Palavra ou numero \"%s\" inserida(o).\n", chave);
						}
						else{
							printf("A palavra ou numero \"%s\" ja existe.\n", chave);
						}
					}
					else{
						printf("Erro ao abrir o arquivo de palavras.\n");
						break;
					}
				}
				break;
			}

			case 3:
				printf("Palavra ou numero: ");
				scanf("%99s", chave);
				// buscarPat recebe a raiz, nao o endereco, por isso *raiz
				if(buscarPat(*raiz, chave) == 1){
					printf("Palavra ou numero \"%s\" encontrado(a).\n", chave);
				}
				else{
					printf("Palavra ou numero \"%s\" nao encontrado(a).\n", chave);
				}
				break;

			case 4:
				printf("Palavra ou numero: ");
				scanf("%99s", chave);
				if(removerPat(raiz, chave) == 1){
					printf("Palavra ou numero \"%s\" removido(a).\n", chave);
				}
				else{
					printf("A palavra ou numero \"%s\" nao estava na arvore.\n", chave);
				}
				break;

			case 5:
				printf("Palavras e numeros na arvore:\n");
				listarPat(*raiz);
				break;

			case 6:
				// Libera todos os nos e a arvore volta a ficar vazia
				liberarPat(*raiz);
				*raiz = NULL;
				printf("Arvore liberada.\n");
				break;

			case 0:
				break;

			default:
				printf("Opcao invalida.\n");
		}
	} while(op != 0);
}

/* 	Menu da arvore digital.
	Recebe o endereco da raiz, porque o liberar apaga a raiz
	e uma nova precisa ser criada no lugar. */
static void MenuDigital(PT *raiz){
	int op, res;
	char palavra[100]; // Maior que TAM, para o inserir poder recusar palavra longa

	do{
		printf("\n--- ARVORE DIGITAL ---\n");
		printf("1 - Inserir\n");
		printf("2 - Inserir palavras ou numeros aleatorios(as)\n");
		printf("3 - Buscar\n");
		printf("4 - Remover\n");
		printf("5 - Listar\n");
		printf("6 - Liberar\n");
		printf("0 - Voltar\n");
		printf("Opcao: ");
		scanf("%d", &op);

		switch(op){
			case 1:
				printf("Palavra ou numero (a-z e 0-9): ");
				scanf("%99s", palavra);
				res = inserir(*raiz, palavra);
				if(res == 1){
					printf("Palavra ou numero \"%s\" inserida(o).\n", palavra);
				}
				else if(res == 0){
					printf("A palavra ou numero \"%s\" ja existe.\n", palavra);
				}
				else{
					printf("Palavra ou numero invalida(o) (so a-z e 0-9, ate %d caracteres).\n", TAM - 1);
				}
				break;

			case 2:
			{
				int x, j;

				printf("Digite a quantidade de chaves aleatorias que deseja adicionar: ");
				scanf("%d", &x);

				for(j = 0; j < x; j++){
					// Sorteia uma palavra do arquivo e insere na arvore
					if(sortearDado(palavra)){
						res = inserir(*raiz, palavra);
						if(res == 1){
							printf("Palavra ou numero \"%s\" inserida(o).\n", palavra);
						}
						else{
							printf("A palavra ou numero \"%s\" ja existe.\n", palavra);
						}
					}
					else{
						printf("Erro ao abrir o arquivo de palavras.\n");
						break;
					}
				}
				break;
			}

			case 3:
				printf("Palavra ou numero: ");
				scanf("%99s", palavra);
				res = buscar(*raiz, palavra);
				if(res == 1){
					printf("Palavra ou numero \"%s\" encontrado(a).\n", palavra);
				}
				else if(res == 0){
					printf("Palavra ou numero \"%s\" nao encontrado(a).\n", palavra);
				}
				else{
					printf("Palavra ou numero invalida(o).\n");
				}
				break;

			case 4:
				printf("Palavra ou numero: ");
				scanf("%99s", palavra);
				res = remover(*raiz, palavra);
				if(res == 1){
					printf("Palavra ou numero \"%s\" removido(a).\n", palavra);
				}
				else if(res == 0){
					printf("A palavra ou numero \"%s\" nao estava na arvore.\n", palavra);
				}
				else{
					printf("Palavra ou numero invalida(o).\n");
				}
				break;

			case 5:
				printf("Palavras e numeros na arvore:\n");
				listar(*raiz);
				break;

			case 6:
				/* 	Libera todos os nos, inclusive a raiz.
					Como a digital sempre precisa de uma raiz, cria outra vazia. */
				liberar(*raiz);
				*raiz = criarNo();
				printf("Arvore liberada.\n");
				break;

			case 0:
				break;

			default:
				printf("Opcao invalida.\n");
		}
	} while(op != 0);
}

/* 	Compara a arvore digital com a Patricia usando as mesmas chaves.
	Gera n chaves binarias aleatorias, todas com t digitos
	(mesmo tamanho, entao nenhuma e prefixo de outra). */
static void CompararArvores(){
	PT raizDig;
	PTP raizPat = NULL;
	char chave[TAMP];
	int n, t, i, j, maximo, nosDig, nosPat;

	printf("\n--- COMPARAR DIGITAL x PATRICIA ---\n");
	printf("Quantidade de chaves (1 a 2000): ");
	scanf("%d", &n);
	printf("Tamanho das chaves (1 a %d): ", TAMP - 1);
	scanf("%d", &t);

	// Mantem os valores dentro dos limites
	if(n < 1) n = 1;
	if(n > 2000) n = 2000;
	if(t < 1) t = 1;
	if(t > TAMP - 1) t = TAMP - 1;

	/* 	Com t digitos so existem 2^t chaves diferentes
		(ex.: t = 3 da so 8 chaves: 000, 001, ..., 111). */
	maximo = 1;
	for(i = 0; i < t && maximo <= 2000; i++){
		maximo = maximo * 2;
	}
	if(n > maximo){
		n = maximo;
		printf("Com %d digitos so existem %d chaves diferentes. Usando n = %d.\n", t, n, n);
	}

	raizDig = criarNo();

	for(i = 0; i < n; i++){

		// Sorteia uma chave; se ja existir na Patricia (retorno 0), sorteia outra
		do{
			for(j = 0; j < t; j++){
				chave[j] = '0' + rand() % 2;
			}
			chave[t] = '\0';
		} while(inserirPat(&raizPat, chave) != 1);

		// A mesma chave entra na digital
		inserir(raizDig, chave);
	}

	nosDig = contarNos(raizDig);
	nosPat = contarNosPat(raizPat);

	printf("\n%-32s %12s %12s\n", "", "Digital", "Patricia");
	printf("%-32s %12d %12d\n", "Chaves", n, n);
	printf("%-32s %12d %12d\n", "Nos", nosDig, nosPat);
	printf("%-32s %12d %12d\n", "Bytes por no", (int) sizeof(NO), (int) sizeof(NOP));
	printf("%-32s %12d %12d\n", "Memoria total (bytes)",
		nosDig * (int) sizeof(NO), nosPat * (int) sizeof(NOP));
	printf("%-32s %12.2f %12.2f\n", "Nos visitados por busca (media)",
		(double) (t + 1), (double) somaVisitasPat(raizPat, 1) / n);

	printf("\nObservacoes:\n");
	printf("- A Patricia sempre tem 2n - 1 nos (aqui: 2 x %d - 1 = %d).\n", n, 2 * n - 1);
	printf("- A digital cria um no para cada prefixo diferente, entao cresce\n");
	printf("  com o tamanho das chaves. Cada no dela tem %d ponteiros, mas\n", MAX);
	printf("  com chaves binarias so 2 sao usados ('0' e '1').\n");
	printf("- A digital visita a raiz + 1 no por digito (t + 1 = %d).\n", t + 1);
	printf("  A Patricia pula os digitos iguais, mas no fim compara a chave inteira.\n");

	// As arvores da comparacao sao temporarias: libera tudo
	liberar(raizDig);
	liberarPat(raizPat);
}

int main(){
	int operador;

	// A digital comeca com um no raiz vazio; a Patricia comeca vazia (NULL)
	PT raizDig = criarNo();
	PTP raizPat = NULL;

	// Muda a semente do sorteio. Uma vez so, no inicio do programa
	srand(time(NULL));

	do{
		printf("\n=== MENU PRINCIPAL ===\n");
		printf("1 - Arvore Patricia.\n");
		printf("2 - Arvore Digital.\n");
		printf("3 - Comparar Digital x Patricia.\n");
		printf("0 - Sair\n");
		printf("Opcao: ");
		scanf("%d", &operador);

		switch(operador){
			case 1:
				// Passa o endereco da raiz
				MenuPatricia(&raizPat);
				break;

			case 2:
				MenuDigital(&raizDig);
				break;

			case 3:
				CompararArvores();
				break;

			case 0:
				// Libera a memoria das duas arvores antes de sair
				liberarPat(raizPat);
				raizPat = NULL;
				liberar(raizDig);
				raizDig = NULL;
				printf("Encerrando...\n");
				break;

			default:
				printf("Opcao Invalida.\n");
		}
	} while(operador != 0);

	return 0;
}
