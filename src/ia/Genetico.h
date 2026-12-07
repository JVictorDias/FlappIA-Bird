/*
    Genetico.h - algoritmo genetico que evolui os pesos das redes.

    Cada geracao:
      1. ordena a populacao pelo fitness
      2. os melhores (elite) passam direto, sem mudar nada
      3. o resto nasce de dois pais escolhidos por torneio + crossover uniforme
      4. os filhos sofrem mutacao gaussiana
      5. uns poucos individuos sao totalmente novos (aleatorios), pra nao
         perder diversidade quando a populacao inteira fica parecida

    A taxa de mutacao e adaptativa: se o recorde fica muitas geracoes parado,
    ela sobe (explora mais). Quando aparece recorde novo ela volta pro normal.

    Esse arquivo nao sabe nada do jogo, so recebe as redes e os fitness.
*/
#ifndef IA_GENETICO_H
#define IA_GENETICO_H

#include "Rede.h"

// parametros fixos do AG. mutacao, forca da mutacao e crossover
// vem da versao escolhida (ver Versoes.h) atraves de ag_configurar()
#define AG_ELITE_PORCENTO        0.02    // 2% melhores passam direto
#define AG_NOVOS_PORCENTO        0.03    // 3% aleatorios por geracao
#define AG_TAM_TORNEIO           5
#define AG_MUTACAO_MAX           0.30
#define AG_CHANCE_RESET_PESO     0.02    // as vezes troca o peso inteiro por um novo
#define AG_PACIENCIA             8       // geracoes sem melhora ate aumentar a mutacao
#define AG_LIMITE_PESO           8.0     // pesos nao passam disso (evita explodir)

#define AG_TAM_HISTORICO         297     // mesmo tamanho do grafico da interface

typedef struct
{
    // configuracao
    double mutacaoBase;
    double forcaMutacao;
    double chanceCrossover;
    char arquivoMelhor[64];          // onde salvar a rede quando sai recorde

    int geracao;
    double taxaMutacao;
    int semMelhora;
    double recorde;                  // melhor fitness de todas as geracoes

    // historico pro grafico. quando enche, descarta o mais antigo
    int qtdHistorico;
    double histMelhor[AG_TAM_HISTORICO];
    double histMedia[AG_TAM_HISTORICO];

    // area de trabalho: aqui os filhos sao montados antes de sobrescrever os pais
    int tamPopulacao;
    int qtdPesos;
    double* filhos;
    int* ordem;
} Evolucao;

Evolucao evo;


// chamar antes de ag_iniciar
void ag_configurar(double mutacao, double forca, double crossover, const char* arquivoMelhor)
{
    evo.mutacaoBase = mutacao;
    evo.forcaMutacao = forca;
    evo.chanceCrossover = crossover;
    snprintf(evo.arquivoMelhor, sizeof(evo.arquivoMelhor), "%s", arquivoMelhor);
}

void ag_iniciar(int tamPopulacao, int qtdPesos)
{
    evo.geracao = 0;
    evo.taxaMutacao = evo.mutacaoBase;
    evo.semMelhora = 0;
    evo.recorde = 0;
    evo.qtdHistorico = 0;
    evo.tamPopulacao = tamPopulacao;
    evo.qtdPesos = qtdPesos;
    evo.filhos = (double*)malloc((size_t)tamPopulacao * qtdPesos * sizeof(double));
    evo.ordem = (int*)malloc(tamPopulacao * sizeof(int));
}

// ponteiro global usado pelo qsort (qsort nao deixa passar contexto)
static double* fitnessOrdenacao;

int ag_compararFitness(const void* a, const void* b)
{
    double fa = fitnessOrdenacao[*(const int*)a];
    double fb = fitnessOrdenacao[*(const int*)b];
    if(fa < fb) return 1;     // decrescente
    if(fa > fb) return -1;
    return 0;
}

// escolhe AG_TAM_TORNEIO individuos ao acaso e devolve o melhor deles
int ag_torneio(double* fitness, int n)
{
    int vencedor = rand() % n;
    for(int t = 1; t < AG_TAM_TORNEIO; t++)
    {
        int desafiante = rand() % n;
        if(fitness[desafiante] > fitness[vencedor])
            vencedor = desafiante;
    }
    return vencedor;
}

double ag_limitar(double w)
{
    if(w >  AG_LIMITE_PESO) return  AG_LIMITE_PESO;
    if(w < -AG_LIMITE_PESO) return -AG_LIMITE_PESO;
    return w;
}

void ag_mutar(double* genes, int n)
{
    for(int g = 0; g < n; g++)
    {
        if(sorteia01() >= evo.taxaMutacao)
            continue;

        if(sorteia01() < AG_CHANCE_RESET_PESO)
            genes[g] = sorteiaEntre(-1.0, 1.0);
        else
            genes[g] = ag_limitar(genes[g] + sorteiaGauss() * evo.forcaMutacao);
    }
}

void ag_registrarHistorico(double melhor, double media)
{
    if(evo.qtdHistorico == AG_TAM_HISTORICO)
    {
        for(int i = 0; i < AG_TAM_HISTORICO - 1; i++)
        {
            evo.histMelhor[i] = evo.histMelhor[i+1];
            evo.histMedia[i]  = evo.histMedia[i+1];
        }
        evo.qtdHistorico--;
    }
    evo.histMelhor[evo.qtdHistorico] = melhor;
    evo.histMedia[evo.qtdHistorico]  = media;
    evo.qtdHistorico++;
}

double ag_melhorDaHistoria()
{
    double m = 0;
    for(int i = 0; i < evo.qtdHistorico; i++)
        if(evo.histMelhor[i] > m) m = evo.histMelhor[i];
    return m;
}

/*
    Gera a proxima geracao sobrescrevendo os pesos de cerebros[].
    Retorna o indice (no vetor original) do melhor individuo da geracao
    que acabou, antes de mexer nos pesos.
*/
int ag_proximaGeracao(Rede** cerebros, double* fitness, int n)
{
    int P = evo.qtdPesos;

    for(int i = 0; i < n; i++) evo.ordem[i] = i;
    fitnessOrdenacao = fitness;
    qsort(evo.ordem, n, sizeof(int), ag_compararFitness);

    int idxMelhor = evo.ordem[0];
    double melhor = fitness[idxMelhor];
    double media = 0;
    for(int i = 0; i < n; i++) media += fitness[i];
    media /= n;

    ag_registrarHistorico(melhor, media);

    // recorde novo? salva a rede e volta a mutacao pro normal
    if(melhor > evo.recorde)
    {
        evo.recorde = melhor;
        evo.semMelhora = 0;
        evo.taxaMutacao = evo.mutacaoBase;
        rede_salvar(cerebros[idxMelhor], evo.arquivoMelhor);
    }
    else
    {
        evo.semMelhora++;
        if(evo.semMelhora >= AG_PACIENCIA)
        {
            evo.taxaMutacao *= 1.5;
            if(evo.taxaMutacao > AG_MUTACAO_MAX) evo.taxaMutacao = AG_MUTACAO_MAX;
            evo.semMelhora = 0;
        }
    }

    int qtdElite = (int)(n * AG_ELITE_PORCENTO);
    if(qtdElite < 1) qtdElite = 1;
    int qtdNovos = (int)(n * AG_NOVOS_PORCENTO);

    for(int f = 0; f < n; f++)
    {
        double* filho = &evo.filhos[(size_t)f * P];

        if(f < qtdElite)
        {
            // elite: copia igual
            double* pai = cerebros[evo.ordem[f]]->pesos;
            for(int g = 0; g < P; g++) filho[g] = pai[g];
        }
        else if(f >= n - qtdNovos)
        {
            for(int g = 0; g < P; g++) filho[g] = sorteiaEntre(-1.0, 1.0);
        }
        else
        {
            double* pai = cerebros[ag_torneio(fitness, n)]->pesos;
            double* mae = cerebros[ag_torneio(fitness, n)]->pesos;

            if(sorteia01() < evo.chanceCrossover)
            {
                // crossover uniforme: cada peso vem de um dos dois
                for(int g = 0; g < P; g++)
                    filho[g] = (rand() & 1) ? pai[g] : mae[g];
            }
            else
            {
                for(int g = 0; g < P; g++) filho[g] = pai[g];
            }
            ag_mutar(filho, P);
        }
    }

    // so agora copia de volta (antes os pais ainda estavam sendo lidos)
    for(int i = 0; i < n; i++)
    {
        double* origem = &evo.filhos[(size_t)i * P];
        for(int g = 0; g < P; g++)
            cerebros[i]->pesos[g] = origem[g];
    }

    printf("Geracao %4d | melhor %9.1f | media %8.1f | recorde %9.1f | mutacao %.3f\n",
           evo.geracao, melhor, media, evo.recorde, evo.taxaMutacao);

    evo.geracao++;
    return idxMelhor;
}

#endif
