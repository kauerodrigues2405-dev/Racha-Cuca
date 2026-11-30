#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "tabuleiro.h"
#include "imagens.h"
#include "Funcoes.h"
#include "solucao.h"

using namespace std;
int totalTestes = 0, falhas = 0;

void verificar(bool ok, const string &nome) {
    ++totalTestes;
    if (ok)
        cout << "[OK] " << nome << '\n';
    else {
        cout << "[FALHA] " << nome << '\n';
        ++falhas;
    }
}

// Imagem sintetica com tamanho escolhido.
Imagem *imagemDeTeste(int larg, int alt) {
    Imagem *img = criarImagem(larg, alt);
    for (int y = 0; y < alt; y++) {
        for (int x = 0; x < larg; x++) {
            int i = indicePixel(img, x, y);
            img->pixels[i] = (unsigned char) (x * 255 / larg);
            img->pixels[i + 1] = (unsigned char) (y * 255 / alt);
            img->pixels[i + 2] = (unsigned char) ((x + y) % 256);
        }
    }
    return img;
}


/*Aplica a solucao verificando cada movimento. Retorna true se
 todos foram validos e o tabuleiro terminou resolvido.*/
bool aplicarSolucao(Tabuleiro *t, Pilha *sol, int &qtd) {
    qtd = 0;
    while (!pilhaVazia(sol)) {
        int d = topo(sol);
        desempilhar(sol);
        if (!moverVazio(t, d)) return false; // moverVazio recusa movimento invalido
        if (!verificarPecas(t)) return false;
        qtd++;
    }
    return resolvido(t);
}


void testeEstadoInicial() {
    cout << endl << "1) Estado resolvido para N = 2..6" << endl;
    for (int N = MIN_N; N <= MAX_N; N++) {
        Tabuleiro t;
        iniciarResolvido(&t, N);
        verificar(resolvido(&t) && verificarPecas(&t) && t.vazio == N * N - 1,
                  "N=" + to_string(N) + ": pecas 1.." + to_string(N * N - 1) +
                  " uma vez, vazio no canto inferior direito");
    }
}

void testeMovimentos() {
    cout << "2) Validade dos movimentos (tabuleiro 3x3)" << endl;
    Tabuleiro t;
    iniciarResolvido(&t, 3);

    // Exemplo do enunciado: so as pecas acima e a esquerda podem ir para o vazio
    verificar(movimentoValido(&t, 5), "canto: peca de cima (pos 5) pode mover");
    verificar(movimentoValido(&t, 7), "canto: peca da esquerda (pos 7) pode mover");
    verificar(!movimentoValido(&t, 4), "diagonal (pos 4) NAO pode mover");
    verificar(!movimentoValido(&t, 2), "salto de 2 casas (pos 2) NAO pode mover");
    verificar(!movimentoValido(&t, 9), "fora do tabuleiro (pos 9) NAO pode");
    verificar(!movimentoValido(&t, -1), "posicao negativa NAO pode");
    verificar(!movimentoValido(&t, 8), "trocar com ele mesmo NAO pode");

    int viz[4];
    verificar(vizinhosDoVazio(&t, viz) == 2, "canto tem 2 vizinhos");

    // vazio na borda esquerda: pos 2 e numericamente vizinha, mas e outra linha
    moverVazio(&t, 5);
    moverVazio(&t, 4);
    moverVazio(&t, 3);
    verificar(t.vazio == 3, "vazio levado ate a borda esquerda (pos 3)");
    verificar(!movimentoValido(&t, 2), "borda: pos 2 (fim da linha de cima) NAO e vizinha - nao atravessa a borda");
    verificar(vizinhosDoVazio(&t, viz) == 3, "borda tem 3 vizinhos");

    moverVazio(&t, 4);
    verificar(vizinhosDoVazio(&t, viz) == 4, "centro tem 4 vizinhos");
    verificar(verificarPecas(&t), "depois dos movimentos cada peca continua aparecendo uma vez");

    Tabuleiro antes = t;
    bool mudou = moverVazio(&t, 0);
    bool igual = true;
    for (int i = 0; i < 9; i++) if (t.pecas[i] != antes.pecas[i]) igual = false;
    verificar(!mudou && igual, "movimento invalido e recusado e o tabuleiro nao muda");
}



void testeResolucao(int N, int movimentos, int semente) {
    srand(semente);
    Tabuleiro t;
    iniciarResolvido(&t, N);
    Pilha *hist = inicializarPilha();
    embaralhar(&t, movimentos, hist);
    while (resolvido(&t)) embaralhar(&t, 1, hist);

    string nome = "N=" + to_string(N) + " (" + to_string(movimentos) + " mov., semente " + to_string(semente) + ")";
    verificar(verificarPecas(&t), nome + ": embaralhado tem cada peca uma vez e um vazio");

    Pilha *sol = inicializarPilha();
    string estrategia;
    if (N <= MAX_N_BFS) {
        long long vis;
        verificar(resolverBFS(&t, sol, vis), nome + ": BFS encontrou solucao");
        estrategia = "BFS";
    } else {
        resolverDesfazendo(hist, sol);
        estrategia = "pilha";
    }
    int tamSol = tamanhoPilha(sol);
    int qtd;
    verificar(aplicarSolucao(&t, sol, qtd), nome + ": " + estrategia + " com " + to_string(tamSol) +
                                            " movimentos, todos validos, termina resolvido");
    if (N <= MAX_N_BFS) {
        verificar(tamSol <= tamanhoPilha(hist), nome + ": BFS nao e maior que o embaralhamento");
    }
    delete hist;
    delete sol;
}


void testeBFSOtima() {
    cout << endl << "4) BFS encontra o menor caminho" << endl;
    Tabuleiro t;
    iniciarResolvido(&t, 3);
    moverVazio(&t, 5); // 1 movimento de distancia
    Pilha *sol = inicializarPilha();
    long long vis;
    resolverBFS(&t, sol, vis);
    verificar(tamanhoPilha(sol) == 1, "estado a 1 movimento -> solucao com 1 movimento");
    delete sol;

    iniciarResolvido(&t, 3);
    moverVazio(&t, 5);
    moverVazio(&t, 2);
    moverVazio(&t, 1); // 3 movimentos
    sol = inicializarPilha();
    resolverBFS(&t, sol, vis);
    verificar(tamanhoPilha(sol) == 3, "estado a 3 movimentos -> solucao com 3 movimentos");
    delete sol;
}

void testeImagem() {
    cout << endl << "5) Imagem: divisao e reconstrucao" << endl;
    int dims[3][2] = {{301, 257}, {100, 100}, {7, 5}};
    for (int d = 0; d < 3; d++) {
        int W = dims[d][0], H = dims[d][1];
        Imagem *img = imagemDeTeste(W, H);
        for (int N = 2; N <= 4; N++) {
            if (W < N || H < N) continue;
            string nome = to_string(W) + "x" + to_string(H) + ", N=" + to_string(N);

            Tabuleiro t;
            iniciarResolvido(&t, N);
            Imagem *m = montarImagemTabuleiro(img, &t);
            verificar(m->largura == (W / N) * N && m->altura == (H / N) * N,
                      nome + ": imagem montada tem " + to_string(m->largura) + "x" + to_string(m->altura));
            liberarImagem(m);
            verificar(imagemReconstruida(img, &t), nome + ": estado resolvido reproduz a imagem original");

            srand(42 + N);
            Pilha *hist = inicializarPilha();
            embaralhar(&t, 30, hist);
            while (resolvido(&t)) embaralhar(&t, 1, hist);
            verificar(!imagemReconstruida(img, &t), nome + ": embaralhado NAO e igual a imagem original");

            Pilha *sol = inicializarPilha();
            resolverDesfazendo(hist, sol);
            int qtd;
            aplicarSolucao(&t, sol, qtd);
            verificar(imagemReconstruida(img, &t), nome + ": apos a solucao a imagem e reconstruida");
            delete hist;
            delete sol;
        }
        liberarImagem(img);
    }

    // Salvar e carregar de volta deve dar a mesma imagem
    Imagem *img = imagemDeTeste(31, 17);
    salvarPPM("teste_tmp.ppm", img);
    string erro;
    Imagem *lida = carregarPPM("teste_tmp.ppm", erro);
    bool igual = lida != NULL && lida->largura == 31 && lida->altura == 17;
    for (int i = 0; igual && i < 31 * 17 * 3; i++) if (lida->pixels[i] != img->pixels[i]) igual = false;
    verificar(igual, "salvar e carregar PPM preserva todos os pixels");
    liberarImagem(img);
    liberarImagem(lida);
    remove("teste_tmp.ppm");
}

void testeEntradasInvalidas() {
    cout << endl << "6) Entradas invalidas" << endl;
    string erro;
    Imagem *img = carregarPPM("arquivo_que_nao_existe.ppm", erro);
    verificar(img == NULL, "arquivo inexistente e recusado (" + erro + ")");

    // arquivo que existe mas nao e PPM
    {
        ofstream f("nao_e_imagem.ppm");
        f << "isto nao e uma imagem";
    }
    img = carregarPPM("nao_e_imagem.ppm", erro);
    verificar(img == NULL, "arquivo que nao e PPM e recusado (" + erro + ")");
    remove("nao_e_imagem.ppm");

    // PPM cortado no meio
    {
        ofstream f("cortado.ppm", ios::binary);
        f << "P6\n10 10\n255\n" << "abc";
    }
    img = carregarPPM("cortado.ppm", erro);
    verificar(img == NULL, "PPM incompleto e recusado (" + erro + ")");
    remove("cortado.ppm");

    verificar(!nValido(1), "N = 1 e recusado");
    verificar(!nValido(0), "N = 0 e recusado");
    verificar(!nValido(-3), "N = -3 e recusado");
    verificar(!nValido(7), "N = 7 e recusado (acima do limite)");
    for (int N = 2; N <= 6; N++) verificar(nValido(N), "N = " + to_string(N) + " e aceito");

    int v;
    verificar(!textoParaInteiro("abc", v), "texto 'abc' nao e aceito como numero");
    verificar(!textoParaInteiro("3x", v), "texto '3x' nao e aceito como numero");
    verificar(!textoParaInteiro("", v), "texto vazio nao e aceito como numero");
    verificar(textoParaInteiro("4", v) && v == 4, "texto '4' vira o numero 4");
}

int main() {
    cout << "===== TESTES DO RACHA CUCA =====" << endl;
    testeEstadoInicial();
    testeMovimentos();

    cout << endl << "3) Embaralhar e resolver" << endl;
    testeResolucao(2, 10, 1);
    testeResolucao(3, 20, 2);
    testeResolucao(3, 200, 3);
    testeResolucao(4, 80, 4);
    testeResolucao(5, 125, 5);
    testeResolucao(6, 180, 6);

    testeBFSOtima();
    testeImagem();
    testeEntradasInvalidas();

    cout << endl << "================================" << endl;
    cout << "Testes: " << totalTestes << " | Falhas: " << falhas << endl;
    return falhas == 0 ? 0 : 1;
}