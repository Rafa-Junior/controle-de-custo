#include "Atividade.h"

//cria o registro de lista
struct Lista {
	Atividade * itens;
	unsigned int quantidade;
	unsigned int capacidade;
};

//funçoes responsaveis pelo carregamento, salvamento e gerenciamento das atividades armazenadas na lista
void CarregarLista(Lista* lista);
bool SalvarLista(const Lista* lista);
void ExpandirLista(Lista* lista);
void AdicionarNaLista(Lista* lista, const Atividade* atividade);
void RemoverDaLista(Lista* lista, int posicao);