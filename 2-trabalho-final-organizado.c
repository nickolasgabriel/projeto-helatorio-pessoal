#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <time.h>

//Compatibilidade de compiladores
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

//DEFININDO A QUANTIDADE DE PERGUNTAS, ALTERNATIVAS, CATEGORIAS, ATIVIDADES E ROTEIROS
#define MAX_QUESTOES 50
#define MAX_ALTERNATIVAS 4
#define MAX_CATEGORIAS 5
#define MAX_ATIVIDADES 10
#define MAX_ROTEIROS 6

typedef struct {
    char nome[50];
    int idade;
    int quantidadeDeInteracoes;
} Usuario;

typedef struct {
    int codigoDaQuestaoInicial;
    char nome[50];
    int primeiraQuestao;
} Roteiro;

typedef struct {
    char descricao[100];
    int pontuacaoQueAAlternativaVale;
    int codigoDeAtividadeRelacionada;
    int codigoDaProximaPerguntaPossivel;
} Alternativa;

typedef struct {
    int codigo;
    char enunciado[200];
    int categoria;
    int roteiro;
    Alternativa alternativas[MAX_ALTERNATIVAS];
} Questao;

typedef struct {
    int codigo;
    char nome[30];
    int pontuacao;
    int quantidadeDeVezesEscolhidas;
} Categoria;

typedef struct {
    int codigo;
    char nome[30];
    int pontuacao;
    int quantidadeDeVezesEscolhidas;
} Atividade;

void cadastrarUsuario(Usuario *usuario);
int verificarIdade(int idadeDoUsuario);

int escolherNumeroDeInteracoes();
void textoQuantidadeDePerguntas();

void mostrarQuestao(Questao questao, Categoria categorias[]);
int lerAlternativa(Questao questao, Categoria categorias[]);
//=============================================================================
//=============================================================================
int main(){
    setlocale(LC_ALL, "Portuguese");
    //Declarando structs
    Usuario usuario;
    Questao questoes[MAX_QUESTOES];
    Categoria categorias[MAX_CATEGORIAS];
    Atividade atividades[MAX_ATIVIDADES];
    Roteiro roteiros[MAX_ROTEIROS];

    //cadastrando usuario
    //cadastrarUsuario(&usuario);
    //quantidade de interações
    //usuario.quantidadeDeInteracoes = escolherNumeroDeInteracoes();

    int roteiroEscolhido = rand() % 6;
    int codigoQuestaoSelecionada = roteiros[roteiroEscolhido].primeiraQuestao;
    for(int i = usuario.quantidadeDeInteracoes; i > 0; i--){
        mostrarQuestao(questoes[codigoQuestaoSelecionada], categorias);
        codigoQuestaoSelecionada = lerAlternativa(questoes[codigoQuestaoSelecionada], categorias);
    }

    return 0;
}
//=============================================================================
//=============================================================================

//CADASTRO DO USUÁRIO
void cadastrarUsuario(Usuario *usuario){
    printf("Digite seu nome de usuário: ");
    fgets(usuario->nome, sizeof(usuario->nome), stdin);
    usuario->nome[strcspn(usuario->nome, "\n")] = '\0';

    int idadeValida = 1;
    do{
        printf("Digite sua idade: ");
        scanf("%d", &usuario->idade);
        getchar();
        idadeValida = verificarIdade(usuario->idade);
    }while(idadeValida == 1);
}

//VALIDANDO IDADE
int verificarIdade(int idadeDoUsuario){
    if(idadeDoUsuario < 0){
        printf("Não sabia que existiam crianças com esta idade...\nPode digitar sua idade real que não vou roubar seus dados, ainda.\nPara utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n");
        return 1;
    }else if(idadeDoUsuario <= 4){
        printf("Não sabia que crianças desta idade já sabiam ler...\nPara utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n");
        return 1;
    }else if(idadeDoUsuario <= 8){
        printf("Infelizmente você ainda não possui idade suficente para utilizar o programa, mas não desista...\nPara utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n");
        return 1;
    }else if(idadeDoUsuario >= 95 && idadeDoUsuario < 121){
        printf("Que iiiisso senhor(a)! ta vivendo bastante em kkkk\n");
        return 0;
    }else if(idadeDoUsuario > 121){
        printf("Impossível!!!!! Em toda minha existência nunca vi ninguem chegar a está idade...\nPode digitar sua idade real que não vou roubar seus dados, ainda.\nPara utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n");
        return 1;
    }else{
        return 0;
    }
}

//QUANTIDADE DE INTERACOES
int escolherNumeroDeInteracoes(){
    int escolha;
    textoQuantidadeDePerguntas();

    do{
        scanf("%d", &escolha);
        getchar();
        switch(escolha){
            case 0:
                return 10;
            case 1:
                return 20;
            case 2:
                return 30;
            case 3:
                return 40;
            case 4:
                do{
                    printf("Digite quantas perguntas você deseja responder: ");
                    scanf("%d", &escolha);
                    getchar();
                    if(escolha <= 0){
                        printf("\nERRO! É necessário que a quantidade de perguntas sejam uma quantidade positiva.\n\n");
                    }else if(escolha > 50){
                        printf("\nSINTO MUITO! O criador não estava disposto a colocar mais que 50 perguntas, \npor isso o máximo de perguntas que podem ser feitas é 50.\n\n");
                    }
                }while(escolha <= 0 || escolha > 50);

                return escolha;
            default:
                printf("OPÇÃO INVÁLIDA! Escolha apenas uma das opções acima!");
                escolha = -1;
        }
    }while(escolha == -1);
}
void textoQuantidadeDePerguntas(){
    printf("=================================\n");
    printf("     QUANTIDADE DE INTERAÇÕES    \n");
    printf("=================================\n\n");
    printf("Escolha quantas perguntas você deseja responder...\nQuanto mais perguntas você responder mais preciso será o relatório.\n\n");
    printf("0 - 10 perguntas\n");
    printf("1 - 20 perguntas\n");
    printf("2 - 30 perguntas\n");
    printf("3 - 40 perguntas\n");
    printf("4 - Personalizado\n");
}

void mostrarQuestao(Questao questao, Categoria categorias[]){
    categorias[questao.categoria].quantidadeDeVezesEscolhidas++;

    printf("\n%s\n\n", questao.enunciado);

    for (int i = 0; i < MAX_ALTERNATIVAS; i++) {
        printf("%d - %s\n", i, questao.alternativas[i].descricao);
    }
}
int lerAlternativa(Questao questao, Categoria categorias[]){
    int alternativa;
    do{
        scanf("%d", &alternativa);
        getchar();
        if(alternativa < 0 || alternativa > 3){
            printf("ERRO! Escolha apenas uma das opções acima... \n");
        }
    }while(alternativa < 0 || alternativa > 3);

    categorias[questao.categoria].pontuacao += questao.alternativas[alternativa].pontuacaoQueAAlternativaVale;

    return questao.alternativas[alternativa].codigoDeAtividadeRelacionada;
}
