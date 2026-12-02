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

/* 	Cada caractere da palavra vira 8 digitos (bits), pela tabela ASCII.
	Ex.: 'a' = 97 = 01100001. A posicao d (1 = primeiro bit) diz qual bit olhar.
	O '\0' do final tambem conta (00000000): assim nenhuma palavra
	e prefixo de outra (ex.: casa e casaco se separam no '\0' de casa).
	Retorna 0 ou 1, ou -1 se a posicao passar do final da palavra. */
int digitoPat(char *chave, int d){
	int pos, bit, valor, i;
	
	// Tamanho em bits: (letras + o '\0') x 8
	if(d < 1 || d > ((int) strlen(chave) + 1) * 8){
		return -1;
	}
	
	pos = (d - 1) / 8;	// Qual caractere (0 = o primeiro)
	bit = (d - 1) % 8;	// Qual bit dentro dele (0 = o da esquerda)
	
	// Pega o numero do caractere na tabela ASCII
	valor = (unsigned char) chave[pos];
	
	// Divide por 2 ate o bit procurado virar o ultimo
	for(i = 0; i < 7 - bit; i++){
		valor = valor / 2;
	}
	
	// O ultimo bit e o resto da divisao por 2
	return valor % 2;
}

/* 	Prepara a palavra antes de usar na arvore: passa para minusculo
	e confere se so tem a-z e 0-9, com tamanho entre 1 e TAMP - 1.
	Retorna 1 se a palavra e valida e 0 se nao for. */
int validarPat(char *chave){
	int i;
	
	if(chave[0] == '\0'){
		return 0;
	}
	
	for(i = 0; chave[i] != '\0'; i++){
		
		// Palavra longa demais nao cabe no no
		if(i >= TAMP - 1){
			return 0;
		}
		
		// Transforma maiuscula em minuscula (igual na digital)
		chave[i] = (char) tolower((unsigned char) chave[i]);
		
		if(!((chave[i] >= 'a' && chave[i] <= 'z') || (chave[i] >= '0' && chave[i] <= '9'))){
			return 0;
		}
	}
	return 1;
}

//vai buscar uma chave na arvore e retornar 1 se encontrou e 0 se nnao encontrou
int buscarPat(PTP r, char *chave){
	PTP atual = r;
	
	// Palavra invalida (vazia, longa ou com simbolo)
	if(!validarPat(chave)){
		return -1;
	}
	
	if(atual == NULL){
		return 0;
	}
	
	//Vai descer enquanto o digito for diferente de 0 em cada no
	while(atual->digito != 0){
		
		//O digito 1 vai para a direita e 0 para esquerda
		if(digitoPat(chave, atual->digito) == 1){
			atual = atual->dir;
		}
		else{
			atual = atual->esq;
		}
	}
		
		//Vai compara a chave inteira pq pulou alguns digitos
		if(strcmp(atual->chave, chave) == 0){
			return 1;
		}
		return 0;
		
	}
	
	//Insere  uma chave na arvore e retorna 1 se inseriu, 0 se ja existia e -1 se for invalida
	int inserirPat(PTP *r, char *chave){
		PTP atual, pai, folha, interno;
		int k;
		
				// Valida a palavra (a-z e 0-9) e passa para minusculo
		if(!validarPat(chave)){
			return -1;
		}
		
		//Se a arvore for vazia a chave vira a raiz
		if(*r ==NULL){
			*r = criarFolha(chave);
			return 1;
		}
		
		//Vai descer ate uma folha, igual na funcao de busca
		atual = *r;
		while(atual->digito != 0){
		if(digitoPat(chave, atual->digito) == 1){
			atual = atual->dir;
		}
		else{
			atual = atual->esq;
		}
		}
		
		//Se a a folha encontrada tem a mesma chave, entao ela ja existe
		if(strcmp(chave, atual->chave) == 0){
			return 0;
		}
		
		
		//vai comparar a nova chave com a chave da folha que foi encontrada
		// e achar o primeiro digito onde elas sao diferentes
		k = 1;
		while(digitoPat(chave, k) != -1 && digitoPat(chave, k) == digitoPat(atual->chave, k)){
			k++;
		}
		
		//verifica se a chave acabou antes de aparecer uma diferenca
		//pq na arvore patricia nao permite prefixos de chaves
		if(digitoPat(chave, k) == -1 || digitoPat(atual->chave, k) == -1){
			return -1;
		}
		
		//Desce desde a raiz ate o primeiro nó que tem um digito maior que K
		// ai um novo inteiro vai entrar no lugar
		pai = NULL;
		atual = *r;
		while(atual->digito !=0 && atual->digito < k){
			pai = atual;
			if(digitoPat(chave, atual->digito) == 1){
				atual = atual->dir;
			}
			else{
				atual = atual->esq;
			}
		}
		
		//Cria uma folha com chave nova
		folha = criarFolha(chave);
		
		//Cria um nó interno que olha o digito K
		//tambem vai usar a funcao de criarFolha para colocar um nó e depois troca o digito
		interno = criarFolha("");
		interno->digito = k;
		
		//verifica se o K da nova chave e 1, se for, ela vai pra direita, se ja estiver la vai para a esquerda
		//se for 0 faz o contrario
		if(digitoPat(chave, k) == 1){
			interno->dir = folha;
			interno->esq = atual;
		}
		else{
			interno->esq = folha;
			interno->dir = atual;
		}
		
		//pega o nó 'interno' do lugar onde esta o 'atual'
		if(pai == NULL){
			*r = interno;
		}
		else if(pai->dir == atual){
			pai->dir = interno;
		}
		else{
			pai->esq = interno;
		}
		return 1;
}

//Mostra todas as chaves da arvore em ordem crescente
//so as folhas guardam chaves; os nós so guiam o caminho
void listarPat(PTP pt){
	
	if(pt == NULL){
		return;
	}
	
	//mostra a chave
	if(pt->digito == 0){
		printf("%s\n", pt->chave);
		return;
	}
	
	listarPat(pt->esq);
	listarPat(pt->dir);
}

//Libera os nós da arvore
//primeiro libera o os filihos e depois o pai
void liberarPat(PTP pt){
	
	if(pt == NULL){
		return;
	}
	
	//Primeiro libera os filhos, nas folhas eles sao NULL
	liberarPat(pt->esq);
	liberarPat(pt->dir);
	
	//Depois libera o proprio nó
	free(pt);
}

int removerPat(PTP *r, char *chave){
	PTP atual, pai, avo, irmao;
	
		// Palavra invalida
	if(!validarPat(chave)){
		return -1;
	}
	
	//Arvore ainda vazia
	if(*r == NULL){
		return 0;
	}
	
	//Vai descer ate a folha igual na busca
	//mas vai guardar o pai e o avo de cada nó por onde passa
	avo = NULL;
	pai = NULL;
	atual = *r;
	while(atual->digito !=0){
		avo = pai;
		pai = atual;
		if(digitoPat(chave, atual->digito) == 1){
			atual = atual->dir;
		}
		else{
			atual = atual->esq;
		}
	}
	
	//Se a chave for diferente, ela nao esta na arvore
	if(strcmp(atual->chave, chave) != 0){
		return 0;
	}
	
	// A folha era a raiz (arvore com uma chave so): a arvore fica vazia
	if(pai == NULL){
		free(atual);
		*r = NULL;
		return 1;
	}
	
	//Acha o rimao: o outro filho do pai
	if(pai->esq == atual){
		irmao = pai->dir;
	}
	else{
		irmao = pai->esq;
	}
	
	//O pai fica sem sentido com um filho so, entao o rimao sobe e ocupa o lugar do pai
	if(avo == NULL){
		*r = irmao;
	}
	else if(avo->esq == pai){
		avo->esq = irmao;
	}
	else{
		avo->dir = irmao;
	}
	
	//libera a filha removida e o pai dela
	free(atual);
	free(pai);
	
	return 1;
}

/* 	Converte um numero (0 a 100000) para uma chave binaria
	com 17 digitos, completando com zeros a esquerda. */
void numeroParaBinario(int numero, char *chave){
	int i;
	
	// Preenche de tras para frente: o resto da divisao por 2 e o ultimo digito
	for(i = 16; i >= 0; i--){
		chave[i] = '0' + numero % 2;
		numero = numero / 2;
	}
	chave[17] = '\0';
}

// Conta quantos nos a arvore tem (internos e folhas)
int contarNosPat(PTP pt){
	
	if(pt == NULL){
		return 0;
	}
	
	// O proprio no mais os nos da esquerda e da direita
	return 1 + contarNosPat(pt->esq) + contarNosPat(pt->dir);
}

/* 	Soma quantos nos uma busca visita para achar cada chave.
	nivel e quantos nos ja foram visitados ate chegar em pt
	(na primeira chamada, passa 1, que e a raiz). */
int somaVisitasPat(PTP pt, int nivel){
	
	if(pt == NULL){
		return 0;
	}
	
	// Folha: a busca dessa chave visitou 'nivel' nos
	if(pt->digito == 0){
		return nivel;
	}
	
	// No interno: soma o que acontece nas folhas da esquerda e da direita
	return somaVisitasPat(pt->esq, nivel + 1) + somaVisitasPat(pt->dir, nivel + 1);
}
