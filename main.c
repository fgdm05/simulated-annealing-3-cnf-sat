#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N_ARGS 3
#define VERMELHO "\x1b[31m"
#define RESET "\x1b[0m"
#define RS RESET "\n"
#define BL printf("\n");
#define ll long long

char* caminho;
long long iteracoes;
int variaveis;
int n_clausulas;

typedef struct clausula {
	int a, b, c, conj;
} Clausula;

Clausula* clausulas;
int* solucao;
int* best;
int* backup;

void initVars(int argc, char ** argv) {
	caminho = argv[1];
	char* null;
	iteracoes = strtoll(argv[2], &null, 10);
}

void initClausulas() {
	clausulas = (Clausula*) malloc(sizeof(Clausula)*n_clausulas);
}

void initArray(int** matrix, int n) {
	*matrix = malloc(sizeof(int)*n);
}

void randomized(int* solucao, int n) {
	int i;
	for(i = 0; i < n; i++) 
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
	free(best);
	free(backup);
}

void copiarEstado(int* destino, int* origem) {
	int i;
	for(i = 0; i < variaveis; i++) 
		destino[i] = origem[i];
}


// avalia cláusula
int eval_clause(Clausula* cl) {
    int x = solucao[abs(cl->a) - 1];
    int y = solucao[abs(cl->b) - 1];
    int z = solucao[abs(cl->c) - 1];

    int a = (cl->a > 0) ? x : !x;
    int b = (cl->b > 0) ? y : !y;
    int c = (cl->c > 0) ? z : !z;

    return a || b || c;
}

// energia = cláusulas não satisfeitas
int energy() {
    int unsat = 0;
    for (int i = 0; i < n_clausulas; i++) {
        if (!eval_clause(&clausulas[i]))
            unsat++;
    }
    return unsat;
}


void escreverArquivo(int energia, ll iteracao) {
	FILE* file = fopen("saida.csv", "a");
	if(file == NULL) {
		fprintf(stderr, VERMELHO "Arquivo não aberto" RS);
		exit(3);
	}

	fprintf(file, "%d;%lld\n", energia, iteracao);

	fclose(file);
}



void neighbor() {
    

    int v = rand() % variaveis;
    solucao[v] = !solucao[v];


}


int main(int argc, char ** argv) {
	printf("Executando: " VERMELHO "%s %d" RS, argv[0], argc);

	if(argc < N_ARGS) {
		fprintf(stderr, VERMELHO "Argumentos inválidos\n" RS);
		fprintf(stderr, VERMELHO "%s %s %s" RS, argv[0], argv[1], argv[2]);
		return 1;
	}
	initVars(argc, argv);
	lerArquivo();
	printClausulas();

		

	double T = 10.0;
    double alpha = 0.95;
    ll max_iter = iteracoes;

	srand(time(NULL));

	
	initArray(&solucao, variaveis);
	randomized(solucao, variaveis);
	
	initArray(&best, variaveis);
	copiarEstado(best, solucao);
	
	int best_energy = energy();
	initArray(&backup, variaveis);
	remove("saida.csv");
	ll it = 0;
	while (T > 0.001) {
        for (ll i = 0; i < max_iter; i++) {

            int current_energy = energy();
            escreverArquivo(current_energy, it);
            
            copiarEstado(backup, solucao);
	            
	            neighbor();
            
            int new_energy = energy();
            int delta = new_energy - current_energy;

            if (delta < 0) {
                if (new_energy < best_energy) {
                    best_energy = new_energy;
                    copiarEstado(best, solucao);
                }
            } else {
                double r = (double)rand() / RAND_MAX;
                if (r > exp(-delta / T)) {
                    copiarEstado(solucao, backup);
                }
            }

            if (best_energy == 0) break;
            it++;
        }

        T *= alpha;
    }
	printf("Melhor energia (cláusulas não satisfeitas): %d\n", best_energy);

    printf("Solução:\n");
    for (int i = 0; i < variaveis; i++)
        printf("%d", best[i]);
    BL
	limparMemoria();
    return 0;
}