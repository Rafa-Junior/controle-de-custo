#include <iostream>
#include <fstream>
#include "Constantes.h"
#include "Menu.h"

using namespace std;

//inicializa o modo interativo e mantem o menu em execucao ate o usuario escolher sair
void ModoInterativo() {
	Lista lista;
	bool continuar = true;

	cout << "Lendo arquivo..." << endl;
	CarregarLista(&lista);

	while (continuar) {
		MostrarMenu();
		char opcao = LerOpcao();
		continuar = ExecutarOpcao(opcao, &lista);
	}

	//salva as alteracoes e libera a memoria alocada
	cout << Amarelo << "Gravando modificações..." << Normal << endl;
	SalvarLista(&lista);
	delete[] lista.itens;
}

//exibe as opcoes disponiveis no painel de controle do programa
void MostrarMenu() {
	cout << endl;
	cout << Cabecalho << "      JoyCost      " << Normal << endl << endl;
	Titulo("Painel de Controle");
	cout << "[" << Amarelo << "I" << Normal << "]mportar" << endl;
	cout << "[" << Amarelo << "A" << Normal << "]dicionar" << endl;
	cout << "[" << Amarelo << "M" << Normal << "]odificar" << endl;
	cout << "[" << Amarelo << "E" << Normal << "]xcluir" << endl;
	cout << "[" << Amarelo << "L" << Normal << "]istar" << endl;
	cout << "[" << Amarelo << "S" << Normal << "]air" << endl;
	Separador(18);
}

//interpreta a opcao selecionada e chama a funcao responsavel pela operacao correspondente
bool ExecutarOpcao(char opcao, Lista* lista) {
	switch (opcao) {
	case 'I': ImportarAtividades(lista);
		return true;
	case 'A': AdicionarAtividade(lista);
		return true;
	case 'M': ModificarAtividade(lista);
		return true;
	case 'E': ExcluirAtividade(lista);
		return true;
	case 'L': ListarAtividades(lista);
		return true;
	case 'S': return false;
	default:  cout << Vermelho << "Opcao invalida!" << Normal << endl;
		return true;
	}
}

//importa atividades de um arquivo de texto
void ImportarAtividades(Lista* lista) {
	char nomeArquivo[TamLinha];
	Titulo("Importar Atividades");
	cout << Amarelo << "Arquivo: " << Normal;
	LerLinha(nomeArquivo, TamLinha);

	//abre o arquivo informado pelo usuario para realizar a leitura dos registros
	ifstream fin;
	fin.open(nomeArquivo);
	if (!fin.is_open()) {
		cout << Vermelho << "A abertura do arquivo " << nomeArquivo << " falhou!" << Normal << endl;
		return;
	}

	int importadas = 0;
	int ignoradas = 0;
	char linha[TamLinha];

	//le os dados de cada atividade, verifica sua validade e contabiliza os registros importados ou ignorados
	fin.getline(linha, TamLinha);
	while (fin.good()) {
		if (linha[0] != '\0') {
			Atividade nova;
			CopiarTexto(nova.nome, linha);
			fin.getline(linha, TamLinha);
			CopiarTexto(nova.grupo, linha);
			fin >> nova.preco;
			fin >> nova.horas;

			if (!fin.fail() && AtividadeValida(&nova)) {
				AdicionarNaLista(lista, &nova);
				importadas++;
			}
			else
				ignoradas++;
			fin.getline(linha, TamLinha);
		}
		fin.getline(linha, TamLinha);
	}
	//verifica se a leitura foi interrompida por um erro de formato e fecha o arquivo
	bool formatoInvalido = fin.fail() && !fin.eof();
	fin.close();

	//apresenta o resultado da importacao e informa possiveis problemas encontrados
	cout << Verde << importadas << " atividade(s) importada(s)." << Normal << endl;

	if (ignoradas > 0)
		cout << Vermelho << ignoradas << " atividade(s) ignorada(s) por dados invalidos." << Normal << endl;
	if (formatoInvalido)
		cout << Vermelho << "Importacao interrompida: formato do arquivo invalido." << Normal << endl;
}

//solicita os dados de uma nova atividade e realiza seu cadastro caso todas as informacoes sejam validas
void AdicionarAtividade(Lista* lista)
{
	Titulo("Adicionar Atividade");
	Atividade nova = LerAtividade();
	Separador(30);

	if (AtividadeValida(&nova))
		AdicionarNaLista(lista, &nova);
	else
		cout << Vermelho << "Atividade nao adicionada." << Normal << endl;
}

//permite selecionar uma atividade cadastrada, vizualizar seus dados e substitui-los por novas informacoes
void ModificarAtividade(Lista* lista) {
	Titulo("Modificar Atividade");
	if (lista->quantidade == 0)
	{
		cout << "Nenhuma atividade cadastrada." << endl;
		return;
	}
	MostrarNumerada(lista);
	int posicao = LerItem(lista);
	if (posicao >= 0)
	{
		Separador(30);
		MostrarDados(&lista->itens[posicao]);
		Separador(30);
		Atividade nova = LerAtividade();
		Separador(30);
		if (AtividadeValida(&nova))
			lista->itens[posicao] = nova;
		else
			cout << Vermelho << "Atividade nao modificada." << Normal << endl;
	}
}

//permite selecionar uma atividade cadastrada e excluir
void ExcluirAtividade(Lista* lista) {
	Titulo("Excluir atividade");
	if (lista->quantidade == 0) {
		cout << "Nenhuma atividade cadastrada." << endl;
		return;
	}

	MostrarNumerada(lista);
	int posicao = LerItem(lista);
	if (posicao >= 0)
		RemoverDaLista(lista, posicao);
}

//exibe todas as atividades cadastradas em formato de tabela ou informa quando a lista estiver vazia
void ListarAtividades(const Lista* lista) {
	Titulo("Listar atividades");
	if (lista->quantidade == 0)
		cout << "Nenhuma atividade cadastrada";
	else
		MostrarTabela(lista);
}
