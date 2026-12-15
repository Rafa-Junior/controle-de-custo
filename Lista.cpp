#include <iostream>
#include <fstream>
#include "Constantes.h"
#include "Lista.h"
using namespace std;

//carrega as atividades armazenadas no arquivo binario e inicializa a lista na memoria
void CarregarLista(Lista* lista) {
    unsigned int quantidade = 0;
    ifstream fin;
    fin.open(ArquivoBinario, ios_base::in | ios_base::binary);

    if (fin.is_open()) {
        //le a quantidade de atividades registrada no inicio do arquivo e verifica se o valor e valido
        fin.read((char*)&quantidade, sizeof(unsigned int));
        if (fin.fail() || quantidade > MaxAtividades) {
            cout << Vermelho << "Arquivo " << ArquivoBinario
                << " invalido. Iniciando com lista vazia." << Normal << endl;
            quantidade = 0;
        }
    }

    //aloca espaco para as atividades e inicializa a quantidade de elementos da lista
    lista->capacidade = quantidade + 1;
    lista->itens = new Atividade[lista->capacidade];
    lista->quantidade = 0;

    if (quantidade > 0) {
        //le os registros do arquivo e verifica se a leitura foi realizada corretamente
        fin.read((char*)lista->itens, sizeof(Atividade) * quantidade);
        if (fin.fail())
        {
            cout << Vermelho << "Arquivo " << ArquivoBinario
                << " incompleto. Iniciando com lista vazia." << Normal << endl;
        }
        else {
            lista->quantidade = quantidade;
            //garante que os campos de texto terminem corretamente
            for (unsigned int i = 0; i < quantidade; i++) {
                lista->itens[i].nome[TamTexto - 1] = '\0';
                lista->itens[i].grupo[TamTexto - 1] = '\0';
            }
        }
    }
    if (fin.is_open())
        fin.close();
}

//grava a quantidade de atividades e seus respectivos registros no arquivo binario
bool SalvarLista(const Lista* lista) {
    ofstream fout;
    fout.open(ArquivoBinario, ios_base::out | ios_base::binary);

    //verifica se o arquivo foi aberto corretamente
    if (!fout.is_open()) {
        cout << Vermelho << "Nao foi possivel gravar o arquivo " << ArquivoBinario << "!"
            << Normal << endl;
        return false;
    }

    fout.write((char*)&lista->quantidade, sizeof(unsigned int));
    fout.write((char*)lista->itens, sizeof(Atividade) * lista->quantidade);
    fout.close();
    return true;
}

//aumenta a capacidade do vetor em uma posicao, copiando os elementos existentes para um novo espaco de memoria
void ExpandirLista(Lista* lista) {
    cout << Amarelo << "Expandindo vetor..." << Normal << endl;
    Atividade* novoVetor = new Atividade[lista->capacidade + 1];
    for (unsigned int i = 0; i < lista->quantidade; ++i)
        novoVetor[i] = lista->itens[i];
    delete[] lista->itens;
    lista->itens = novoVetor;
    lista->capacidade = lista->capacidade + 1;
}

//adiciona uma nova atividade no final da lista, expandindo o vetor caso nao haja espaco disponivel
void AdicionarNaLista(Lista* lista, const Atividade* atividade) {
    if (lista->quantidade == lista->capacidade)
        ExpandirLista(lista);
    lista->itens[lista->quantidade] = *atividade;
    lista->quantidade = lista->quantidade + 1;
}

//remove a atividade da posicao indicada, deslocando os elementos para ocupar seu lugar

void RemoverDaLista(Lista* lista, int posicao) {
    for (unsigned int i = posicao; i + 1 < lista->quantidade; i++)
        lista->itens[i] = lista->itens[i + 1];
    lista->quantidade = lista->quantidade - 1;
}
