#include <iostream>
#include "Constantes.h"
#include "Interface.h"
using namespace std;

//verifica se o preco esta dentro dos limites permitidos
bool PrecoValido(float preco) {
	return preco >= 0.0f && preco <= ValorMaximo;
}

//verifica se a quantidade de horas esta dentro do limite permitido
bool HorasValidas(float horas) {
	return horas >= HorasMinimas && horas <= ValorMaximo;
}

//verifica se todos os campos de uma atividade possuem valores validos
bool AtividadeValida(const Atividade* atividade) {
	return atividade->nome[0] != '\0'
		&& atividade->grupo[0] != '\0'
		&& PrecoValido(atividade->preco)
		&& HorasValidas(atividade->horas);
}

//calcula o custo por hora de uma atividade
float CustoPorHora(const Atividade* atividade) {
	float custo = 0.0f;
	if (atividade->horas >= HorasMinimas) {
		custo = atividade->preco / atividade->horas;
	}
	return custo;
}

//percorre a lista e retorna a posiçao da atividade com maior quantidade de horas
int PosicaoMaisHoras(const Lista* lista) {
	int melhor = -1;

	for (unsigned int i = 0; i < lista->quantidade; i++) {
		if (melhor == -1 || lista->itens[i].horas > lista->itens[melhor].horas)
			melhor = int(i);
	}
	return melhor;
}

//percorre a lista e retorna a posicao da atividade com o menor preço
int PosicaoMenorValor(const Lista* lista) {
	int melhor = -1;
	for (unsigned int i = 0; i < lista->quantidade; i++)
	{
		if (melhor == -1 || lista->itens[i].preco < lista->itens[melhor].preco)
			melhor = int(i);
	}
	return melhor;
}

//percorre a lista e retorna a posicao da atividade com o menor custo por hora
int PosicaoMenorCusto(const Lista* lista) {
	int melhor = -1;
	for (unsigned int i = 0; i < lista->quantidade; i++) {
		if (melhor == -1 || CustoPorHora(&lista->itens[i]) < CustoPorHora(&lista->itens[melhor]))
			melhor = int(i);
	}
	return  melhor;
}

//exibe os dados de uma atividade em uma linha, com cor e alinhamento definidos
void MostrarLinha(const char cor[], const Atividade* atividade) {
	cout << cor;
	TextoEsquerda(atividade->nome, LarguraNome);
	TextoDireita(atividade->grupo, LarguraGrupo);
	NumeroDireita(atividade->preco, LarguraPreco);
	NumeroDireita(atividade->horas, LarguraHoras);
	NumeroDireita(CustoPorHora(atividade), LarguraCusto);
	cout << Normal << endl;
}

//exibe a tabela completa de atividades
void MostrarTabela(const Lista* lista) {

	int larguraTotal = LarguraNome + LarguraGrupo + LarguraPreco + LarguraHoras + LarguraCusto;
	cout << Cabecalho;
	TextoEsquerda("Nome", LarguraNome);
	TextoDireita("Categoria", LarguraGrupo);
	TextoDireita("Preco", LarguraPreco);
	TextoDireita("Horas", LarguraHoras);
	TextoDireita("R$/hora", LarguraCusto);
	cout << Normal << endl;

	for (unsigned int i = 0; i < lista->quantidade; i++) {
		if (i % 2 == 0) {
			MostrarLinha(LinhaClara, &lista->itens[i]);
		}
		else {
			MostrarLinha(LinhaBranca, &lista->itens[i]);
		}
	}
	Separador(larguraTotal);
}

//exibe os nomes das atividades e sua numeraçao na lista
void MostrarNumerada(const Lista* lista){
	for (unsigned int i = 0; i < lista->quantidade; i++)
		cout << Amarelo << (i + 1) << ". " << Normal << lista->itens[i].nome << endl;
	Separador(30);
}

//exibe individualmente os dados de uma atividade
void MostrarDados(const Atividade* atividade) {
	cout << atividade->nome << endl;
	cout << atividade->grupo << endl;
	cout << atividade->preco << endl;
	cout << atividade->horas << endl;
}

//exibe os dados de uma atividade em destaque
void MostrarDestaque(const Atividade* atividade, bool comCusto) {
	cout << LinhaClara << ' ' << atividade->nome << "  " << atividade->grupo << "   R$" << atividade->preco << "  " << atividade->horas << " horas";
	if (comCusto) {
		cout << "   " << CustoPorHora(atividade) << "R$/hora";
	}
	cout << ' ' << Normal << endl;
}
