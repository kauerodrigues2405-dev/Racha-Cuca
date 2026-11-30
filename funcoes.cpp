#ifndef TABULEIRO_H
#define TABULEIRO_H

struct fila {
    int inicio, fim;
    int long long dado;
};

#define MAX_F 275000;

// Funcoes da fila disponibilizados pelo Professor

// Criacao da fila
fila *F inicializa_fila() {
    fila *f = new fila;
    if ( f == NULL) {
        cout << "Erro ao inicializar a fila";
        return 0;
    }
f->inicio = f->fim - MAX_F - 1;
}

// Verifica se a fila esta vazia
bool vazia(fila *f){
    if (f->inicio == f->fim)
        return true;
    return false;
}


// Verifica se a fila esta cheia
bool cheia(fila *f){
    if (f->inicio == (f->fim+1)%MAX)
        return true;
    return false;
}


// Insere o elemento na fila
void enfileirar(fila *f, int elem){
    if (!cheia(f)){
        f->fim = (f->fim+1)%MAX;
        f->dados[f->fim] = elem;
    }

//Remove o elemento da fila
bool desifileirarfila(fila *f) {
    if (filaVazia()) return false;

    f->inicio = (f->fim +1) % MAX_F;
}


    // Criacao de pilha

    struct Pilha {
        int topo;
        int dados[MAX_PILHA];
    };

    // Funcoes da fila disponibilizados pelo Professor
    // Inicializa a pilha
    Pilha* inicializarPilha(){
        Pilha *p = new Pilha;
        if (p != NULL){
            p->topo = 0;
        }
        return p;
    }

    //Verifica se a pilha esta vazia
    bool pilhaVazia(Pilha *p){
        return p->topo == 0;
    }

    //Verifica se a pilha esta cheia
    bool pilhaCheia(Pilha *p){
        return p->topo == MAX_PILHA;
    }

    // Adiciona mais elementos na pilha
    bool empilhar(Pilha *p, int elem){
        if (pilhaCheia(p)) return false;
        p->dados[p->topo] = elem;
        p->topo++;
        return true;
    }

    // Imprime o elemento do topo da pilha
    int topo(Pilha *p){
        return p->dados[p->topo-1];
    }

    // Remove os elementos da pilha
    void desempilhar(Pilha *p){
        if (!pilhaVazia(p)){
            p->topo--;
        }
    }

    //Mostra o tamanho da pilha
    int tamanhoPilha(Pilha *p){
        return p->topo;
    }

#ifndef IMAGEM_H
#define IMAGEM_H

#include <fstream>
#include <string>
#include <cctype>
#include "tabuleiro.h"

    using namespace std;

    struct Imagem {
        int largura, altura;
        unsigned char *pixels;   // largura*altura*3 bytes (R, G, B)
    };

    Imagem* criarImagem(int largura, int altura){
        Imagem *img = new Imagem;
        img->largura = largura;
        img->altura = altura;
        img->pixels = new unsigned char[largura * altura * 3];
        return img;
    }

    void liberarImagem(Imagem *img){
        if (img != NULL){
            delete[] img->pixels;
            delete img;
        }
    }

    // Indice do primeiro byte (R) do pixel (x, y)
    int indicePixel(Imagem *img, int x, int y){
        return (y * img->largura + x) * 3;
    }




#endif

