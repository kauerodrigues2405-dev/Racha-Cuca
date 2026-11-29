#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include "tabuleiro.h"

using namespace std;

#define PASTA_SAIDA "saida"

// Le uma linha. Se a entrada acabou
string lerLinha(const string &pergunta){
    cout << pergunta;
    string linha;
    if (!getline(cin, linha)){
        cout << endl << "Entrada encerrada. Saindo." << endl;
        exit(1);
    }
}

// Le um inteiro entre minimo e maximo, repetindo ate ser valido.
// Se a linha vier vazia, usa o valor padrao.
int lerInteiro(const string &pergunta, int minimo, int maximo, int padrao){
    while (true){
        string s = lerLinha(pergunta);
        if (s.empty()) return padrao;
        int v;
        if (!textoParaInteiro(s, v)){
            cout << "  Entrada invalida: '" << s << "' nao e um numero inteiro." << endl;
        } else if (v < minimo || v > maximo){
            cout << "  Valor fora do intervalo aceito [" << minimo << ", " << maximo << "]." << endl;
        } else {
            return v;
        }
    }
}

string nomePasso(int k){
    string num = to_string(k);
    while (num.size() < 4) num = "0" + num;
    return string(PASTA_SAIDA) + "/passo_" + num + ".ppm";
}

void salvarEstado(Imagem *orig, Tabuleiro *t, const string &caminho){
    Imagem *img = montarImagemTabuleiro(orig, t);
    if (!salvarPPM(caminho, img)){
        cout << "  Aviso: nao foi possivel salvar " << caminho << endl;
    }
    liberarImagem(img);
}

int main(){
    cout << "==============================================" << endl;
    cout << "        RACHA CUCA - quebra-cabeca deslizante " << endl;
    cout << "==============================================" << endl;
    cout << "Formato de imagem aceito: PPM (P6 ou P3)." << endl;
    cout << "Valores de N aceitos: " << MIN_N << " a " << MAX_N << "." << endl << endl;

    //Carregar imagem
    Imagem *original = NULL;
    while (original == NULL){
        string caminho = lerLinha("Caminho da imagem (.ppm): ");
        string erro;
        original = carregarPPM(caminho, erro);
        if (original == NULL) cout << "  Erro: " << erro << endl;
    }
    cout << "  Imagem carregada: " << original->largura << " x " << original->altura << " pixels." << endl;

    // Ler N
    int N;
    while (true){
        N = lerInteiro("Tamanho N do tabuleiro (2 a 6): ", -1000000, 1000000, -1);
        if (!nValido(N)){
            cout << "  N invalido. O programa aceita N de " << MIN_N << " a " << MAX_N << "." << endl;
        } else if (original->largura < N || original->altura < N){
            cout << "  A imagem e pequena demais para N = " << N << "." << endl;
        } else break;
    }
    int pw = original->largura / N, ph = original->altura / N;
    cout << "  Cada peca tera " << pw << " x " << ph << " pixels." << endl;
    if (original->largura % N != 0 || original->altura % N != 0){
        cout << "  A imagem nao e multipla de N: foram descartados "
             << original->largura % N << " pixel(s) a direita e "
             << original->altura % N << " pixel(s) embaixo." << endl;
    }

    //Parametros do embaralhamento
    int padraoMov = N*N*5;
    int qtdMov = lerInteiro("Movimentos de embaralhamento [Enter = " + to_string(padraoMov) + "]: ",
                            1, MAX_PILHA, padraoMov);
    int semente = lerInteiro("Semente aleatoria (0 = usar o relogio) [Enter = 0]: ", 0, 2000000000, 0);
    if (semente == 0) semente = (int)time(NULL);
    srand(semente);
    cout << "  Semente usada: " << semente << " (use a mesma para repetir a partida)." << endl;

    string resp = lerLinha("Salvar imagem de cada passo em '" + string(PASTA_SAIDA) + "/'? (s/n) [Enter = s]: ");
    bool salvarPassos = !(resp == "n" || resp == "N");
    resp = lerLinha("Pausar a cada passo (Enter para avancar)? (s/n) [Enter = n]: ");
    bool pausar = (resp == "s" || resp == "S");

    filesystem::create_directories(PASTA_SAIDA);

    // Cria tabuleiro resolvido
    Tabuleiro tab;
    iniciarResolvido(&tab, N);
    salvarEstado(original, &tab, string(PASTA_SAIDA) + "/estado_final.ppm");

    //Embaralhar
    Pilha *historico = inicializarPilha();
    embaralhar(&tab, qtdMov, historico);
    while (resolvido(&tab)){
        embaralhar(&tab, 1, historico);
    }
    if (!verificarPecas(&tab)){
        cout << "ERRO interno: tabuleiro embaralhado inconsistente." << endl;
        return 1;
    }

    cout << endl << "Tabuleiro embaralhado:" << endl;
    imprimirTabuleiro(&tab);
    salvarEstado(original, &tab, string(PASTA_SAIDA) + "/estado_embaralhado.ppm");
    if (salvarPassos) salvarEstado(original, &tab, nomePasso(0));

    //Encontrar solucao
    Pilha *solucao = inicializarPilha();
    if (N <= MAX_N_BFS){
        cout << endl << "Estrategia: busca em largura (BFS) - menor numero de movimentos." << endl;
        long long visitados = 0;
        clock_t ini = clock();
        if (!resolverBFS(&tab, solucao, visitados)){
            cout << "ERRO: a BFS nao encontrou solucao." << endl;
            return 1;
        }
        double ms = 1000.0 * (clock() - ini) / CLOCKS_PER_SEC;
        cout << "  Estados visitados: " << visitados << " | tempo: " << ms << " ms" << endl;
    } else {
        cout << endl << "Estrategia: desfazer o embaralhamento usando a pilha de historico." << endl;
        resolverDesfazendo(historico, solucao);
    }
    int totalPassos = tamanhoPilha(solucao);
    cout << "  Solucao com " << totalPassos << " movimento(s)." << endl;

    //Mostrar passo a passo
    int passo = 0;
    while (!pilhaVazia(solucao)){
        int destino = topo(solucao);
        desempilhar(solucao);
        passo++;

        // confere a validade antes de aplicar
        if (!movimentoValido(&tab, destino)){
            cout << "ERRO: movimento invalido no passo " << passo << "." << endl;
            return 1;
        }
        string desc = descreverMovimento(&tab, destino);
        moverVazio(&tab, destino);

        cout << endl << "Passo " << passo << "/" << totalPassos << ": " << desc << endl;
        imprimirTabuleiro(&tab);
        if (salvarPassos) salvarEstado(original, &tab, nomePasso(passo));
        if (pausar && passo < totalPassos) lerLinha("[Enter] ");
    }

    //Conferencia
    cout << "Tabuleiro resolvido?" << (resolvido(&tab) ? "SIM" : "NAO") << endl;
    cout << "Cada peca aparece uma vez?" << (verificarPecas(&tab) ? "SIM" : "NAO") << endl;
    cout << "Imagem reconstruida?" << (imagemReconstruida(original, &tab) ? "SIM" : "NAO") << endl;
    cout << "Imagens salvas na pasta" << PASTA_SAIDA << "/'." << endl;

    delete historico;
    delete solucao;
    liberarImagem(original);
    return 0;
}