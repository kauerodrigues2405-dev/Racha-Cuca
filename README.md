Projeto Racha Cuca – SIN 216
Aluno: Kaue Rodrigues da Silva – Matrícula 9939

Simulador do quebra-cabeça deslizante Racha Cuca em C++. O programa lê uma imagem, divide em N × N peças, retira a peça do canto inferior direito, embaralha e mostra a solução passo a passo (no terminal e em imagens).

Requisitos
Compilador g++ com suporte a C++17 (Linux, ou Windows com MinGW).
Nenhuma biblioteca externa.
Compilação
Todos os comandos são executados dentro da pasta codigo:

cd codigo
g++ -std=c++17 -O2 main.cpp -o racha_cuca
g++ -std=c++17 -O2 testes.cpp -o testes
Execução
./racha_cuca
O programa pergunta:

caminho da imagem (.ppm);
N (de 2 a 6);
número de movimentos de embaralhamento (Enter = N·N·5);
semente aleatória (Enter ou 0 = relógio; a mesma semente repete a partida);
se deve salvar a imagem de cada passo;
se deve pausar a cada passo.
As imagens são salvas na pasta saida/:

estado_final.ppm: imagem resolvida (sem a peça retirada);
estado_embaralhado.ppm: configuração inicial;
passo_0000.ppm, passo_0001.ppm, ...: cada etapa da solução.
Exemplo de execução sem digitar (imagem de teste, N = 3, semente 7):

printf 'imagem_teste.ppm\n3\n\n7\ns\nn\n' | ./racha_cuca
Testes automáticos:

./testes
Imagem
O programa lê imagens PPM (P6 ou P3, valor máximo 255), um formato sem compressão que pode ser lido sem bibliotecas.

codigo/imagem_teste.ppm (301 × 257 pixels, não é múltipla de 2, 3, 4, 5 nem 6) está incluída.
Para usar outra imagem (ex.: Lena), converta para PPM:
ImageMagick: convert lena.png lena.ppm
GIMP: Arquivo → Exportar como → lena.ppm → formato "Raw".
Arquivos .ppm podem ser abertos no GIMP, no visualizador de imagens do Linux ou convertidos de volta com convert saida/passo_0001.ppm passo1.png.

Arquivos
Arquivo	Conteúdo
estruturas.h	Fila estática circular e pilha estática
tabuleiro.h	Representação do tabuleiro, movimentos, embaralhamento e validações
imagem.h	Leitura/escrita de PPM, divisão da imagem e montagem do tabuleiro
solucao.h	Estratégias de solução (BFS e desfazer pela pilha)
main.cpp	Programa principal (interface no terminal)
testes.cpp	Testes automáticos
Limites
N de 2 a 6 (MAX_N em tabuleiro.h).
N = 2 e 3: solução ótima por busca em largura (no máximo 181.440 estados).
N ≥ 4: solução desfazendo o embaralhamento (válida, mas não necessariamente a menor), porque o número de estados ((N²)!/2) é grande demais para a BFS.
A imagem precisa ter pelo menos N pixels de largura e de altura. Se as dimensões não forem múltiplas de N, as sobras (até N − 1 pixels à direita e embaixo) são descartadas.