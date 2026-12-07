// ============================================================
//  Atualizar.h
//  Atualizacoes por frame: escolha do melhor passaro, inclinacao do bico e animacao das asas.
// ============================================================

// Procura o passaro VIVO que esta mais a frente (maior X) e devolve o ponteiro para ele
Passaros* getMelhorPassaro()
{
    // Maior valor de X encontrado ate agora
    double Maior = 0;
    // Indice do passaro que tem esse maior X
    int Indice = 0;

    // Percorre todos os passaros da populacao
    for(int i=0; i<POPULACAO_TAMANHO; i++)
    {
        // Ignora os mortos (Estado 3) e testa se este passou na frente dos outros
        if(Passaro[i].Estado != 3 && Passaro[i].X > Maior)
        {
            // Atualiza o recorde de X
            Maior = Passaro[i].X;
            // Guarda o indice desse passaro
            Indice = i;
        }
    }
    // Devolve o endereco do melhor passaro encontrado
    return &Passaro[Indice];
}


// Define qual passaro aparece no painel da rede neural
void AtualizarMelhorPassaro()
{
    // No modo TESTE mostramos sempre o passaro 0 (o que o jogador controla)
    if(MODO_JOGO == TESTE)
    {
        // Passaro 0 e o controlado pelo jogador
        MelhorPassaro = &Passaro[0];
    }

    // No modo DUELO mostramos o passaro 1 (o que usa a rede carregada do arquivo)
    if(MODO_JOGO == DUELO)
    {
        // Passaro 1 e o da rede neural
        MelhorPassaro = &Passaro[1];
    }

    // No modo EVOLUCAO mostramos o lider da populacao
    if(MODO_JOGO == EVOLUCAO)
    {
        // Se o melhor passaro morreu...
        if(MelhorPassaro->Estado == 3)
        {
            // Procura outro passaro vivo que esteja mais a frente
            MelhorPassaro = getMelhorPassaro();
        }
    }
}

// Faz o passaro inclinar o bico para baixo aos poucos, como no Flappy Bird original
void AtualizarAnguloPassaro()
{
    // Quanto o angulo diminui a cada passo da simulacao
    double Decremento = 0.8;

    // Percorre todos os passaros
    for(int i=0; i<QuantidadePassaros; i++)
    {
        // Mortos (3) e de paraquedas (2) nao inclinam
        if(Passaro[i].Estado != 3 && Passaro[i].Estado != 2)
        {
            // Limita a inclinacao em -75 graus para o bico nao girar demais
            if(Passaro[i].Angulo - Decremento > -75.0)
            {
                // Diminui o angulo (inclina para baixo)
                Passaro[i].Angulo = Passaro[i].Angulo - Decremento;
            }
        }
    }
}

// Troca o frame da animacao das asas a cada 0,1 segundo
void AtualizarFramePassaro()
{
    // Percorre todos os passaros
    for(int i=0; i<QuantidadePassaros; i++)
    {
        // Passaro morto nao anima
        if(Passaro[i].Estado != 3)
        {
            // Ja passou 0,1 s desde a ultima troca de frame?
            if(TempoDecorrido(Passaro[i].TimerFrame) >= 0.1)
            {
                // Avanca o frame: 0 -> 1 -> 2 -> 0
                Passaro[i].SpriteAtual = (Passaro[i].SpriteAtual + 1)%3;

                // Reinicia o timer para contar os proximos 0,1 s
                ReiniciarTimer(Passaro[i].TimerFrame);
            }
            // Quando esta de paraquedas...
            if(Passaro[i].Estado == 2)
            {
                // Usa sempre o frame 1 (asa parada)
                Passaro[i].SpriteAtual = 1;
            }
        }
    }
}

