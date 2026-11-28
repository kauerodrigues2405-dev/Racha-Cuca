#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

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


#endif
