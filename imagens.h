#ifndef IMAGEM_H
#define IMAGEM_H

#include <fstream>
#include <string>
#include <cctype>
#include "tabuleiro.h"
#include "Funcoes.h"

using namespace std;

struct Imagem {
    int largura, altura;
    unsigned char *pixels;
};

Imagem* criarImagem(int largura, int altura) {
    Imagem *img = new Imagem;
    img->largura = largura;
    img->altura = altura;
    img->pixels = new unsigned char[largura * altura * 3];
    return img;
}

void liberarImagem(Imagem *img) {
    if (img != NULL) {
        delete[] img->pixels;
        delete img;
    }
}

// Indice do primeiro byte (R) do pixel (x, y)
int indicePixel(const Imagem *img, int x, int y) {
    return (y * img->largura + x) * 3;
}

// Le a proxima "palavra" do cabecalho, pulando espacos e comentarios (#).
bool lerToken(ifstream &arq, string &token) {
    token = "";
    char c;
    while (arq.get(c)) {
        if (c == '#') {
            while (arq.get(c) && c != '\n');
        } else if (!isspace((unsigned char)c)) {
            token += c;
            break;
        }
    }
    if (token.empty()) return false;

    while (arq.get(c)) {
        if (isspace((unsigned char)c)) break;
        token += c;
    }
    return true;
}

// Carrega a imagem
Imagem* carregarPPM(const string &caminho, string &erro) {
    ifstream arq(caminho.c_str(), ios::binary);
    if (!arq.is_open()) {
        erro = "arquivo '" + caminho + "' nao encontrado ou sem permissao de leitura.";
        return NULL;
    }

    string tipo, sLarg, sAlt, sMax;
    if (!lerToken(arq, tipo) || (tipo != "P6" && tipo != "P3")) {
        erro = "o arquivo nao e uma imagem PPM (esperado P6 ou P3).";
        return NULL;
    }
    int larg, alt, maxv;
    if (!lerToken(arq, sLarg) || !lerToken(arq, sAlt) || !lerToken(arq, sMax) ||
        !textoParaInteiro(sLarg, larg) || !textoParaInteiro(sAlt, alt) ||
        !textoParaInteiro(sMax, maxv)) {
        erro = "cabecalho PPM invalido.";
        return NULL;
    }
    if (larg <= 0 || alt <= 0 || maxv != 255) {
        erro = "dimensoes invalidas ou valor maximo diferente de 255.";
        return NULL;
    }

    Imagem *img = criarImagem(larg, alt);
    int totalBytes = larg * alt * 3;

    if (tipo == "P6") {
        arq.read((char*)img->pixels, totalBytes);
        if (arq.gcount() != totalBytes) {
            erro = "arquivo PPM incompleto.";
            liberarImagem(img);
            return NULL;
        }
    } else {
        for (int i = 0; i < totalBytes; i++) {
            string s;
            int v;
            if (!lerToken(arq, s) || !textoParaInteiro(s, v) || v < 0 || v > 255) {
                erro = "arquivo PPM (P3) incompleto ou com valor invalido.";
                liberarImagem(img);
                return NULL;
            }
            img->pixels[i] = (unsigned char)v;
        }
    }
    return img;
}

bool salvarPPM(const string &caminho, const Imagem *img) {
    ofstream arq(caminho.c_str(), ios::binary);
    if (!arq.is_open()) return false;
    arq << "P6\n" << img->largura << " " << img->altura << "\n255\n";
    arq.write((const char*)img->pixels, img->largura * img->altura * 3);
    return arq.good();
}

// Imagem original recortada para multiplo de N (o "gabarito").
Imagem* recortarParaMultiplo(const Imagem *orig, int N) {
    int pw = orig->largura / N, ph = orig->altura / N;
    Imagem *r = criarImagem(pw * N, ph * N);
    for (int y = 0; y < r->altura; y++) {
        for (int x = 0; x < r->largura; x++) {
            int d = indicePixel(r, x, y), o = indicePixel(orig, x, y);
            r->pixels[d] = orig->pixels[o];
            r->pixels[d + 1] = orig->pixels[o + 1];
            r->pixels[d + 2] = orig->pixels[o + 2];
        }
    }
    return r;
}

// Desenha a imagem correspondente ao estado atual do tabuleiro.
// O espaco vazio e pintado de cinza claro.
Imagem* montarImagemTabuleiro(const Imagem *orig, const Tabuleiro *t) {
    int N = t->n;
    int pw = orig->largura / N, ph = orig->altura / N;
    Imagem *saida = criarImagem(pw * N, ph * N);

    for (int pos = 0; pos < N * N; pos++) {
        int linDest = pos / N, colDest = pos % N;
        int peca = t->pecas[pos];

        for (int y = 0; y < ph; y++) {
            for (int x = 0; x < pw; x++) {
                int d = indicePixel(saida, colDest * pw + x, linDest * ph + y);
                if (peca == VAZIO) {
                    saida->pixels[d] = saida->pixels[d + 1] = saida->pixels[d + 2] = 200;
                } else {
                    int linOrig = (peca - 1) / N, colOrig = (peca - 1) % N;
                    int o = indicePixel(orig, colOrig * pw + x, linOrig * ph + y);
                    saida->pixels[d]     = orig->pixels[o];
                    saida->pixels[d + 1] = orig->pixels[o + 1];
                    saida->pixels[d + 2] = orig->pixels[o + 2];
                }
            }
        }
    }
    return saida;
}

// Conferir a reconstrucao da imagem
bool imagemReconstruida(const Imagem *orig, const Tabuleiro *t) {
    int N = t->n;
    int pw = orig->largura / N, ph = orig->altura / N;
    Imagem *montada = montarImagemTabuleiro(orig, t);
    Imagem *gabarito = recortarParaMultiplo(orig, N);
    bool igual = true;
    for (int y = 0; y < gabarito->altura && igual; y++) {
        for (int x = 0; x < gabarito->largura; x++) {
            if (x >= (N - 1) * pw && y >= (N - 1) * ph) continue; // bloco retirado
            int i = indicePixel(gabarito, x, y);
            if (montada->pixels[i] != gabarito->pixels[i] ||
                montada->pixels[i + 1] != gabarito->pixels[i + 1] ||
                montada->pixels[i + 2] != gabarito->pixels[i + 2]) {
                igual = false;
                break;
            }
        }
    }
    liberarImagem(montada);
    liberarImagem(gabarito);
    return igual;
}

#endif