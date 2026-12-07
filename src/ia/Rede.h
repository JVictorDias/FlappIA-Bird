/*
    Rede.h - perceptron multicamadas usado como "cerebro" de cada passaro.

    A ideia aqui foi guardar TODOS os pesos (e bias) num unico vetor de double.
    Assim o algoritmo genetico mexe direto nesse vetor e nao precisa ficar
    copiando DNA pra dentro das camadas a cada partida, como era antes.

    Ordem dos pesos no vetor, camada por camada (l = 1 .. numCamadas-1):
        para cada neuronio j da camada l:
            [bias_j, w_j0, w_j1, ..., w_j(n-1)]   (n = neuronios da camada l-1)
*/
#ifndef IA_REDE_H
#define IA_REDE_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define REDE_MAX_CAMADAS 6

typedef struct
{
    int numCamadas;                       // conta entrada e saida tambem
    int tamanho[REDE_MAX_CAMADAS];        // neuronios por camada
    int inicioCamada[REDE_MAX_CAMADAS];   // onde comecam os pesos da camada l no vetor
    int qtdPesos;
    double* pesos;                        // o "genoma"
    double* valor[REDE_MAX_CAMADAS];      // ultima ativacao de cada neuronio (usado no desenho)
} Rede;


// numero aleatorio uniforme em [0,1)
double sorteia01()
{
    return (rand() + 0.5) / (RAND_MAX + 1.0);
}

double sorteiaEntre(double a, double b)
{
    return a + (b - a) * sorteia01();
}

// normal(0,1) pelo metodo de Box-Muller
double sorteiaGauss()
{
    double u1 = sorteia01();
    double u2 = sorteia01();
    return sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
}

/*
    tanh e exp da math.h sao lentas pra chamar milhoes de vezes por segundo
    (1000 passaros x 10 neuronios x milhares de passos). Essa aproximacao
    racional erra menos de 2% e nao usa exp. Passando de |x| = 3 ja e 1.
*/
double tanhRapida(double x)
{
    if(x >  3.0) return  1.0;
    if(x < -3.0) return -1.0;
    double x2 = x * x;
    return x * (27.0 + x2) / (27.0 + 9.0 * x2);
}

// sigmoide(x) = 0.5 + 0.5*tanh(x/2), entao da pra reaproveitar a de cima
double sigmoideRapida(double x)
{
    return 0.5 + 0.5 * tanhRapida(0.5 * x);
}


// indice do bias do neuronio j da camada l
int rede_idxBias(Rede* r, int l, int j)
{
    return r->inicioCamada[l] + j * (r->tamanho[l-1] + 1);
}

// peso da ligacao (neuronio k da camada l-1) -> (neuronio j da camada l)
double rede_peso(Rede* r, int l, int j, int k)
{
    return r->pesos[rede_idxBias(r, l, j) + 1 + k];
}


// sorteia todos os pesos. o intervalo cai conforme o numero de entradas do
// neuronio, pra tanh nao saturar logo de cara
void rede_aleatoria(Rede* r)
{
    for(int l = 1; l < r->numCamadas; l++)
    {
        double lim = 1.0 / sqrt((double)r->tamanho[l-1]);
        int fim = r->inicioCamada[l] + r->tamanho[l] * (r->tamanho[l-1] + 1);
        for(int i = r->inicioCamada[l]; i < fim; i++)
            r->pesos[i] = sorteiaEntre(-lim, lim) * 2.0;
    }
}

// cria a rede. tamanhos[] = {entradas, oculta1, ..., saidas}
Rede* rede_criar(int numCamadas, const int* tamanhos)
{
    if(numCamadas < 2 || numCamadas > REDE_MAX_CAMADAS)
    {
        printf("rede_criar: numero de camadas invalido (%d)\n", numCamadas);
        exit(1);
    }

    Rede* r = (Rede*)malloc(sizeof(Rede));
    r->numCamadas = numCamadas;
    r->qtdPesos = 0;

    for(int l = 0; l < numCamadas; l++)
    {
        r->tamanho[l] = tamanhos[l];
        r->valor[l] = (double*)calloc(tamanhos[l], sizeof(double));
        r->inicioCamada[l] = r->qtdPesos;
        if(l > 0)
            r->qtdPesos += tamanhos[l] * (tamanhos[l-1] + 1);
    }

    r->pesos = (double*)malloc(r->qtdPesos * sizeof(double));
    rede_aleatoria(r);
    return r;
}

void rede_destruir(Rede* r)
{
    if(r == NULL) return;
    for(int l = 0; l < r->numCamadas; l++)
        free(r->valor[l]);
    free(r->pesos);
    free(r);
}

// copia so os pesos (as duas redes tem que ter o mesmo formato)
void rede_copiarPesos(Rede* destino, Rede* origem)
{
    for(int i = 0; i < origem->qtdPesos; i++)
        destino->pesos[i] = origem->pesos[i];
}

/*
    Propagacao pra frente.
    Camadas ocultas usam tanh (sai entre -1 e 1, combina com as entradas
    normalizadas). A saida usa sigmoide, entao cada saida vira uma
    "probabilidade" de 0 a 1 e a decisao e so comparar com 0.5.
*/
void rede_calcular(Rede* r, const double* entrada, double* saida)
{
    for(int i = 0; i < r->tamanho[0]; i++)
        r->valor[0][i] = entrada[i];

    int ultima = r->numCamadas - 1;

    for(int l = 1; l <= ultima; l++)
    {
        int nAnt = r->tamanho[l-1];
        double* ant = r->valor[l-1];

        for(int j = 0; j < r->tamanho[l]; j++)
        {
            double* w = &r->pesos[rede_idxBias(r, l, j)];
            double soma = w[0];               // bias
            for(int k = 0; k < nAnt; k++)
                soma += w[k+1] * ant[k];

            if(l == ultima) r->valor[l][j] = sigmoideRapida(soma);
            else            r->valor[l][j] = tanhRapida(soma);
        }
    }

    if(saida != NULL)
    {
        for(int i = 0; i < r->tamanho[ultima]; i++)
            saida[i] = r->valor[ultima][i];
    }
}


/*
    Arquivo em texto (da pra abrir no bloco de notas e ver os pesos):
        linha 1: numCamadas tam0 tam1 ... tamN
        depois:  um peso por linha
*/
int rede_salvar(Rede* r, const char* caminho)
{
    FILE* f = fopen(caminho, "w");
    if(f == NULL)
    {
        printf("Nao consegui salvar a rede em '%s'\n", caminho);
        return 0;
    }

    fprintf(f, "%d", r->numCamadas);
    for(int l = 0; l < r->numCamadas; l++)
        fprintf(f, " %d", r->tamanho[l]);
    fprintf(f, "\n");

    for(int i = 0; i < r->qtdPesos; i++)
        fprintf(f, "%.10f\n", r->pesos[i]);

    fclose(f);
    return 1;
}

// le os pesos de um arquivo pra dentro de uma rede ja criada.
// se o formato for diferente, nao mexe em nada e retorna 0
int rede_carregar(Rede* r, const char* caminho)
{
    FILE* f = fopen(caminho, "r");
    if(f == NULL)
    {
        printf("Arquivo de rede '%s' nao encontrado\n", caminho);
        return 0;
    }

    int n;
    if(fscanf(f, "%d", &n) != 1 || n != r->numCamadas)
    {
        printf("'%s': numero de camadas nao bate com a rede atual\n", caminho);
        fclose(f);
        return 0;
    }
    for(int l = 0; l < n; l++)
    {
        int t;
        if(fscanf(f, "%d", &t) != 1 || t != r->tamanho[l])
        {
            printf("'%s': camada %d tem tamanho diferente\n", caminho, l);
            fclose(f);
            return 0;
        }
    }

    double* tmp = (double*)malloc(r->qtdPesos * sizeof(double));
    for(int i = 0; i < r->qtdPesos; i++)
    {
        if(fscanf(f, "%lf", &tmp[i]) != 1)
        {
            printf("'%s': faltam pesos no arquivo\n", caminho);
            free(tmp);
            fclose(f);
            return 0;
        }
    }
    for(int i = 0; i < r->qtdPesos; i++)
        r->pesos[i] = tmp[i];

    free(tmp);
    fclose(f);
    return 1;
}

#endif
