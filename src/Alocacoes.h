// ============================================================
//  Alocacoes.h
//  Cria os passaros: sprites, timer de animacao, rede neural e posicao inicial.
// ============================================================


// Cria UM passaro novo (sprites, timer e cerebro) e o adiciona ao array global
void AlocarPassaro()
{
    // static: guarda o valor entre chamadas; serve para alternar a cor de cada passaro
    static int ControladorCor = 0;

    // Percorre os 3 frames de animacao do passaro
    for(int i=0; i<QTD_SPRITES_BIRDS; i++)
    {
        // Guarda no passaro o sprite do frame i usando a cor atual do ControladorCor
        Passaro[QuantidadePassaros].sprite[i] = getPassaroSprite(i, ControladorCor);
    }

    // Cria o timer que controla a troca de frames da animacao
    Passaro[QuantidadePassaros].TimerFrame       = CriarTimer();

    // cerebro novo, com pesos aleatorios (ja e o genoma inicial)
    Passaro[QuantidadePassaros].Cerebro = ia_criarCerebro();

    // Coloca o passaro na posicao inicial (0,0); a posicao real e sorteada em InicializarNovaPartida
    InicializarPassaro(QuantidadePassaros, 0, 0);

    // Avanca para a proxima cor; o % faz voltar para 0 depois da ultima cor
    ControladorCor = (ControladorCor+1)%QTD_COR_BIRDS;
    // Incrementa o contador de passaros ja alocados
    QuantidadePassaros = QuantidadePassaros + 1;
}

// Aloca a populacao inteira, um passaro por vez
void AlocarPassaros()
{
    // Repete POPULACAO_TAMANHO vezes
    for(int i=0; i<POPULACAO_TAMANHO; i++)
    {
        // Cria o passaro de indice atual
        AlocarPassaro();
    }
}
