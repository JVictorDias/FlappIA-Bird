// ============================================================
//  Desenhar.h
//  Todo o desenho: cenario, passaros, canos, chao, grafico de fitness e painel da rede neural.
// ============================================================


// Escurece/clareia uma cor multiplicando R, G e B por um fator de intensidade
PIG_Cor calcularCor(double Intensidade, PIG_Cor CorBase)
{
    // Componente vermelha
    CorBase.r = CorBase.r*Intensidade;
    // Componente verde
    CorBase.g = CorBase.g*Intensidade;
    // Componente azul
    CorBase.b = CorBase.b*Intensidade;

    // Devolve a cor calculada
    return CorBase;
}


// Desenha a rede do passaro em destaque.
// Funciona pra qualquer numero de camadas, le tudo direto do struct Rede.
// (X,Y) e o canto de baixo da area, Y da PIG cresce pra cima.
void DesenharRedeNeural(int X, int Y, int Largura, int Altura)
{
    Rede* r = MelhorPassaro->Cerebro;
    double tamNeuronio = 20;
    double posX[REDE_MAX_CAMADAS][16];
    double posY[REDE_MAX_CAMADAS][16];
    char texto[200];

    // posicao de cada neuronio: camadas em colunas, cada coluna centralizada
    int maior = 0;
    for(int l=0; l<r->numCamadas; l++)
        if(r->tamanho[l] > maior) maior = r->tamanho[l];

    double passoY = Altura / (double)maior;
    double passoX = Largura / (double)(r->numCamadas - 1);
    double meio = Y + Altura/2.0;

    for(int l=0; l<r->numCamadas; l++)
    {
        for(int j=0; j<r->tamanho[l] && j<16; j++)
        {
            posX[l][j] = X + l*passoX;
            posY[l][j] = meio + ((r->tamanho[l]-1)/2.0 - j) * passoY;
        }
    }

    // ligacoes: verde se o sinal que passa e positivo, vermelho se negativo.
    // ligacao com contribuicao muito pequena fica cinza pra nao poluir
    for(int l=1; l<r->numCamadas; l++)
    {
        for(int j=0; j<r->tamanho[l]; j++)
        {
            for(int k=0; k<r->tamanho[l-1]; k++)
            {
                double sinal = rede_peso(r, l, j, k) * r->valor[l-1][k];
                PIG_Cor cor = CINZA_CLARO;
                if(sinal >  0.15) cor = VERDE;
                if(sinal < -0.15) cor = VERMELHO;
                DesenharLinhaSimples(posX[l-1][k], posY[l-1][k], posX[l][j], posY[l][j], cor);
            }
        }
    }

    // entradas: o brilho acompanha o valor do sensor
    for(int i=0; i<r->tamanho[0]; i++)
    {
        double v = fabs(r->valor[0][i]);
        if(v > 1) v = 1;

        DefinirColoracao(SpriteNeuronAtivado, calcularCor(0.3 + 0.7*v, BRANCO));
        DefinirOpacidade(SpriteLuz, v*255);
        DesenharSprite(SpriteLuz, posX[0][i], posY[0][i], 3.5*tamNeuronio, 3.5*tamNeuronio, 0, 0);
        DesenharSprite(SpriteNeuronAtivado, posX[0][i], posY[0][i], tamNeuronio, tamNeuronio, 0, 0);
        DefinirOpacidade(SpriteLuz, 255);
        DefinirColoracao(SpriteNeuronAtivado, BRANCO);

        DesenharSprite(SpriteSeta, posX[0][i] - 56, posY[0][i], 64, 12, 0, 0);

        // segurando ESPACO mostra o nome e o valor de cada sensor
        if(PIG_meuTeclado[TECLA_BARRAESPACO])
        {
            sprintf(texto, "%s: %.2f", nomeSensor[versao->sensores[i]], r->valor[0][i]);
            EscreverEsquerda(texto, posX[0][i] - 250, posY[0][i] - 5, Fonte);
        }
    }

    // ocultas (tanh) ligam acima de 0, saidas (sigmoide) acima de 0.5
    for(int l=1; l<r->numCamadas; l++)
    {
        bool saida = (l == r->numCamadas-1);
        double limiar = saida ? 0.5 : 0.0;

        for(int j=0; j<r->tamanho[l]; j++)
        {
            int spr = SpriteNeuronDesativado;
            if(r->valor[l][j] > limiar)
            {
                spr = SpriteNeuronAtivado;
                DesenharSprite(SpriteLuz, posX[l][j], posY[l][j], 3.5*tamNeuronio, 3.5*tamNeuronio, 0, 0);
            }
            DesenharSprite(spr, posX[l][j], posY[l][j], tamNeuronio, tamNeuronio, 0, 0);

            if(saida && j < IA_QTD_SAIDAS)
            {
                sprintf(texto, "%s %.0f%%", nomeSaida[j], r->valor[l][j]*100);
                EscreverEsquerda(texto, posX[l][j] + 18, posY[l][j] - 5, FontePequena);
            }
        }
    }
}

// Grafico de fitness por geracao: azul = melhor, vermelho = media.
// O ultimo ponto e a geracao que esta rodando agora.
void DesenharGrafico(int X, int Y, double Largura, int Altura)
{
    SDL_Point linhaMelhor[AG_TAM_HISTORICO+1];
    SDL_Point linhaMedia[AG_TAM_HISTORICO+1];
    int qtd = evo.qtdHistorico + 1;

    double topo = ag_melhorDaHistoria();
    if(ia_fitnessMaximoAtual() > topo) topo = ia_fitnessMaximoAtual();
    if(topo < 1) topo = 1;      // comeco do treino, evita dividir por zero

    double escalaY = topo / (double)Altura;
    double escalaX = (evo.qtdHistorico > 0) ? Largura / (double)evo.qtdHistorico : 0;

    // grade
    for(int i=1; i<11; i++)
    {
        DesenharLinhaSimples(X, Y+i*(Altura/10), X+Largura, Y+i*(Altura/10), CINZA_CLARO);
        DesenharLinhaSimples(X+i*(Largura/10), Y, X+i*(Largura/10), Y+Altura, CINZA_CLARO);
    }
    DesenharLinhaSimples(X, Y, X+Largura, Y,        PRETO);
    DesenharLinhaSimples(X, Y, X,         Y+Altura, PRETO);

    for(int i=0; i<qtd; i++)
    {
        double melhor, media;
        if(i == evo.qtdHistorico)
        {
            melhor = ia_fitnessMaximoAtual();
            media  = ia_fitnessMedioAtual();
        }
        else
        {
            melhor = evo.histMelhor[i];
            media  = evo.histMedia[i];
        }

        int px = X + 1 + (int)(i*escalaX);
        int yMelhor = Y + 1 + (int)(melhor/escalaY);
        int yMedia  = Y + 1 + (int)(media/escalaY);

        DesenharPonto(px, yMedia,  VERMELHO, 3);
        DesenharPonto(px, yMelhor, AZUL, 3);

        // DesenharLinhas usa o Y da SDL (cresce pra baixo)
        linhaMedia[i].x  = px;  linhaMedia[i].y  = ALT_TELA - yMedia;
        linhaMelhor[i].x = px;  linhaMelhor[i].y = ALT_TELA - yMelhor;
    }

    DesenharLinhas(linhaMelhor, qtd, AZUL);
    DesenharLinhas(linhaMedia,  qtd, VERMELHO);
}

// Desenha todos os pares de canos
void DesenharObstaculos()
{
    // Percorre os obstaculos
    for(int i=0; i<QTD_OBSTACULOS; i++)
    {
        // Se a abertura e menor ou igual a 75 (cano especial do paraquedas)...
        if(canoSuperior[i].Y - (canoInferior[i].Y + SpriteCano.Altura) <= 75)
        {
            // Pinta o cano de vermelho
            DefinirColoracao(SpriteCano.Objeto, VERMELHO);
        }

        // Desenha o cano de cima
        DesenharSprite(canoSuperior[i].sprite->Objeto,
                       canoSuperior[i].X,
                       canoSuperior[i].Y,
                       canoSuperior[i].sprite->Largura,
                       canoSuperior[i].sprite->Altura,
                       // Sem rotacao e espelhado na vertical
                       0, 1);

        // Desenha o cano de baixo
        DesenharSprite(canoInferior[i].sprite->Objeto,
                       canoInferior[i].X,
                       canoInferior[i].Y,
                       canoInferior[i].sprite->Largura,
                       canoInferior[i].sprite->Altura,
                       // Rotacionado 180 graus e espelhado
                       180, 1);

        // Se era o cano especial...
        if(canoSuperior[i].Y - (canoInferior[i].Y + SpriteCano.Altura) <= 75)
        {
            // Restaura a cor branca
            DefinirColoracao(SpriteCano.Objeto, BRANCO);
        }
    }
}

// Desenha os tiles do chao
void DesenharChao()
{
    // Percorre os tiles
    for(int i=0; i<CHAO_QUANTIDADE; i++)
    {
        // Desenha cada tile
        DesenharSprite(chao[i].sprite->Objeto,
                       chao[i].X,
                       chao[i].Y,
                       chao[i].sprite->Largura,
                       chao[i].sprite->Altura,
                       0, 1);
    }
}

// Pinta o fundo do ceu
void DesenharFundo()
{
    // Cor azul clara do ceu (R, G, B, A)
    PIG_Cor cor = ((PIG_Cor){110,200,205,255});
    // Retangulo que cobre a tela toda
    DesenharRetangulo(0, 0, ALT_TELA, LARG_TELA, cor);
}

// Desenha todos os passaros
void DesenharPassaros()
{
    // Variaveis auxiliares do sprite
    int Frame, Largura, Altura, Sprite;
    // Angulo do passaro
    double Angulo;

    // Percorre os passaros
    for(int i=0; i<QuantidadePassaros; i++)
    {
        // Se esta de paraquedas...
        if(Passaro[i].Estado == 2)
        {
            // Desenha o paraquedas em cima do passaro
            DesenharSprite(SpriteParaquedas.Objeto,
                           Passaro[i].X,
                           Passaro[i].Y + SpriteBirds[0][0].Altura/2,
                           SpriteParaquedas.Largura,
                           SpriteParaquedas.Altura,
                           0, 0);
        }

        // Frame atual da animacao
        Sprite  = Passaro[i].SpriteAtual;

        // ID da imagem do frame
        Frame   = Passaro[i].sprite[Sprite]->Objeto;
        // Largura do frame
        Largura = Passaro[i].sprite[Sprite]->Largura;
        // Altura do frame
        Altura  = Passaro[i].sprite[Sprite]->Altura;
        // Angulo de inclinacao
        Angulo  = Passaro[i].Angulo;

        // Desenha o passaro; o -20 e um ajuste visual do angulo
        DesenharSprite( Frame,
                        Passaro[i].X,
                        Passaro[i].Y,
                        Largura,
                        Altura,
                        Angulo-20, 0);

    }
}

// Desenha as nuvens
void DesenharNuvens()
{
    // Percorre as nuvens
    for(int i=0; i<QTD_NUVEM; i++)
    {
        // Desenha cada nuvem
        DesenharSprite(nuvem[i].sprite->Objeto,
                       nuvem[i].X,
                       nuvem[i].Y,
                       nuvem[i].sprite->Largura,
                       nuvem[i].sprite->Altura,
                       0, 1);
    }
}

// Desenha os predios
void DesenharPredios()
{
    // Percorre os predios
    for(int i=0; i<QTD_PREDIO; i++)
    {
        // Desenha cada predio
        DesenharSprite(predio[i].sprite->Objeto,
                       predio[i].X,
                       predio[i].Y,
                       predio[i].sprite->Largura,
                       predio[i].sprite->Altura,
                       0, 1);
    }
}

// Desenha as arvores
void DesenharArvores()
{
    // Percorre as arvores
    for(int i=0; i<QTD_ARVORE; i++)
    {
        // Desenha cada arvore
        DesenharSprite(arvore[i].sprite->Objeto,
                       arvore[i].X,
                       arvore[i].Y,
                       arvore[i].sprite->Largura,
                       arvore[i].sprite->Altura,
                       0, 1);
    }
}

// Desenha o painel lateral (grafico + rede neural)
void DesenharInterface()
{
    // Cor de fundo do painel
    PIG_Cor cor = ((PIG_Cor){110,200,205,255});
    // X onde o painel comeca (300 px a esquerda da borda)
    double X = LARG_TELA-300;

    // Fundo do painel
    DesenharRetangulo(X, 0, ALT_TELA, 300, cor);
    // Linha separando o painel do jogo
    DesenharLinhaSimples(X,0,X,ALT_TELA,PRETO);
    // Desenha o grafico de fitness
    DesenharGrafico(X, 0, LARG_GRAFICO, 300);
    // Desenha a rede neural do passaro em destaque
    DesenharRedeNeural(X+70, 310, 140, 250);
}

// Desenha um frame completo do jogo
void Desenhar()
{
    // Posicao Y do primeiro texto de status
    int BASE = 730;
    // Posicao X dos textos de status
    double X = LARG_TELA-290;

    // Se ESC nao desligou o desenho...
    if(DesenharTela == 1)
    {
        // Limpa o buffer de desenho
        IniciarDesenho();

        // Fundo do ceu
        DesenharFundo();

        // Nuvens
        DesenharNuvens();
        // Predios
        DesenharPredios();
        // Arvores
        DesenharArvores();

        // Passaros
        DesenharPassaros();
        // Canos
        DesenharObstaculos();
        // Chao
        DesenharChao();

        // Painel lateral
        DesenharInterface();

        // Buffer para os textos
        char String[1000];

        // Texto da geracao atual
        sprintf(String,"Gera��o: %d", evo.geracao);
        // Escreve
        EscreverEsquerda(String, X, BASE, FontePretaGrande);

        // Texto do clock (periodo da simulacao)
        sprintf(String,"Clock: %f segundo", Periodo);
        // Escreve
        EscreverEsquerda(String, X, BASE-30, FontePretaGrande);

        // Rotulo da distancia recorde
        sprintf(String,"Distancia Recorde:");
        // Escreve
        EscreverEsquerda(String, X, BASE-60, FontePretaGrande);

        // Valor da distancia recorde
        sprintf(String,"%.0f pixels", DistanciaRecorde);
        // Escreve em azul
        EscreverEsquerda(String, X+165, BASE-60, FonteAzulGrande);

        // Rotulo da distancia atual
        sprintf(String,"Distancia Atual:");
        // Escreve
        EscreverEsquerda(String, X, BASE-90, FontePretaGrande);

        // Valor da distancia atual
        sprintf(String,"%.0f pixels", DistanciaAtual);
        // Escreve
        EscreverEsquerda(String, X+165, BASE-90, FontePretaGrande);

        // Situacao do algoritmo genetico
        if(MODO_JOGO == EVOLUCAO)
        {
            sprintf(String,"Mutacao: %.1f%%  |  Recorde fitness: %.0f", evo.taxaMutacao*100, evo.recorde);
            EscreverEsquerda(String, X, BASE-115, Fonte);
            sprintf(String,"Versao %d: %s", numVersao, versao->nome);
            EscreverEsquerda(String, X, BASE-135, Fonte);
        }

        // Mostra o frame na tela
        EncerrarDesenho();
    }
}
