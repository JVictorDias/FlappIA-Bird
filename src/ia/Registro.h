/*
    Registro.h - grava o resultado de cada geracao (ou partida) no testes.txt.

    O arquivo fica na pasta de onde o jogo roda (build/) e nunca e apagado:
    cada vez que o jogo abre, um cabecalho novo e adicionado no fim, com a
    data, o modo e a versao da IA. Assim da pra comparar as versoes depois.

    As colunas sao separadas por ';' e so tem numeros inteiros, entao da pra
    abrir direto no Excel/LibreOffice (Dados > Texto para colunas, separador ;).
*/
#ifndef IA_REGISTRO_H
#define IA_REGISTRO_H

#include <time.h>

#define ARQUIVO_TESTES  "testes.txt"

clock_t inicioDoRegistro;
int numPartida = 0;

void reg_iniciar(const char* nomeModo)
{
    inicioDoRegistro = clock();

    FILE* f = fopen(ARQUIVO_TESTES, "a");
    if(f == NULL)
    {
        printf("Nao consegui abrir '%s' para escrita\n", ARQUIVO_TESTES);
        return;
    }

    time_t agora = time(NULL);
    char data[32];
    strftime(data, sizeof(data), "%d/%m/%Y %H:%M", localtime(&agora));

    fprintf(f, "\n=== %s | modo %s | versao %d - %s ===\n", data, nomeModo, numVersao, versao->nome);

    fprintf(f, "# entradas: %d (", versao->qtdSensores);
    for(int i = 0; i < versao->qtdSensores; i++)
        fprintf(f, "%s%s", i ? ", " : "", nomeSensor[versao->sensores[i]]);
    fprintf(f, ") | ocultos:");
    for(int i = 0; i < versao->qtdOcultas; i++)
        fprintf(f, " %d", versao->ocultos[i]);
    fprintf(f, " | populacao: %d | mutacao: %.0f%% (forca %.2f) | crossover: %.0f%% | ajuste paraquedas: %s\n",
            versao->populacao, versao->mutacao*100, versao->forcaMutacao,
            versao->crossover*100, versao->ajusteParaquedas ? "sim" : "nao");

    if(MODO_JOGO == EVOLUCAO)
        fprintf(f, "geracao;distancia;canos;canos_vermelhos;fitness_melhor;fitness_media;tempo_s\n");
    else
        fprintf(f, "partida;distancia;canos_jogador;canos_ia;tempo_s\n");

    fclose(f);
}

// abre e fecha o arquivo a cada linha: se o jogo for fechado no meio, nada se perde
void reg_linha(const char* texto)
{
    FILE* f = fopen(ARQUIVO_TESTES, "a");
    if(f == NULL) return;
    fputs(texto, f);
    fclose(f);
}

double reg_segundos()
{
    return (double)(clock() - inicioDoRegistro) / CLOCKS_PER_SEC;
}

void reg_geracao(int geracao, double distancia, int canos, int vermelhos, double fitMelhor, double fitMedia)
{
    char linha[200];
    snprintf(linha, sizeof(linha), "%d;%.0f;%d;%d;%.0f;%.0f;%.0f\n",
             geracao, distancia, canos, vermelhos, fitMelhor, fitMedia, reg_segundos());
    reg_linha(linha);
}

void reg_partida(double distancia, int canosJogador, int canosIA)
{
    char linha[200];
    numPartida++;
    if(canosIA < 0)     // modo TESTE: nao tem passaro da IA
        snprintf(linha, sizeof(linha), "%d;%.0f;%d;-;%.0f\n",
                 numPartida, distancia, canosJogador, reg_segundos());
    else
        snprintf(linha, sizeof(linha), "%d;%.0f;%d;%d;%.0f\n",
                 numPartida, distancia, canosJogador, canosIA, reg_segundos());
    reg_linha(linha);
}

#endif
