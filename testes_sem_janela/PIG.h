// PIG "falsa" usada so para os testes sem janela: nao abre janela nem desenha nada,
// e o tempo e simulado (cada passo avanca 0,005 s). O resto do jogo e o mesmo.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define ALT_TELA 768
#define LARG_TELA 1366
typedef unsigned int Uint32;
typedef struct { int x, y; } SDL_Point;
typedef struct { unsigned char r,g,b,a; } PIG_Cor;
#define PRETO ((PIG_Cor){0,0,0,255})
#define BRANCO ((PIG_Cor){255,255,255,255})
#define VERMELHO ((PIG_Cor){255,0,0,255})
#define AZUL ((PIG_Cor){0,0,255,255})
#define VERDE ((PIG_Cor){0,255,0,255})
#define CINZA ((PIG_Cor){128,128,128,255})
#define CINZA_CLARO ((PIG_Cor){200,200,200,255})
#define AMARELO ((PIG_Cor){255,255,0,255})
#define CIANO ((PIG_Cor){0,255,255,255})
#define LARANJA ((PIG_Cor){255,128,0,255})
#define ROXO ((PIG_Cor){128,0,128,255})
enum { TECLA_BAIXO=1, TECLA_CIMA, TECLA_ESC, TECLA_BARRAESPACO, TECLA_z, TECLA_t };
int PIG_JogoRodando = 1, PIG_Tecla = 0; int PIG_meuTeclado[512];
double relogioSim = 0; double inicioTimer[100000]; int qtdTimers = 0;
int CriarTimer(){ inicioTimer[qtdTimers] = relogioSim; return qtdTimers++; }
double TempoDecorrido(int t){ return relogioSim - inicioTimer[t]; }
void ReiniciarTimer(int t){ inicioTimer[t] = relogioSim; }
Uint32 SDL_GetTicks(){ return 0; }
void CriarJanela(const char*, int){}
int CriarSprite(const char*){ return 0; }
void DefinirColoracao(int, PIG_Cor){} void DefinirOpacidade(int, int){}
void DesenharSprite(int,int,int,int,int,float,int=0){}
void DesenharLinhaSimples(int,int,int,int,PIG_Cor){}
void DesenharRetangulo(int,int,int,int,PIG_Cor){}
void DesenharPonto(int,int,PIG_Cor,int){}
void DesenharLinhas(SDL_Point*,int,PIG_Cor){}
void EscreverEsquerda(const char*,int,int,int){}
int CriarFonteNormal(const char*,int,PIG_Cor,int,PIG_Cor){ return 0; }
void IniciarDesenho(){} void EncerrarDesenho(){} void AtualizarJanela(){} void FinalizarJanela(){}
#define main jogo_main
