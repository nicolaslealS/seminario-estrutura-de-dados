#include "digital.h"
#include "patricia.h"

//Menu da arvore patricia
//Recebe o endereco da raiz, pq o inserir e remover podem trocar raiz
void menuPatricia(PTP *raiz){
	
	int op, res;
	char chave[100]; //// Se for maior que TAMP, para o inserirPat poder recusar chave longa
	
	do{
		printf("\n--- ARVORE PATRICIA ---\n");
		printf("1 - Inserir\n");
		printf("2 - Buscar\n");
		printf("3 - Remover\n");
		printf("4 - Listar\n");
		printf("0 - Voltar\n");
		printf("Opcao: ");
		scanf("%d", &op);
		
			switch(op){
			case 1:
				printf("Chave (so 0 e 1): ");
				scanf("%99s", chave);
				res = inserirPat(raiz, chave);
				if(res == 1){
					printf("Chave inserida.\n");
				}
				else if(res == 0){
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
				
			case 0:
				break;
				
			default:
				printf("Opcao invalida.\n");
		}
	} while(op != 0);
}

