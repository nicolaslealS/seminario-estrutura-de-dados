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

//Vai retornar o digito da chave na posicao d
//Retorna 0 ou 1, ou -1 se nao existir chave e se o caractere nao for 0 ou 1 
int digitoPat(char *chave, int d){
	
	//Vai precisar estar entre 1 e o tramanho da chave
	if(d < 1 || d> (int) strlen(chave)){
		return -1;
	}
	
	//ex a posicao 1 fica na chave[0], a psocicao 2 fica na chave[1]...
	if(chave [d - 1] == '0'){
		return 0;
	}
	
	if(chave [d - 1] == '1'){
		return 1;
	}
	
	return -1;
}

//vai buscar uma chave na arvore e retornar 1 se encontrou e 0 se nnao encontrou
int buscarPat(PTP r, char *chave){
	PTP atual = r;
	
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
		int i, n, k;
		
		//Aqui vai validar a chave, se o tamanho estiver entre 1 e 32 com '0' e '1'
		n = strlen(chave);
		if(n == 0 || n > TAMP - 1){
			return -1;
		}
		for(i = 1; i <= n; i++){
			if(digitoPat(chave, i) == -1){
				return -1;
			}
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
