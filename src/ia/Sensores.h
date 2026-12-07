/*
    Sensores.h - o que o passaro "enxerga" antes de decidir.

    Na versao antiga as entradas iam cruas pra rede (distancia de 300 pixels,
    abertura de 175...) e por isso os pesos tinham que ser sorteados entre
    -1000 e 1000. Aqui tudo e dividido por uma escala pra ficar perto de [-1,1].

    Precisa ser incluido depois de Variaveis.h e FuncoesAuxiliares.h
    (usa os canos, o SpriteCano e ProcurarProximoObstaculo).
*/
#ifndef IA_SENSORES_H
#define IA_SENSORES_H

#define QTD_SENSORES 7

// escalas usadas pra normalizar (valores tirados do proprio jogo)
#define ESCALA_DIST_X     300.0   // distancia entre canos e 275
#define ESCALA_DIST_Y     200.0
#define ESCALA_VEL_Y      5.0     // pulo da 3.5 de velocidade
#define ABERTURA_NORMAL   175.0
#define CHAO_LIMITE       75.0    // abaixo disso o passaro morre
#define TETO_LIMITE       800.0   // acima disso tambem

const char* nomeSensor[QTD_SENSORES] =
{
    "Dist. horizontal",
    "Dist. vertical",
    "Vel. do passaro",
    "Vel. do cano",
    "Abertura",
    "Altura",
    "Paraquedas pronto"
};

double centroBuraco(int c)
{
    double topoCanoBaixo = canoInferior[c].Y + SpriteCano.Altura;
    return (topoCanoBaixo + canoSuperior[c].Y) / 2.0;
}

double tamanhoBuraco(int c)
{
    return canoSuperior[c].Y - (canoInferior[c].Y + SpriteCano.Altura);
}

// o cano vermelho tem abertura de 75, os normais 175
int ehCanoParaquedas(int c)
{
    return tamanhoBuraco(c) < 100;
}

// preenche entrada[QTD_SENSORES] para o passaro i olhando para o cano c
// (o cano ja vem calculado de ia_atualizarFitness, nao precisa procurar de novo)
void lerSensores(int i, int c, double* entrada)
{
    Passaros* p = &Passaro[i];

    double dx = (canoSuperior[c].X + SpriteCano.Largura / 2.0) - p->X;
    double dy = centroBuraco(c) - p->Y;

    entrada[0] = dx / ESCALA_DIST_X;
    entrada[1] = dy / ESCALA_DIST_Y;
    entrada[2] = p->VelocidadeY / ESCALA_VEL_Y;
    entrada[3] = canoSuperior[c].Vy;                       // ja vem entre -1 e 1
    entrada[4] = tamanhoBuraco(c) / ABERTURA_NORMAL;       // 1 = normal, ~0.4 = cano do paraquedas
    entrada[5] = (p->Y - CHAO_LIMITE) / (TETO_LIMITE - CHAO_LIMITE);
    entrada[6] = (p->ParaquedasCooldown >= 4000.0) ? 1.0 : 0.0;
}

#endif
