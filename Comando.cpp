#include <iostream>
#include <cstring>
#include <cstdlib>
#include "Constantes.h"
#include "Comando.h"
#include "Menu.h"
using namespace std;

//compara o argumento recebido com as opcoes curta e longa, retornando verdadeiro se alguma corresponder
bool OpcaoIgual(const char argumento[], const char curta[], const char longa[]) {
    return strcmp(argumento, curta) == 0 || strcmp(argumento, longa) == 0;
}

//identifica a opçao informada pela linha de comando e executa a operaçao correspondente
int ExecutarLinhaDeComando(const char opcao[])
{
    int resultado = 0;
    if (OpcaoIgual(opcao, "-a", "--ajuda"))
        MostrarAjuda();
    else if (OpcaoIgual(opcao, "-i", "--interativo"))
        ModoInterativo();
    else if (OpcaoIgual(opcao, "-h", "--horas") || OpcaoIgual(opcao, "-v", "--valor")
        || OpcaoIgual(opcao, "-c", "--custo") || OpcaoIgual(opcao, "-l", "--lista"))
        resultado = ConsultarPelaLinhaDeComando(opcao);
    else
    {
        cout << Vermelho << "Opção invalida: " << opcao << Normal << endl << endl;
        MostrarAjuda();
        resultado = 1;
    }
    return resultado;
}

//recebe os dados da atividade pelos argumentos da linha de comando, valida as informaçoes e realiza o cadastro
int CadastrarPelaLinhaDeComando(char** argv)
{
    Atividade nova;
    CopiarTexto(nova.nome, argv[1]);
    CopiarTexto(nova.grupo, argv[2]);

    //verifica se os valores sao numeros
    if (!eNumero(argv[3]) || !eNumero(argv[4]))
    {
        cout << Vermelho << "VALOR e HORAS devem ser numeros (use ponto como separador decimal)."
            << Normal << endl;
        return 1;
    }
    nova.preco = float(atof(argv[3]));
    nova.horas = float(atof(argv[4]));

    //impede o cadastro caso algum dos dados da atividade nao atenda os criterios da avaliacao
    if (!AtividadeValida(&nova))
    {
        cout << Vermelho << "Dados invalidos: informe nome, grupo, valor (0 a "
            << ValorMaximo << ") e horas (" << HorasMinimas << " a " << ValorMaximo << ")."
            << Normal << endl;
        return 1;
    }

    //carrega os registros existentes, adiciona nova atividade e salva a lista atualizada no arquivo
    Lista lista;
    CarregarLista(&lista);
    AdicionarNaLista(&lista, &nova);
    bool gravou = SalvarLista(&lista);
    delete[] lista.itens;
    if (!gravou)
        return 1;

    //apresenta os dados da atividade cadastrada
    cout << Branco << "JoyCost" << Normal << endl << endl;
    Titulo("Adicionando nova entrada");
    MostrarDestaque(&nova, false);
    return 0;
}


//carrega a lista de atividade e executa a consulta correspondente a opçao informada pela linha de comando
int ConsultarPelaLinhaDeComando(const char opcao[])
{
    Lista lista;
    CarregarLista(&lista);
    cout << Branco << "JoyCost" << Normal << endl << endl;
    if (lista.quantidade == 0)
        cout << "Nenhuma atividade cadastrada." << endl;
    //identifica e exibe a atividade com maior quantidade de horas
    else if (OpcaoIgual(opcao, "-h", "--horas"))
    {
        Titulo("Mostrando a entrada com mais horas");
        MostrarDestaque(&lista.itens[PosicaoMaisHoras(&lista)], false);
    }
    //identifica e exibe a atividade com menor preco cadastrado
    else if (OpcaoIgual(opcao, "-v", "--valor"))
    {
        Titulo("Mostrando a entrada de menor valor em reais");
        MostrarDestaque(&lista.itens[PosicaoMenorValor(&lista)], false);
    }
    //identifica e exibe a atividade com o menor custo por hora
    else if (OpcaoIgual(opcao, "-c", "--custo"))
    {
        Titulo("Mostrando a entrada de menor custo por hora");
        MostrarDestaque(&lista.itens[PosicaoMenorCusto(&lista)], true);
    }
    //exibe todas as atividades cadastradas, caso nenhuma das opçoes anteriores seja selecionada
    else {
        Titulo("Mostrando o historico de todas as atividades cadastradas");
        MostrarTabela(&lista);
    }
    delete[] lista.itens;
    return 0;
}
