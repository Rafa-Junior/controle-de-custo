#include <iostream>
#include "Constantes.h"
#include "Interface.h"
#include "Comando.h"
using namespace std;

//funcao principal: configura a saida numerica e direciona a execucao conforme os argumentos recebidos
int main(int argc, char** argv) {
	//configura a exibiçao de numeros decimais com duas casas apos a virgula
	cout.setf(ios_base::fixed, ios_base::floatfield);
	cout.precision(2);

	int resultado = 0;
	//exibe as instrucoes de uso do programa
	if (argc == 1)
		MostrarAjuda();

	//interpreta e executa a opcao informada com um argumento
	else if (argc == 2)
		resultado = ExecutarLinhaDeComando(argv[1]);

	//realiza o cadastro de uma nova atividade com quatro argumentos adicionais
	else if (argc == 5)
		resultado = CadastrarPelaLinhaDeComando(argv);

	//informa quando a quantidade de argumentos nao corresponde aos formatos esperados
	else {
		cout << Vermelho << "Quantidade de argumentos invalida. " << Normal << endl << endl;
		MostrarAjuda();
		resultado = 1;
	}
	return resultado;
}
