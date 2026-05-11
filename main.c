#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N_ARGS 4
#define LBLUE "\033[1;34m"
#define VERMELHO "\x1b[31m"
#define RESET "\x1b[0m"
#define RS RESET "\n"
#define BL printf("\n");
#define ll long long

char* caminho;
long long iteracoes;
int variaveis;
int n_clausulas;
int formula;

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
	formula = atoi(argv[3]);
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
	}

	fclose(file);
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
    for (int i = 0; i < n_clausulas; i++) 
        if (!eval_clause(&clausulas[i]))
            unsat++;
    return unsat;
}


void escreverArquivo(char* arquivo, int energia, ll iteracao) {
	FILE* file = fopen(arquivo, "a");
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

double temperatura(ll i, ll n, double T0, double TN) {
	double A, B;
	switch(formula) {
		case 0:
			return T0 - i * (T0 - TN) / n;
		break;
		case 1:
			return T0 * pow((TN / T0), ((double)i/n));
			break;
		case 2: 
			A = ((T0 - TN) * (n+1.0))/n;
			B = T0 - A;
			return A / (i + 1.0) + B;
		break;
		case 3:
			A = log(T0 - TN) / log(n);
			return T0 - pow(i, A);
		break;
		case 4:
			return (T0 - TN) / (1.0 + exp(.3*(i-n/2))) + TN;
			break;
		case 5:
			return .5*(T0-TN)*(1.0+cos(i*M_PI/n)) + TN;
			break;
		case 6:
			return .5*(T0-TN)*(1.0-tanh((10.0*i)/n -5.0))+TN;
			break;
		case 7:
			return (T0-TN)/(cosh((10.0*i)/n)) + TN;
			break;
		case 8:
			A = (1.0/n) * log(T0/TN);
			return T0*exp(-A*i);
			break;
		case 9:
			A = (1.0/pow(n,2.0))*log(T0/TN);
			return T0 * exp(-A*pow(i, 2.0));
			break;
		default:
		return TN;

	}
}

void simulated_annealing() {
	ll it = 0;
	double T = 10.0;
	double T0 = 10.0;
	double TN = .001;
    ll max_iter = iteracoes;
    char* arq_saida = malloc(sizeof(char)*255); sprintf(arq_saida, "csv/uf%d/formula_%d.csv", variaveis, formula);

	srand(time(NULL));

	
	initArray(&solucao, variaveis);
	randomized(solucao, variaveis);
	
	initArray(&best, variaveis);
	copiarEstado(best, solucao);
	
	int best_energy = energy();
	initArray(&backup, variaveis);
	remove(arq_saida);
	FILE* arq = fopen(arq_saida, "w");
	fprintf(arq, "c;0;%d\n", n_clausulas);
	fclose(arq);


        for (ll i = 0; i < max_iter; i++) {
        	T = temperatura(i, max_iter, T0, TN);
            int current_energy = energy();
            
            escreverArquivo(arq_saida,current_energy, it);
            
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

        
    
    free(arq_saida);
	printf("Melhor energia (cláusulas não satisfeitas): %d\n", best_energy);

    printf("Solução:\n");
    for (int i = 0; i < variaveis; i++)
        printf("%d", best[i]);
    BL
    printf(LBLUE"%lli iteracoes\n" RESET, it);
    BL
}

void limparMemoria() {
	free(clausulas);
	free(best);
	free(backup);
}
void limparMemoriaSA() {
    free(best);
    free(backup);
    free(solucao);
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
	if(formula == -1) {
		printf("Formula: TODAS\n");
	} else {
		printf("Formula: %i\n", formula);
	}
	//printClausulas();

	if(formula == -1) {
		for(formula = 0; formula <= 9; formula++) {
			printf(VERMELHO"Executando formula %i\n" RESET, formula);
			simulated_annealing();
			limparMemoriaSA();
		}
	} else {
		simulated_annealing();
		limparMemoria();
		free(solucao);
	}
	
	
    return 0;
}