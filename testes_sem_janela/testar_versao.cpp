/*
    Roda o treino de uma versao da IA sem abrir janela, o mais rapido possivel.
    Usa o mesmo main.cpp do jogo (a PIG.h desta pasta substitui a de verdade),
    entao a simulacao e a IA sao exatamente as mesmas. O testes.txt e gravado
    na pasta de onde o programa for executado.

    uso: testar_versao <versao> <semente> [max_passos]
    para quando algum passaro passar de 40 canos, ou quando chegar em max_passos.
    No fim imprime uma linha:
      versao;semente;ger_10_canos;ger_1o_vermelho;ger_40_canos;segundos;geracoes
    (-1 = nao chegou)
*/
#include "main.cpp"
#undef main

int main(int argc, char** argv)
{
    if(argc < 3)
    {
        fprintf(stderr, "uso: testar_versao <versao> <semente> [max_passos]\n");
        return 1;
    }

    char* argsVersao[2] = { argv[0], argv[1] };
    int semente = atoi(argv[2]);
    long long maxPassos = (argc > 3) ? atoll(argv[3]) : 1500000;

    srand(semente);
    freopen("NUL", "w", stdout);      // cala o printf de cada geracao
    ia_escolherVersao(2, argsVersao);
    ConfiguracoesIniciais();

    clock_t inicio = clock();
    long long passos = 0;
    int ger10 = -1, gerVermelho = -1, ger40 = -1;

    while(passos < maxPassos && ger40 < 0)
    {
        PassoSimulacao();
        relogioSim += 0.005;
        passos++;

        int canos = 0, vermelhos = 0;
        for(int i = 0; i < POPULACAO_TAMANHO; i++)
        {
            if(Passaro[i].CanosPassados > canos)     canos = Passaro[i].CanosPassados;
            if(Passaro[i].CanosVermelhos > vermelhos) vermelhos = Passaro[i].CanosVermelhos;
        }
        if(ger10 < 0 && canos >= 10)            ger10 = evo.geracao;
        if(gerVermelho < 0 && vermelhos >= 1)   gerVermelho = evo.geracao;
        if(ger40 < 0 && canos >= 40)            ger40 = evo.geracao;
    }

    double seg = (double)(clock() - inicio) / CLOCKS_PER_SEC;
    fprintf(stderr, "%s;%d;%d;%d;%d;%.1f;%d\n", argv[1], semente, ger10, gerVermelho, ger40, seg, evo.geracao);
    return 0;
}
