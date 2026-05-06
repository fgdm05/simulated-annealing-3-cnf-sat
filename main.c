#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_ARGS 2
#define VERMELHO "\x1b[31m"
#define RESET "\x1b[0m"
#define RS RESET "\n"
#define BL printf("\n");

char* caminho;
int variaveis;
int n_clausulas;

typedef struct clausula {
	int a, b, c, conj;
} Clausula;

Clausula* clausulas;
int* solucao;

void initVars(int argc, char ** argv) {
	caminho = argv[1];
}

void initClausulas() {
	clausulas = (Clausula*) malloc(sizeof(Clausula)*n_clausulas);
}

void initSolucao() {
	solucao = (int*) malloc(sizeof(int)*variaveis);
	int i;
	for(i = 0; i < variaveis; i++) 
		solucao[i] = rand() % 2;
}


void printClausulas() {
	int i;
	for(i = 0; i < n_clausulas; i++) {
		Clausula* e = &clausulas[i];
		printf("(x_%i OR x_%i OR x_%i)", e->a, e->b, e->c);
		if(i < n_clausulas - 1) printf(" AND\n");
		else printf("\n");
	}
	BL
}

void printSolucao() {
	int i;
	for(i = 0; i < variaveis; i++) {
		printf("%d", solucao[i]);
	}
	BL
}

void lerArquivo() {
	FILE* file = fopen(caminho, "r");
	if(file == NULL) {
		fprintf(stderr, VERMELHO "file == NULL" RS);
		exit(2);
	}
	int size_l = 50, i = 0;
	char linha[size_l];
	while(fgets(linha, size_l, file)) {
		if(linha[0] == 'c') continue;
		if(linha[0] == 'p') {
			sscanf(linha, "p cnf %i %i", &variaveis, &n_clausulas);
			printf(VERMELHO "p cnf %i %i" RS, variaveis, n_clausulas);
			initClausulas();
			continue;
		}
		Clausula* atual = &clausulas[i];
		sscanf(linha, "%i %i %i %i", &atual->a, &atual->b, &atual->c, &atual->conj);

		i++;
		printf("%s", linha);


	}

	fclose(file);
}

void limparMemoria() {
	free(clausulas);
}

int main(int argc, char ** argv) {
	printf("Executando: " VERMELHO "%s %d" RS, argv[0], argc);

	if(argc < N_ARGS) {
		fprintf(stderr, VERMELHO "Argumentos inválidos\n" RS);
		return 1;
	}
	initVars(argc, argv);
	lerArquivo();
	printClausulas();

	srand(time(NULL));
	initSolucao();
	printSolucao();
	limparMemoria();
	return 0;
}