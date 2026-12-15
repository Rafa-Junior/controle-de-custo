//prototipo das funcoes responsaveis por interpretar e executar os comandos pela linha de comandos
int CadastrarPelaLinhaDeComando(char** argv);
int ConsultarPelaLinhaDeComando(const char opcao[]);
int ExecutarLinhaDeComando(const char opcao[]);
bool OpcaoIgual(const char argumento[], const char curta[], const char longa[]);
