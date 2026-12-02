#include "digital.h"
#include "patricia.h"
#include "digital.c"
#include "patricia.c"

static void MenuPatricia(){
	do{
		int op, res;
		char chave[100]; // Se for maior que TAMP, para o inserirPat poder recusar chave longa
		printf("\n--- ARVORE PATRICIA ---\n");
		printf("1 - Inserir\n");
		printf("2 - Buscar\n");
		printf("3 - Remover\n");
		printf("4 - Listar\n");
		printf("5 - Liberar\n")
		printf("0 - Voltar\n");
		printf("Opcao: ");
		scanf("%d", &op);
		
			switch(op){
			case 1:
				printf("Chave (so 0 e 1): ");
				scanf("%99s", chave);
				res1 = inserirPat(raiz, chave);
				if(res == 1){
					printf("Chave inserida.\n");
				}
				else if(res1 == 0){
					printf("A chave ja existe.\n");
				}
				else{
					printf("Chave invalida (so 0 e 1, ate %d digitos, sem ser prefixo de outra).\n", TAMP - 1);
				}
				break;
				
			case 2:
				printf("Chave: ");
				scanf("%99s", chave);
				// buscarPat recebe a raiz, nao o endereco, por isso *raiz
				if(buscarPat(*raiz, chave) == 1){
					printf("Chave encontrada.\n");
				}
				else{
					printf("Chave nao encontrada.\n");
				}
				break;
				
			case 3:
				printf("Chave: ");
				scanf("%99s", chave);
				if(removerPat(raiz, chave) == 1){
					printf("Chave removida.\n");
				}
				else{
					printf("A chave nao estava na arvore.\n");
				}
				break;
				
			case 4:
				printf("Chaves na arvore:\n");
				listarPat(*raiz);
				break;
			
			case 5:
				printf("Liberando a arvore:\n");
				liberarPat();
				*raiz = NULL;
				break;
				
			case 0:
				break;
				
			default:
				printf("Opcao invalida.\n");
		}
	} while(op != 0);
}

static void MenuDigital(){
	int op, res;
	char palavra[100];
	
	do{
		printf("\n--- ARVORE DIGITAL ---\n");
		printf("1 - Inserir\n");
		printf("2 - Buscar\n");
		printf("3 - Remover\n");
		printf("4 - Listar\n");
		printf("5 - Liberar\n")
		printf("0 - Voltar\n");
		printf("Opcao: ");
		scanf("%d", &op);
		
			switch(op){
			case 1:
				printf("Chave (so 0 e 1): ");
				scanf("%99s", palavra);
				res = inserir(*raiz, palavra);
				if(res2 == 1){
					printf("Chave inserida.\n");
				}
				else if(res2 == 0){
					printf("A chave ja existe.\n");
				}
				else{
					printf("Chave invalida (so 0 e 1, ate %d digitos, sem ser prefixo de outra).\n", TAMP - 1);
				}
				break;
				
			case 2:
				printf("Chave: ");
				scanf("%99s", palavra);
				
				if(buscar(*raiz, palavra) == 1){
					printf("Chave encontrada.\n");
				}
				else{
					printf("Chave nao encontrada.\n");
				}
				break;
				
			case 3:
				printf("Chave: ");
				scanf("%99s", palavra);
				if(remover(*raiz, palavra) == 1){
					printf("Chave removida.\n");
				}
				else{
					printf("A chave nao estava na arvore.\n");
				}
				break;
				
			case 4:
				printf("Chaves na arvore:\n");
				listar(*raiz);
				break;
				
			case 5:
				printf("Liberando a arvore:\n");
				liberar(*raiz);
				break;
				
			case 0:
				break;
				
			default:
				printf("Opcao invalida.\n");
		}
	} while(op != 0);
}

int main(){
	int operador;
	
	do{
		printf("\n=== MENU PRINCIPAL ===\n");
		printf("1 - Arvore Patricia.\n");
		printf("2 - Arvore Digital.\n");
		printf("0 - Sair\n");
		printf("Opcao: ");
		scanf("%d", &operador);
		
		switch(operador){
			case 1:
				MenuPatricia();
				break;
				
			case 2:
				MenuDigital();
				break;
				
			case 0:
				liberarPat();
				liberar();
				printf("Encerrando...\n");
				break;
				
			default:
				printf("Opcao Invalida.\n");
		}
	} while (operador != 0);
}
