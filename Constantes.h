//constantes usadas para definir tamanhos, limites e configuraçoes do arquivo de armazenamento
const int TamTexto = 20;
const int TamLinha = 80;
const unsigned int MaxAtividades = 100000;
const float ValorMaximo = 1000000000.0f;
const float HorasMinimas = 0.01f;
const char ArquivoBinario[] = "Joy.bin";

//codigo de cores ANSI utilizados na formatacao e apresentaçao das informaçoes no terminal
const char Normal[] = "\033[0m";
const char Amarelo[] = "\033[1;33m";
const char Branco[] = "\033[1;37m";
const char Verde[] = "\033[1;32m";
const char Vermelho[] = "\033[1;31m";
const char Cabecalho[] = "\033[1;30;43m";
const char LinhaClara[] = "\033[30;103m";
const char LinhaBranca[] = "\033[30;47m";

//largura das colunas utilizadas na exibiçao da tabela de atividades
const int LarguraNome = 22;
const int LarguraGrupo = 12;
const int LarguraPreco = 10;
const int LarguraHoras = 10;
const int LarguraCusto = 10;