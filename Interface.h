#include "Lista.h"

//funçoes responsaveis pela formataçao e exibiçao de textos, numeros, titulos e mensagens no terminal
void Espacos(int quantidade);
int LarguraTexto(const char texto[]);
void TextoEsquerda(const char texto[], int largura);
void TextoDireita(const char texto[], int largura);
int LarguraNumero(float valor);
void NumeroDireita(float valor, int largura);
void Separador(int tamanho);
void Titulo(const char texto[]);
void MostrarAjuda();

//funçoes responsaveis pela leitura, entrada e tratamento de dados fornecido pelo usuario
void DescartarLinha();
void LerLinha(char destino[], int tamanho);
void LerTexto(const char rotulo[], char destino[]);
float LerNumero(const char rotulo[], bool ePreco);
Atividade LerAtividade();
int LerItem(const Lista* lista);
char LerOpcao();
void CopiarTexto(char destino[], const char origem[]);
bool eNumero(const char texto[]);

//funçoes responsaveis pela validaçao, calculo e apresentacao das atividades armazenadas na lista
bool PrecoValido(float preco);
bool HorasValidas(float horas);
bool AtividadeValida(const Atividade* atividade);
float CustoPorHora(const Atividade* atividade);
int PosicaoMaisHoras(const Lista* lista);
int PosicaoMenorValor(const Lista* lista);
int PosicaoMenorCusto(const Lista* lista);
void MostrarLinha(const char cor[], const Atividade* atividade);
void MostrarTabela(const Lista* lista);
void MostrarNumerada(const Lista* lista);
void MostrarDados(const Atividade* atividade);
void MostrarDestaque(const Atividade* atividade, bool comCusto);
