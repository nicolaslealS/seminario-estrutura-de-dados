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

/* Insere novas informacoes na arvore */ 
int inserir(PT raiz, char *palavra){
	PT atual = raiz;
	int i, pos;
	char palavraMin[TAM]; // Variavel usada para converter as letras em minusculas
	
	// Verifica se a raiz ou string sao validas
	if(raiz == NULL || palavra == NULL || palavra[0] == '\0'){
		return -1; // Retorna -1, pois a raiz ou string sao invalidas
	}
	
	// Verifica toda a palavra antes de alterar a arvore
	for(i = 0; palavra[i] != '\0'; i++){
		if(i >= TAM - 1 || posicao(palavra[i]) == -1){
			printf("Caracter invalido encontrado ou palavra longa. Insercao interrompida.\n");
			return -1;
		}
		palavraMin[i] = (char) tolower((unsigned char) palavra[i]); // Transforma qualquer caracter maiusculo em minusculo
	}
	palavraMin[i] = '\0'; // Finaliza a string
	
	
	// Vai do primeiro ao ultimo caracter da polavra ate o \0 para terminar a busca
	for(i = 0; palavraMin[i] != '\0'; i++){
		pos = posicao(palavraMin[i]);
		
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
	strcpy(atual->palavra, palavraMin);
	
	return 1; // Retorna 1 para indicar que a insercao foi bem sucedida
}

//Busca algum elemento na arvore. Retorna 1 se for encontrado, 0 se nao encontrar e -1 se tiver caracter invalido
int buscar(PT r, char *palavra){
	PT atual = r;
	int i, pos;
	
	// Olha se esta vazia ou a string e invalida retornando -1
	if(r == NULL || palavra ==  NULL || palavra[0] == '\0'){
		return -1;
	}
	
	//Percorre do inicio ao fim da string
	for(i = 0; palavra[i] != '\0'; i++){
		pos = posicao(palavra[i]);
		
		// Se houver caracter invalido retorna -1
		if(pos == -1){
			printf("Caracter invalido encontrado ou palavra longa.\n");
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

// Cria uma funcao static (privada), para verificar se um no tem filho nao nulo
static int temF(PT no){
	int i;
	for(i = 0; i < MAX; i++){
		if(no->c[i] != NULL){
			return true; // true, pois o no tem pelo menos 1 filho
		}
	}
	return false; // false, pois o no nao tem nenhum filho;
}

// Cria	 uma funcao static recursiva, para auxiliar a funcao de remover
static int removerRec(PT atual, char *palavra, int nivel, int *apagouNo){
	if(atual == NULL){
		return 0; // Palavra nao foi encontrada
	}
	
	// Chegou ao final da palavra, pois se o caractere atual for '\0' quer dizer que a palavra inteira ja foi percorrida
	if(palavra[nivel] == '\0'){
		// Verifica se o no marca o fim da palavra
		if(atual ->fim == true){
			atual->fim = false; // Tira a marcacao do final da palavra
			atual->palavra[0] = '\0'; // Apaga a string guardada no No
			
			// Se o no nao tem filhos, o no pai pode libera-lo
			if(!temF(atual)){
				*apagouNo = true; // Mostra que o no foi apagado com sucesso
			}
			return 1; // Foi removido com sucesso
		}
		return 0; // Nao era uma palavra completa cadastrada
	}
	
	int pos = posicao(palavra[nivel]); // Descobrir o indice da letra atual
	
	// Verificacao para proteger de um caractere invalido
	if(pos == -1){
		return -1;
	}
	
	int deveApagarF = false; // Variavel para saber se o filho precisara ser liberado
	
	// Usa algoritmo recursivo para o proximo caracter
	int resultado = removerRec(atual->c[pos], palavra, nivel + 1, &deveApagarF);
	
	// Se o filho ficar vazio e sem uso:
	if(deveApagarF){ 
		free(atual->c[pos]); // Libera a memoria usada pelo filho
		atual->c[pos] = NULL; // Faz o pai apontar pro nulo
		
		/* Se o atual tambem ficou sem uso, com nivel > 0 para evitar deletar a raiz
		 atual->fim == false, para garantir que nao termina em outra palavra
		 temFilhos(atual) para garantir que nao ha um filho ligado */
		if(nivel > 0 && atual->fim == false && !temF(atual)){
			*apagouNo = true;
		}
	}
	
	// Repassa o resultado, podendo ser 1 se removeu ou 0 se nao existia
	return resultado;
} 

// Funcao principal para remover 
int remover(PT r, char *palavra){
	int i;
	
	// Retorna -1 se os ponteiros forem nulos
	if(r == NULL || palavra == NULL || palavra[0] == '\0'){
		return -1;
	}
	
	// Valida todos os caracteres antes de iniciar a remocao
	for(i = 0; palavra[i] != '\0'; i++){
		if(posicao(palavra[i]) == -1){
			return -1; // Encontrou algum caracter invalido
		}
	}
	
	// Iniciada como falso, ja que nao apagou nenhum no ainda
	int apagouNo = false;
	
	// Inicia a recursao a partir da raiz no primeiro caracter
	return removerRec(r, palavra, 0, &apagouNo);
}

//Mostra todas as palavras armazenadas na arvore em ordem alfabetica
void listar(PT pt){
	int i;
	
	// Verifica se a arvore esta vazia, se estiver retorna
	if(pt == NULL){
		printf("A arvore nao existe.\n");
		return; 
	}
	
	// Se o no marca o fim da palavra, a string e exibida
	if(pt->fim == true){
		printf("%s\n", pt->palavra);
	}
	
	// Percorre de forma recursiva todos os 36 filhos para exibi-los
	for(i = 0; i < MAX; i++){
		if(pt ->c[i] != NULL){
			listar(pt->c[i]);
		}
	}
}

// Libera toda a memoria alocada para a arvore
void liberar(PT pt){
	int i;
	
	//Verifica se a arvore esta vazia, se estiver retorna
	if(pt == NULL){
		return;
	}
	
	// Libera recursivamente todos os filhos
	for(i = 0; i < MAX; i++){
		if(pt->c[i] != NULL){
			liberar(pt->c[i]);
			pt->c[i] = NULL; // O filho foi liberado e agora aponta para NULL
		}
	}
	// Libera o no atual
	free(pt);
}

// Conta quantos nos a arvore tem, incluindo a raiz
int contarNos(PT pt){
	int i, total;
	
	if(pt == NULL){
		return 0;
	}
	
	// Conta o proprio no e soma os nos de cada um dos 36 filhos
	total = 1;
	for(i = 0; i < MAX; i++){
		total = total + contarNos(pt->c[i]);
	}
	return total;
}
