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
