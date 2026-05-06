#include <stdio.h>
#include <stdlib.h>

#define N_ARGS 2
#define VERMELHO "\x1b[31m"
#define RESET "\x1b[0m"
#define RS RESET "\n"

char* caminho;

void initVars(int argc, char ** argv) {
	caminho = argv[1];
}

void lerArquivo() {
	FILE* file = fopen(caminho, "r");
	if(file == NULL) {
		fprintf(stderr, VERMELHO "file == NULL" RS);
		exit(2);
	}
	int size_l = 50;
	char linha[size_l];
	while(fgets(linha, size_l, file)) {
		printf("%s", linha);
	}

	fclose(file);
}


int main(int argc, char ** argv) {
	printf("Executando: " VERMELHO "%s %d" RS, argv[0], argc);

	if(argc < N_ARGS) {
		fprintf(stderr, VERMELHO "Argumentos inválidos\n" RS);
		return 1;
	}
	initVars(argc, argv);
	lerArquivo();
	return 0;
}