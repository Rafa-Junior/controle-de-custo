#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include "Constantes.h"
#include "Interface.h"
using namespace std;

//imprime a quantidade de espaços informada
void Espacos(int quantidade) {
	for (int i = 0; i < quantidade; i++) {
		cout << ' ';
	}
}

//calcula a largura do texto desconsiderando bytes que nao sao continuaçao de caracteres utf-8
int LarguraTexto(const char texto[]) {
	int largura = 0;
	for (int i = 0; texto[i] != '\0'; i++) {
		if ((texto[i] & 0xC0) != 0x80) {
			largura++;
		}
	}
	return largura;
}

//exibe um texto alinhado a esquerda
void TextoEsquerda(const char texto[], int largura) {
	cout << texto;
	Espacos(largura - LarguraTexto(texto));
}

//exibe um texto alinhado a direita
void TextoDireita(const char texto[], int largura) {
	Espacos(largura - LarguraTexto(texto));
	cout << texto;
}

//calcula a quantidade de caracteres necessaria pra representar um numero com duas casas decimais
int LarguraNumero(float valor) {
	int digitos = 1;
	float limite = 10.0f;
	while (valor + 0.005f >= limite && digitos < 20)
	{
		digitos++;
		limite = limite * 10.0f;
	}
	return digitos + 3;
}

//exibe um numero alinhado a direita, considerando sua largura
void NumeroDireita(float valor, int largura) {
	Espacos(largura - LarguraNumero(valor));
	cout << valor;
}

//exibe uma linha horizontal utilizando a cor amarela
void Separador(int tamanho) {
	cout << Amarelo;
	for (int i = 0; i < tamanho; i++)
		cout << '-';
	cout << Normal << endl;
}

//exibe um titulo destacado e um separador com o mesmo comprimento do texto
void Titulo(const char texto[]) {
	cout << Amarelo << texto << Normal << endl;
	Separador(LarguraTexto(texto));
}

//apresenta as instruçoes de uso, os argumentos e as opcoes disponiveis no programa
void MostrarAjuda() {
	cout << Amarelo << "Uso: " << Branco << "JoyCost [OPCAO] | <NOME> <GRUPO> <VALOR> <HORAS>" << Normal << endl << endl;
	cout << "Calcula o custo por hora do seu entretenimento (jogos, filmes, eventos, etc)." << endl << endl;
	Separador(72);
	cout << endl;
	cout << Amarelo << "Argumentos:" << Normal << endl << endl;
	cout << "  NOME     Nome da atividade (ex : O Gatola da Cartola)" << endl;
	cout << "  GRUPO    Categoria da atividade (ex : Cinema)" << endl;
	cout << "  VALOR    Valor total pago em reais (ex : 35.00)" << endl;
	cout << "  HORAS    Total de horas aproveitadas (ex : 2.5)" << endl << endl;
	Separador(72);
	cout << endl;

	cout << Amarelo << "Opcoes:" << Normal << endl << endl;
	cout << "  -i, --interativo   Entra em modo interativo" << endl;
	cout << "  -h, --horas        Mostra a entrada com mais horas" << endl;
	cout << "  -v, --valor        Mostra a entrada de menor valor em reais" << endl;
	cout << "  -c, --custo        Mostra a entrada de menor custo por hora" << endl;
	cout << "  -l, --lista        Mostra todo o historico salvo" << endl;
	cout << "  -a, --ajuda        Exibe esta mensagem de ajuda e sai" << endl;
}

//descarta os caracteres restantes da linha de entrada ate encontrar o \n
void DescartarLinha() {
	char ch = cin.get();
	while (ch != '\n' && cin.good())
		ch = cin.get();
}

//le uma linha de texto e trata possiveis falhas causadas pelo limite do tamanho do destino
void LerLinha(char destino[], int tamanho) {
	cin.getline(destino, tamanho);
	if (cin.fail() && !cin.eof())
	{
		cin.clear();
		DescartarLinha();
	}
}

//copia um texto para outro vetor , respeitando o tamanho maximo definido pelos textos
void CopiarTexto(char destino[], const char origem[]) {
	int i = 0;
	while (origem[i] != '\0' && i < TamTexto - 1) {
		destino[i] = origem[i];
		i++;
	}
	while (i < TamTexto) {
		destino[i] = '\0';
		i++;
	}
}

//solicita um texto ao usuario, repetindo a leitura enquanto a entrada estiver vazia
void LerTexto(const char rotulo[], char destino[]) {
	char linha[TamLinha];
	linha[0] = '\0';
	while (linha[0] == '\0' && !cin.eof())
	{
		cout << Amarelo << rotulo << Normal;
		LerLinha(linha, TamLinha);
	}
	CopiarTexto(destino, linha);
}

//solicita um valor numerico e verifica se ele atende aos criterios de validaçao de preco ou horas
float LerNumero(const char rotulo[], bool ePreco) {
	float valor = -1.0f;
	bool valido = false;
	while (!valido && !cin.eof()) {
		cout << Amarelo << rotulo << Normal;
		cin >> valor;
		if (ePreco) {
			valido = !cin.fail() && PrecoValido(valor);
		}
		else {
			valido = !cin.fail() && HorasValidas(valor);
		}
		if (!cin.eof()) {
			cin.clear();
			DescartarLinha();
			if (!valido)
				cout << Vermelho << "Valor invalido!" << Normal << endl;
		}
	}
	if (!valido)
		valor = -1.0f;
	return valor;
}

//reune os dados informados pelo usuario e retorna uma atividade preenchida
Atividade LerAtividade() {
	Atividade atividade;
	LerTexto("Nome: ", atividade.nome);
	LerTexto("Categoria: ", atividade.grupo);
	atividade.preco = LerNumero("Preco: ", true);
	atividade.horas = LerNumero("Horas: ", false);
	return atividade;
}

//solicita o numero de um item e retorna sua posicao na lista, caso esteja dentro dos limites validos
int LerItem(const Lista* lista) {
	int item = 0;
	cout << Amarelo << "Item: " << Normal;
	cin >> item;
	int posicao = -1;
	if (cin.fail()) {
		if (!cin.eof()) {
			cin.clear();
			DescartarLinha();
		}
	}
	else {
		DescartarLinha();
		if (item >= 1 && item <= int(lista->quantidade))
			posicao = item - 1;
	}
	if (posicao == -1)
		cout << Vermelho << "Item invalido!" << Normal << endl;
	return posicao;
}

//le uma opcao do usuario e converte o caractere para minusculo antes de retorna-lo
char LerOpcao() {
	char opcao;
	cout << Amarelo << "Opcao: " << Normal;
	cin >> opcao;
	if (cin.fail()) {
		return 'S';
	}
	DescartarLinha();
	return char(toupper((unsigned char)opcao));
}

//verifica se um texto representa um numero valido, permitindo apenas digitos e um ponto decimal
bool eNumero(const char texto[]) {
	bool valido = true;
	int pontos = 0;
	int digitos = 0;
	for (int i = 0; texto[i] != '\0'; i++) {
		if (texto[i] == '.') {
			pontos++;
		}
		else if (texto[i] >= '0' && texto[i] <= '9') {
			digitos++;
		}
		else {
			valido = false;
		}
	}
	return valido && pontos <= 1 && digitos > 0;
}
