// ============================================================
//  Inicializar.h
//  Inicializacao de chao, enfeites, canos e passaros a cada nova partida.
// ============================================================




// Cria os tiles do chao lado a lado
void InicializarChao()
{
    // Percorre os tiles
    for(int i=0; i<CHAO_QUANTIDADE; i++)
    {
        // Todos usam o mesmo sprite de chao
        chao[i].sprite = &SpriteChao;
        // Posiciona um ao lado do outro (209 = largura de um tile)
        chao[i].X = i*209.0;
        // Altura base do chao
        chao[i].Y = 0.0;
    }
}


// Posiciona as nuvens lado a lado no topo da tela
void InicializarNuvem()
{
    // Percorre as nuvens
    for(int i=0; i<QTD_NUVEM; i++)
    {
        // Sprite das nuvens
        nuvem[i].sprite = &SpriteNuvem;
        // Uma ao lado da outra, sem sobreposicao
        nuvem[i].X = i*nuvem[i].sprite->Largura;
        // Altura das nuvens
        nuvem[i].Y = 100;
    }
}

// Posiciona os predios lado a lado
void InicializarPredio()
{
    // Percorre os predios
    for(int i=0; i<QTD_PREDIO; i++)
    {
        // Sprite dos predios
        predio[i].sprite = &SpritePredio;
        // Um ao lado do outro
        predio[i].X = i*predio[i].sprite->Largura;
        // Altura dos predios
        predio[i].Y = 110;
    }
}

// Posiciona as arvores lado a lado
void InicializarArvore()
{
    // Percorre as arvores
    for(int i=0; i<QTD_ARVORE; i++)
    {
        // Sprite das arvores
        arvore[i].sprite = &SpriteArvore;
        // Uma ao lado da outra
        arvore[i].X = i*arvore[i].sprite->Largura;
        // Altura das arvores
        arvore[i].Y = 74;
    }
}

// Sorteia a altura do centro do buraco respeitando o chao e o teto da tela
double getY(int LimInf, int LimSup, int Abertura, int Amplitude)
{
    // Espaco livre onde o centro do buraco pode variar
    int GAP = LimSup-LimInf-(2*Amplitude)-(Abertura);
    // Valor aleatorio dentro desse espaco
    double Valor = rand()%GAP;
    // Soma os limites e a metade da abertura para o buraco nao encostar nas bordas
    return Valor + LimInf + Amplitude + (Abertura/2);
}

// Cria (ou recicla) um par de canos no indice indicado
void getNovoObstaculo(int Indice, int PrimeiroObstaculo)
{
    // Posicao horizontal do novo cano
    double X;
    // Altura padrao do buraco entre os canos
    double Abertura = 175.0;
    // Quanto o cano pode subir/descer (movimento de sobe-e-desce)
    double Amplitude = 150.0;
    // Sorteia a altura do centro do buraco
    double Y = getY(SpriteChao.Altura, ALT_TELA, Abertura, Amplitude);
    // Velocidade vertical aleatoria entre 0 e 0,99
    double Vy = (rand()%100)/100.0;

    // O primeiro cano do jogo nasce numa posicao fixa
    if(PrimeiroObstaculo == 1)
    {
        // Bem a direita da tela, para dar tempo ao jogador
        X = 1100;
    }
    // Os demais...
    else
    {
        // Acha o ultimo cano da fila
        int Indice = procurarUltimoObstaculo();
        // Cria o novo 275 pixels depois dele
        X = canoSuperior[Indice].X + 275;
    }

    // Direcao inicial do movimento vertical
    double Direcao;

    // Sorteia se o cano comeca subindo ou descendo
    if(rand()%2 == 0)
    {
        // Comeca subindo
        Direcao = 1;
    }
    else
    {
        // Comeca descendo
        Direcao = -1;
    }

    // De tempos em tempos cria um cano ESPECIAL para o paraquedas
    if(CanoParaquedasCooldown >= 4500.0)
    {
        // Reinicia o contador
        CanoParaquedasCooldown = 0;

        // Buraco bem menor: so da para passar de paraquedas
        Abertura = 75;
        // Cano especial nao se move
        Vy = 0;
        // Sem amplitude de movimento
        Amplitude = 0;
    }

    // Sprite do cano de cima
    canoSuperior[Indice].sprite = &SpriteCano;
    // Mesmo X do par
    canoSuperior[Indice].X = X;
    // Base do cano de cima fica no topo do buraco
    canoSuperior[Indice].Y = (Y+Abertura/2.0);
    // Velocidade vertical (com direcao)
    canoSuperior[Indice].Vy = Direcao*Vy;
    // Amplitude maxima do sobe-e-desce
    canoSuperior[Indice].AmplitudeMaxima = Amplitude;
    // Comeca no inicio da amplitude
    canoSuperior[Indice].AmplitudeAtual = 0;

    // Sprite do cano de baixo
    canoInferior[Indice].sprite = &SpriteCano;
    // Um pixel a esquerda para alinhar o desenho
    canoInferior[Indice].X = X-1;
    // Topo do cano de baixo fica no fundo do buraco
    canoInferior[Indice].Y = (Y-Abertura/2.0) - SpriteCano.Altura;
    // Mesma velocidade vertical
    canoInferior[Indice].Vy = Direcao*Vy;
    // Mesma amplitude
    canoInferior[Indice].AmplitudeMaxima = Amplitude;
    // Comeca no inicio
    canoInferior[Indice].AmplitudeAtual = 0;

}

// Zera os canos e cria a fila inicial de obstaculos
void InicializarObstaculos()
{
    // Percorre os obstaculos
    for(int i=0; i<QTD_OBSTACULOS; i++)
    {
        // Zera o X do cano de cima
        canoSuperior[i].X = 0;
        // Zera o X do cano de baixo
        canoInferior[i].X = 0;
    }
    // Zera o contador do cano especial
    CanoParaquedasCooldown = 0;

    // Cria o primeiro cano numa posicao fixa
    getNovoObstaculo(0, 1);
    // Cria os demais em sequencia
    for(int i=1; i<QTD_OBSTACULOS; i++)
    {
        // Cria o cano i depois do anterior
        getNovoObstaculo(i, 0);
    }
}




// Coloca um passaro no estado inicial de partida
void InicializarPassaro(int Indice, double X, double Y)
{
    // Estado 0 = normal (vivo)
    Passaro[Indice].Estado = 0;
    // Angulo zerado
    Passaro[Indice].Angulo = 0;
    // Posicao X recebida
    Passaro[Indice].X = X;
    // Posicao Y recebida
    Passaro[Indice].Y = Y;
    // Sem velocidade vertical
    Passaro[Indice].VelocidadeY = 0;
    // Primeiro frame da animacao
    Passaro[Indice].SpriteAtual = 0;
    // Paraquedas disponivel desde o inicio
    Passaro[Indice].ParaquedasCooldown = 0;

    // fitness e dados da IA comecam do zero
    ia_novaPartida(Indice);
}

// Zera o historico do grafico
void InicializarGrafico()
{
    // Percorre o historico
    for(int i=0; i<LARG_GRAFICO; i++)
    {
        // Zera a media
        grafico.MediaFitness[i] = 0;
        // Zera o melhor
        grafico.MelhorFitness[i] = 0;
    }
}

