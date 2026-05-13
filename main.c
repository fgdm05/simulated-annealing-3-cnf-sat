#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <pthread.h>
#include <sys/stat.h>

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
ll SAmax;

typedef struct clausula {
	int a, b, c, conj;
} Clausula;
typedef struct ta {
	int formula;
} ThreadArgs;


Clausula* clausulas;
/*
int* solucao;
int* best;
int* backup;
*/	

void initVars(int argc, char ** argv) {
	caminho = argv[1];
	char* null;
	iteracoes = strtoll(argv[2], &null, 10);
	formula = atoi(argv[3]);
	SAmax = strtoll(argv[4], &null, 10);
}

void initClausulas() {
	clausulas = (Clausula*) malloc(sizeof(Clausula)*n_clausulas);
}

void initArray(int** matrix, int n) {
	*matrix = malloc(sizeof(int)*n);
}

void randomized(int* solucao, int n, unsigned int* seed) {
	int i;
	for(i = 0; i < n; i++) 
		solucao[i] = rand_r(seed) % 2;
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
/*
void printSolucao() {
	int i;
	for(i = 0; i < variaveis; i++) {
		printf("%d", solucao[i]);
	}
	BL
}
*/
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
int eval_clause(Clausula* cl, int* solucao) {
    int x = solucao[abs(cl->a) - 1];
    int y = solucao[abs(cl->b) - 1];
    int z = solucao[abs(cl->c) - 1];

    int a = (cl->a > 0) ? x : !x;
    int b = (cl->b > 0) ? y : !y;
    int c = (cl->c > 0) ? z : !z;

    return a || b || c;
}

// energia = cláusulas não satisfeitas
int energy(int * solucao, Clausula* clausulas) {
    int unsat = 0;
    for (int i = 0; i < n_clausulas; i++) 
        if (!eval_clause(&clausulas[i], solucao))
            unsat++;
    return unsat;
}


void escreverArquivo(char* arquivo, int energia, ll iteracao, FILE* file) {
	
	if(file == NULL) {
		fprintf(stderr, VERMELHO "Arquivo não aberto" RS);
		exit(3);
	}
	fprintf(file, "%d;%lld\n", energia, iteracao);
	
}



void neighbor(int* solucao, unsigned int* seed) {
    int v = rand_r(seed) % variaveis;
    solucao[v] = !solucao[v];
}

double temperatura(ll i, ll n, double T0, double TN, int formula) {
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

void simulated_annealing(int run, int formula, unsigned int* seed) {
	int* solucao;
	int* best;
	int* backup;
	ll it = 0;
	double T = 10.0;
	double T0 = 10.0;
	double TN = .001;
    ll max_iter = iteracoes;
    char* arq_saida = malloc(sizeof(char)*255); 
    sprintf(arq_saida, "csv/uf%d/run_%d_formula_%d.csv", variaveis, run, formula);

	//srand(time(NULL));

	
	initArray(&solucao, variaveis);
	randomized(solucao, variaveis, seed);
	
	initArray(&best, variaveis);
	copiarEstado(best, solucao);
	
	int best_energy = energy(solucao, clausulas);
	initArray(&backup, variaveis);
	remove(arq_saida);
	FILE* arq = fopen(arq_saida, "w");
	fprintf(arq, "c;0;%d\n", n_clausulas);
	


        for (ll i = 0; i < max_iter; i++) {
        	T = temperatura(i, max_iter, T0, TN, formula);
        	ll sem_melhoria = 0;
            while(sem_melhoria < SAmax) {
            	int current_energy = energy(solucao, clausulas);
            
	            escreverArquivo(arq_saida,current_energy, it, arq);
	            copiarEstado(backup, solucao);	   
		        neighbor(solucao, seed);
	            
	            int new_energy = energy(solucao, clausulas);
	            int delta = new_energy - current_energy;

	            if (delta < 0) {
	                if (new_energy < best_energy) {
	                    best_energy = new_energy;
	                    copiarEstado(best, solucao);
	                    sem_melhoria = 0;
	                }
	            } else {
	                double r = (double)rand_r(seed) / RAND_MAX;
	                if (r > exp(-delta / T)) {
	                    copiarEstado(solucao, backup);
	                    sem_melhoria++;
	                }
	            }

	            if (best_energy == 0) break;
	            it++;
            }
        }

        
    fclose(arq);
   
    free(arq_saida);
	printf("Melhor energia (cláusulas não satisfeitas): %d\n", best_energy);

    printf("Solução:\n");
    for (int i = 0; i < variaveis; i++)
        printf("%d", best[i]);
    BL
    printf(LBLUE"%lli iteracoes\n" RESET, it);
    BL

    free(solucao);
    free(best);
    free(backup);
}
/*
void limparMemoria() {
	free(clausulas);
	free(best);
	free(backup);
}
*/
/*
void limparMemoriaSA() {
    free(best);
    free(backup);
    free(solucao);
}*/

void* thread_formula(void* arg) {
    ThreadArgs* args = (ThreadArgs*) arg;

    int formula_local = args->formula;

	unsigned int seed = time(NULL) ^ (unsigned int) pthread_self();
    printf(VERMELHO "Thread formula %d iniciada\n" RESET, formula_local);

    for(int i = 0; i <= 9; i++)
        simulated_annealing(i, formula_local, &seed);
    

    printf(LBLUE "Thread formula %d terminou\n" RESET, formula_local);

    free(args);

    pthread_exit(NULL);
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

	pthread_t threads[10];
	mkdir("csv", 0777);
	char pasta[64];
	sprintf(pasta, "csv/uf%d", variaveis);
	mkdir(pasta, 0777);
	if(formula == -1) {
		
			int i;
			for(i = 0; i <= 9; i++) {
				printf(VERMELHO"Executando formula %i\n" RESET, formula);
			
				ThreadArgs* args = malloc(sizeof(ThreadArgs));
				args->formula = i;
				
				if(pthread_create(&threads[i], NULL, thread_formula, args) != 0) {
					fprintf(stderr, "\nErro criando thread\n" );
					exit(1);
				}

				//simulated_annealing(i);
			}
			for(int f = 0; f <= 9; f++) {
    	    	pthread_join(threads[f], NULL);
    		}
			free(clausulas);
			//limparMemoriaSA();
		
	} else {
		//simulated_annealing(0);
		//limparMemoria();
		//free(solucao);
	}
	
	
    return 0;
}