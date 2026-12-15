#include "Interface.h"

//funçoes responsaveis pela exibiçao do menu e gerenciamento das atividades
void ModoInterativo();
void MostrarMenu();
bool ExecutarOpcao(char opcao, Lista* lista);
void ImportarAtividades(Lista* lista);
void AdicionarAtividade(Lista* lista);
void ModificarAtividade(Lista* lista);
void ExcluirAtividade(Lista* lista);
void ListarAtividades(const Lista* lista);