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
#define MAX_QUESTOES 10
#define MAX_INTERACOES 60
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
    char descricao[100];
    int pontuacaoQueAAlternativaVale;
    int pontuacaoAfinidadeAtividade;
    int codigoDeAtividadeRelacionada;
} Alternativa;

typedef struct {
    int codigo;
    char enunciado[200];
    int categoria;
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

typedef struct {
    int codigoDaQuestaoInicial;
    char nome[50];
    int codigoDoProximoRoteiro;
    Questao questoes[MAX_QUESTOES];
} Roteiro;

int mostrarMenu();
void mensagemInicializacao();

void cadastrarUsuario(Usuario *usuario);
int verificarIdade(int idadeDoUsuario);

int escolherNumeroDeInteracoes();
void textoQuantidadeDePerguntas();

//Criando questões, roteiros, atividades e categorías
void criarAtividades(Atividade atividades[]);
void criarRoteiros(Roteiro roteiros[]);
void criarCategorias(Categoria categorias[]);
void criarQuestoes(Roteiro roteiros[]);

void mostrarQuestao(Questao questao, Categoria categorias[], int numeroDaPergunta);
void lerAlternativa(Questao questao, Categoria categorias[], Atividade atividades[]);

void gerarRelatorio(Usuario usuario, Categoria categorias[], Atividade atividades[]);
float calcularDesempenho(Categoria categoria);
float calcularAfinidade(Atividade atividade);
void imprimirBarraPorcentagem(float desempenho);
void mostrarTendenciasESugestoes(Categoria categorias[], Atividade atividades[], int indiceMaiorDesempenho, int indiceMenorDesempenho, int indiceAtividadeMaiorAfinidade);

//FUNÇÕES PARA MODIFICAR INTERFACE
void pausarSegundos(double segundos);
void limparTela();
void pontinhosPiscando(char mensagem[101]);

//TRATAR EXCEÇÕES
int lerNumeroInteiro();
void validarNomeUsuario(char nome[50]);
void validarSegredo(char segredo[301]);

//=============================================================================
//=============================================================================
int main(){
    srand((unsigned int)time(NULL));
    setlocale(LC_ALL, "Portuguese");
    //Declarando structs
    Usuario usuario;
    Categoria categorias[MAX_CATEGORIAS];
    Atividade atividades[MAX_ATIVIDADES];
    Roteiro roteiros[MAX_ROTEIROS];

    //Criando questões, roteiros, atividades e categorías
    criarRoteiros(roteiros);
    criarAtividades(atividades);
    criarCategorias(categorias);
    criarQuestoes(roteiros);

    mensagemInicializacao();

    //ESCOLHENDO POR QUAL PERGUNTA O PROGRAMA VAI INICICAR
    int roteiroEscolhido = rand() % MAX_ROTEIROS;
    int codigoQuestaoSelecionada = roteiros[roteiroEscolhido].codigoDaQuestaoInicial;

    //cadastrando usuario
    cadastrarUsuario(&usuario);
    limparTela();
    //quantidade de interações
    int contadorDeInteracoes = 0;
    int continuarNoSistema = 0;

    do{
        int interacoes = escolherNumeroDeInteracoes();
        pausarSegundos(0.8);
        limparTela();
        if((contadorDeInteracoes+interacoes) > MAX_INTERACOES){
            printf("\nFOI MAL! Infelizmente só temos %d perguntas para você responder...\nE você já responder %d perguntas\n", MAX_INTERACOES, contadorDeInteracoes);
            pausarSegundos(4.3);
            limparTela();
        }else{
            contadorDeInteracoes += interacoes;
            int contParaLimparTela = 0;

            for(int i = 1; i <= interacoes; i++){
                mostrarQuestao(roteiros[roteiroEscolhido].questoes[codigoQuestaoSelecionada], categorias, i);
                lerAlternativa(roteiros[roteiroEscolhido].questoes[codigoQuestaoSelecionada], categorias, atividades);

                if(codigoQuestaoSelecionada < MAX_QUESTOES - 1){
                    codigoQuestaoSelecionada++;
                }else{
                    roteiroEscolhido = roteiros[roteiroEscolhido].codigoDoProximoRoteiro;
                    codigoQuestaoSelecionada = 0;
                }

                //LIMPAR TELA A CADA 3 PERUNTAS
                if(contParaLimparTela < 2){
                    contParaLimparTela++;
                }else{
                    contParaLimparTela = 0;
                    pausarSegundos(0.3);
                    limparTela();
                }
            }
            limparTela();

            //adicionando quantidade totais de interações
            usuario.quantidadeDeInteracoes = contadorDeInteracoes;

            //gerando relatório
            gerarRelatorio(usuario, categorias, atividades);
            limparTela();
        }

        do{
            continuarNoSistema = mostrarMenu();
            limparTela();
            if(continuarNoSistema == 2){
                gerarRelatorio(usuario, categorias, atividades);
                limparTela();
            }
        }while(continuarNoSistema == 2);

    }while(continuarNoSistema == 1);
    pontinhosPiscando("\n\n\nSaindo do sistema");
    return 0;
}
//=============================================================================
//=============================================================================

//MENSAGEM AO INICIALIZAR SISTEMA
void mensagemInicializacao(){
    printf("============================================================\n");
    printf("                    SIMULADOR DE HABITOS                    \n");
    printf("============================================================\n");
    printf("\nOlá! Sou uma mente digital.\n");
    printf("Quero conhecer seus hábitos,\n");
    printf("preferências e decisões.\n");
    printf("\nVamos começar? (aperte qualquer tecla para continuar)\n");
    getchar();
    pausarSegundos(0.8);
    limparTela();
    pontinhosPiscando("\n\n\nCarregando arquivos");
}

//MOSTRAR MENU
int mostrarMenu(){
    int oQueFazer;
    printf("============================================================\n");
    printf("                   O QUE DESEJA FAZER AGORA?                \n");
    printf("============================================================\n");
    printf("[1] Fazer mais interações\n");
    printf("[2] Ver o relatório novamente\n");
    printf("[0] Sair do sistema\n");
    printf("------------------------------------------------------------\n");
    printf("Escolha uma opcao: ");
    oQueFazer = lerNumeroInteiro();
    while(oQueFazer < 0 || oQueFazer > 2){
        printf("\nERRO! Escolha apenas uma das alternativas acima!\n");
        printf("Escolha uma opcao: ");
        oQueFazer = lerNumeroInteiro();
    }

    return oQueFazer;
}

//CADASTRAR DO USUÁRIO
void cadastrarUsuario(Usuario *usuario){
    printf("============================================================\n");
    printf("                      CADASTRAR USUÁRIO                     \n");
    printf("============================================================\n");
    usuario->quantidadeDeInteracoes = 0;
    printf("\nDigite seu nome de usuário: ");
    fgets(usuario->nome, sizeof(usuario->nome), stdin);
    usuario->nome[strcspn(usuario->nome, "\n")] = '\0';
    while(usuario->nome[0] == '\0' || usuario->nome[0] == ' '){
        printf("\nÉ necessário que você digite um nome de usuário, para continuar...\n");
        printf("\nDigite seu nome de usuário: ");
        fgets(usuario->nome, sizeof(usuario->nome), stdin);
        usuario->nome[strcspn(usuario->nome, "\n")] = '\0';
    }
    validarNomeUsuario(usuario->nome);

    int idadeValida = 1;
    do{
        printf("Digite sua idade: ");
        usuario->idade = lerNumeroInteiro();
        idadeValida = verificarIdade(usuario->idade);
    }while(idadeValida == 1);
    pausarSegundos(0.8);
}

//VALIDAR IDADE
int verificarIdade(int idadeDoUsuario){
    if(idadeDoUsuario < 0){
        printf("\nNão sabia que existiam crianças com esta idade...\n");
        printf("Pode digitar sua idade real que não vou roubar seus dados.\n");
        printf("Para utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n\n");
        pausarSegundos(0.5);
        return 1;
    }else if(idadeDoUsuario <= 4){
        printf("\nNão sabia que crianças desta idade já sabiam ler...\n");
        printf("Para utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n\n");
        pausarSegundos(0.5);
        return 1;
    }else if(idadeDoUsuario <= 8){
        printf("\nInfelizmente você ainda não possui idade suficente para utilizar o programa, mas não desista...\n");
        printf("Para utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n\n");
        pausarSegundos(0.5);
        return 1;
    }else if(idadeDoUsuario >= 95 && idadeDoUsuario < 121){
        printf("\nMinha nossa, nossa, nossa! \nMe passa o segredo para poder viver tanto tempo assim kkkk...\n");

        printf("Digitar segredo: ");
        char segredo[301];
        fgets(segredo, sizeof(segredo), stdin);
        segredo[strcspn(segredo, "\n")] = '\0';
        while(segredo[0] == '\0' || segredo[0] == ' '){
            printf("\nPor favor! Me conte o segredo para viver muito...\n");
            printf("Digite, humildemente, o segredo: ");
            fgets(segredo, sizeof(segredo), stdin);
            segredo[strcspn(segredo, "\n")] = '\0';
        }
        validarSegredo(segredo);

        pausarSegundos(4);
        return 0;
    }else if(idadeDoUsuario >= 121){
        printf("\nImpossível!!!!! Em toda minha existência nunca vi ninguem chegar a está idade...\n");
        printf("Pode digitar sua idade real que não vou roubar seus dados.\n");
        printf("Para utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n\n");
        pausarSegundos(0.5);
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
        escolha = lerNumeroInteiro();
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
                    printf("\nDigite quantas perguntas você deseja responder: ");
                    escolha = lerNumeroInteiro();
                    if(escolha <= 0){
                        printf("\nERRO! É necessário que a quantidade de perguntas sejam uma quantidade positiva.\n");
                    }else if(escolha > MAX_INTERACOES){
                        printf("\nSINTO MUITO! O criador não estava disposto a colocar mais que %d perguntas,\npor isso o máximo de perguntas que podem ser feitas é %d.\n", MAX_INTERACOES, MAX_INTERACOES);
                    }
                }while(escolha < 0 || escolha > MAX_INTERACOES);

                return escolha;
            default:
                printf("\nOPÇÃO INVÁLIDA! Escolha apenas uma das opções acima!\n");
                escolha = -1;
        }
    }while(escolha == -1);
}
void textoQuantidadeDePerguntas(){
    printf("============================================================\n");
    printf("                  QUANTIDADE DE INTERAÇÕES                  \n");
    printf("============================================================\n");
    printf("\nEscolha quantas perguntas você deseja responder...\n");
    printf("Quanto mais perguntas você responder mais preciso será o relatório.\n");
    printf("\n[0] 10 perguntas\n");
    printf("[1] 20 perguntas\n");
    printf("[2] 30 perguntas\n");
    printf("[3] 40 perguntas\n");
    printf("[4] Personalizado\n");
}

//MOSTRAR QUESTÕES
void mostrarQuestao(Questao questao, Categoria categorias[], int numeroDaPergunta){
    categorias[questao.categoria].quantidadeDeVezesEscolhidas++;

    printf("\n%d) %s\n\n", numeroDaPergunta, questao.enunciado);

    for (int i = 0; i < MAX_ALTERNATIVAS; i++) {
        printf("[%d] %s\n", i, questao.alternativas[i].descricao);
    }
}
void lerAlternativa(Questao questao, Categoria categorias[], Atividade atividades[]){
    int alternativa;
    do{
        alternativa = lerNumeroInteiro();
        if(alternativa < 0 || alternativa > 3){
            printf("\nERRO! Escolha apenas uma das opções acima...\n");
        }
    }while(alternativa < 0 || alternativa > 3);

    //ADICIONANDO PONTUAÇÃO EM CATEGORIAS E ATIVIDADES
    categorias[questao.categoria].pontuacao += questao.alternativas[alternativa].pontuacaoQueAAlternativaVale;
    int codigoAtividadeRelacionada = questao.alternativas[alternativa].codigoDeAtividadeRelacionada;

    if(codigoAtividadeRelacionada >= 0 && codigoAtividadeRelacionada < MAX_ATIVIDADES){
        atividades[codigoAtividadeRelacionada].pontuacao += questao.alternativas[alternativa].pontuacaoAfinidadeAtividade;
        atividades[codigoAtividadeRelacionada].quantidadeDeVezesEscolhidas++;
    }
}

//EXCEÇÕES
int lerNumeroInteiro() {
    int numero;
    char c;

    while (scanf("%d%c", &numero, &c) != 2 || c != '\n') {
        printf("\nPor favor! Digite apenas números inteiros...\n");
        while (getchar() != '\n');
    }
    return numero;
}
void validarNomeUsuario(char nome[50]){
    int possuiNumeros = 0;
    for(int i=0; nome[i] != '\0'; i++){
        if((nome[i] >= 'A' && nome[i] <= 'Z') || (nome[i] >= 'a' && nome[i] <= 'z') || nome[i] == ' '){
            possuiNumeros = 0;
        }else{
            possuiNumeros = 1;
            break;
        }
    }
    if(possuiNumeros){
        printf("Você poderia colocar um nome de usuário normal, apenas com letras, mas tudo bem...\n");
    }
}
void validarSegredo(char segredo[301]){
    int possuiNumeros = 0, quantCaracteres = 0;
    for(int i=0; segredo[i] != '\0'; i++){
        if((segredo[i] >= 'A' && segredo[i] <= 'Z') || (segredo[i] >= 'a' && segredo[i] <= 'z') || segredo[i] == ' '){
        }else{
            possuiNumeros++;
        }
        quantCaracteres++;
    }
    if(quantCaracteres < 5){
        printf("\nDuvido que seja só isso, mas tudo bem...\n");
    }else if(possuiNumeros > 10){
        printf("\nOk???? Não entendi muito bem o que você falou, \nmas pode deixar que seu segredo está guardado...\n");
    }else if(possuiNumeros > 5){
        printf("\nNão entendi muito bem o que você falou, mas ok...\n");
    }else if(possuiNumeros > 2){
        printf("\nSeu segredo estará muito bem guardado comigo...\n");
    }else if(possuiNumeros <= 2){
        printf("\nAhhh simm!!! Agora sei como posso sobreviver por muito tempo, obrigado!\n");
    }
}
//GERAR RELATÓRIO
void gerarRelatorio(Usuario usuario, Categoria categorias[], Atividade atividades[]){
    printf("============================================================\n");
    printf("                     RELATORIO DE HABITOS                   \n");
    printf("============================================================\n");
    printf("\nUsuário: %s | Idade: %d anos\n", usuario.nome, usuario.idade);
    printf("Perguntas respondidas: %d\n", usuario.quantidadeDeInteracoes);

    printf("\n------------------------------------------------------------\n");

    if(usuario.quantidadeDeInteracoes < 5){
        printf("Ainda não sei muitas coisas sobre você... \nResponda à mais algumas perguntas, \npara que eu consiga saber algo sobre você.\n");
    }else if(usuario.quantidadeDeInteracoes == 9){
        printf("Falta responder só mais uma pergunta, \npara que eu saiba, a menos que um pouco, sobre você...\n");
    }else if(usuario.quantidadeDeInteracoes < 10){
        printf("Responda, somente, a mais algumas perguntas, \npara que possa descobrir um pouco mais sobre você...\n");
    }else{
        printf("DESEMPENHO POR CATEGORIA\n");
        printf("------------------------------------------------------------\n");
        float maiorDesempenho = -1.0f, menorDesempenho = 500.0f;
        int indiceMaiorDesempenho = 0, indiceMenorDesempenho = 0;
        for(int i = 0; i < MAX_CATEGORIAS; i++){
            float desempenho = calcularDesempenho(categorias[i]);
            if(desempenho > 0.0){
                printf("%-13s ", categorias[i].nome);
                imprimirBarraPorcentagem(desempenho);
                printf(" %.2f%%\n", desempenho);
                if(desempenho > maiorDesempenho){
                    maiorDesempenho = desempenho;
                    indiceMaiorDesempenho = i;
                }
                if(desempenho < menorDesempenho){
                    menorDesempenho = desempenho;
                    indiceMenorDesempenho = i;
                }
            }
        }

        if(indiceMaiorDesempenho != -1){
            printf("\nDestaque principal: %s\n", categorias[indiceMaiorDesempenho].nome);
            printf("Área para evoluir: %s\n", categorias[indiceMenorDesempenho].nome);
        }

        printf("\n------------------------------------------------------------\n");
        printf("ATIVIDADES COM MAIS AFINIDADES\n");
        printf("------------------------------------------------------------\n");
        float afinidadeAtividade[MAX_ATIVIDADES];
        int indiceAtividadeMaiorAfinidade = -1;
        float maiorAfinidade = -1.0f;

        if(usuario.quantidadeDeInteracoes < 15){
            printf("Você deve responder a mais perguntas, \npara que eu descubra, um pouco mais, \nsobre as atividade que você pratica...\n");
        }else if(usuario.quantidadeDeInteracoes == 19){
            printf("Você só precisa responder mais uma pergunta, \npara que eu consiga saber quais atividade você gosta \nou odeia praticar...\n");
        }else if(usuario.quantidadeDeInteracoes < 20){
            printf("Responda só mais um pouqinho de perguntas, \npara que eu saiba as atividades que você tem mais afinidade...\n");
        }else{
            for(int i = 0; i < MAX_ATIVIDADES; i++){
                afinidadeAtividade[i] = calcularAfinidade(atividades[i]);
                if(atividades[i].pontuacao > 0){
                    printf("%-18s | %.2f média de afinidade\n", atividades[i].nome, afinidadeAtividade[i]);
                    if (afinidadeAtividade[i] > maiorAfinidade) {
                        maiorAfinidade = afinidadeAtividade[i];
                        indiceAtividadeMaiorAfinidade = i;
                    }
                }
            }
            printf("\nAtividade com maior afinidade: %s\n", atividades[indiceAtividadeMaiorAfinidade].nome);
        }

        printf("\n------------------------------------------------------------\n");
        printf("TENDÊNCIA E SUGESTÃO DE ROTINA\n");
        printf("------------------------------------------------------------\n");
        mostrarTendenciasESugestoes(categorias, atividades, indiceMaiorDesempenho, indiceMenorDesempenho, indiceAtividadeMaiorAfinidade);
    }

    printf("Aperte qualquer tecla para continuar...\n");
    getchar();
}

//CALCULAR DADOS DO RELATÓRIO
float calcularDesempenho(Categoria categoria){
    float desempenho = 0.0;
    if(categoria.quantidadeDeVezesEscolhidas != 0){
        desempenho = ((float)categoria.pontuacao / (categoria.quantidadeDeVezesEscolhidas * 3)) * 100;
    }
    return desempenho;
}
float calcularAfinidade(Atividade atividade){
    float afinidade = 0.0;
    if(atividade.quantidadeDeVezesEscolhidas != 0){
        afinidade = atividade.pontuacao / (float)atividade.quantidadeDeVezesEscolhidas;
    }
    return afinidade;
}

//IMPRIMIR BARRA DE PORCENTAGEM
void imprimirBarraPorcentagem(float desempenho){
    if (desempenho > 100.0f) {
        desempenho = 100.0f;
    }

    int tantoAPreencher = (int)((desempenho / 100.0f) * 20 + 0.5f);
    if (tantoAPreencher > 20) {
        tantoAPreencher = 20;
    }

    printf("[");
    for (int i = 0; i < 20; i++) {
        if (i < tantoAPreencher) {
            printf("#");
        } else {
            printf("-");
        }
    }
    printf("]");
}

//MOSTRAR SUGESTÕES
void mostrarTendenciasESugestoes(Categoria categorias[], Atividade atividades[], int indiceMaiorDesempenho, int indiceMenorDesempenho, int indiceAtividadeMaiorAfinidade){
    //SUGESTÃO BASEADA NA ATIVIDADE DE MAIOR AFINIDADE
    char sugestoesAtividades[MAX_ATIVIDADES][250] = {
        "Reserve blocos curtos e focados de estudo ativo \n(com resumos ou exercícios) nos horarios de maior energia...\n",
        "Use projetos práticos e pequenos desafios diários \npara manter o rítmo técnico sem depender apenas de motivação...\n",
        "Defina um horário ou limite de tempo para jogar após \nconcluir metas chave, mantendo o lazer prazeroso e sem culpa...\n",
        "Inclua um momento fixo de leitura (como início da manhã ou encerramento do dia) \npara desacelerar e ampliar repertório...\n",
        "Escolha conteúdos intencionais e evite deixar a \nreprodução automatica estender além do tempo planejado...\n",
        "Mantenha a atividade física como ancoragem da rotina \npara regular energia, humor e foco ao longo da semana...\n",
        "Planeje pausas reais de recuperação para evitar exaustão, \nequilibrando descanso com pequenas entregas diarias...\n",
        "Combine troca de ideias, estudo em grupo ou encontros sociais \ncom momentos reservados para suas metas individuais...\n",
        "Estruture prioridades claras no inicio do dia e proteja janelas \nde foco para evitar sobrecarga por urgências...\n",
        "Quebre seus projetos pessoais em etapas pequenas e \navance um passo por dia para manter continuidade...\n"
    };


    //SUGESTÃO BASEADA NA CATEGORIAS COM MENOR DESEMPENHO
    char sugestoesCategorias[MAX_CATEGORIAS][250] = {
        "Comece o dia definindo apenas 1 a 3 prioridades \nprincipais e reduza distrações durante a execução.\n",
        "Quando bater o cansaço ou o travamento, reduza o tamanho \nda tarefa em vez de abandonar o ritmo.\n",
        "Centralize tarefas, prazos e anotações em \num unico lugar e revise seu plano diariamente.\n",
        "Sempre busque pequenas trocas, feedbacks ou colaborações \npontuais para ampliar perspectivas sem perder seu espaço.\n",
        "Tente sempre estabelecer critérios simples antes de \nescolher e evite adiar decisões pequenas que travam o avanço.\n"
    };

    if (indiceAtividadeMaiorAfinidade >= 0 && indiceAtividadeMaiorAfinidade < MAX_ATIVIDADES) {
        printf("%s", sugestoesAtividades[indiceAtividadeMaiorAfinidade]);
    }

    if (indiceMenorDesempenho != indiceMaiorDesempenho && indiceMenorDesempenho >= 0 && indiceMenorDesempenho < MAX_CATEGORIAS) {
        printf("%s\n", sugestoesCategorias[indiceMenorDesempenho]);
    }
}

//CRIAR QUESTÕES, ROTEIROS E CATEGORIAS
void criarAtividades(Atividade atividades[]) {
    Atividade preenchendo[MAX_ATIVIDADES] = {
        {0, "Estudar", 0, 0},
        {1, "Programar", 0, 0},
        {2, "Jogar", 0, 0},
        {3, "Ler", 0, 0},
        {4, "Assistir videos", 0, 0},
        {5, "Atividades fisicas", 0, 0},
        {6, "Descansar", 0, 0},
        {7, "Socializar", 0, 0},
        {8, "Trabalhar", 0, 0},
        {9, "Projetos pessoais", 0, 0}
    };
    for(int i = 0; i < MAX_ATIVIDADES; i++){
        atividades[i] = preenchendo[i];
    }
}

void criarCategorias(Categoria categorias[]) {
    Categoria preenchendo[MAX_CATEGORIAS] = {
        {0, "Produtividade", 0, 0},
        {1, "Persistência", 0, 0},
        {2, "Organização", 0, 0},
        {3, "Socialização", 0, 0},
        {4, "Decisão", 0, 0}
    };
    for(int i = 0; i < MAX_CATEGORIAS; i++){
        categorias[i] = preenchendo[i];
    }
}

void criarRoteiros(Roteiro roteiros[]) {
    Roteiro preenchendo[MAX_ROTEIROS] = {
        {0, "Rotina e produtividade", 2},
        {0, "Persistência e dificuldades", 4},
        {0, "Organização pessoal", 5},
        {0, "Interação social", 0},
        {0, "Preferências e atividades", 3},
        {0, "Tomada de decisões", 1}
    };
    for(int i = 0; i < MAX_ROTEIROS; i++){
        roteiros[i] = preenchendo[i];
    }
}

//FUNÇÃO PARA ADICIONAR ALTERNATIVA
void adicionandoAlternativa(Alternativa *alternativa, const char *descricao, int pontuacaoQueAAlternativaVale, int pontuacaoAfinidadeAtividade, int codigoDeAtividadeRelacionada){
    strcpy(alternativa->descricao, descricao);
    alternativa->pontuacaoQueAAlternativaVale = pontuacaoQueAAlternativaVale;
    alternativa->codigoDeAtividadeRelacionada = codigoDeAtividadeRelacionada;
    alternativa->pontuacaoAfinidadeAtividade = pontuacaoAfinidadeAtividade;
}

void criarQuestoes(Roteiro roteiros[]) {
    roteiros[0].questoes[0].codigo = 0;
    roteiros[0].questoes[0].categoria = 0;
    strcpy(roteiros[0].questoes[0].enunciado, "O que voce gosta de fazer no seu tempo livre?");
    adicionandoAlternativa(&roteiros[0].questoes[0].alternativas[0], "Programar ou criar projetos", 3, 5, 1);
    adicionandoAlternativa(&roteiros[0].questoes[0].alternativas[1], "Estudar ou ler algo novo", 3, 5, 0);
    adicionandoAlternativa(&roteiros[0].questoes[0].alternativas[2], "Fazer atividades fisicas", 2, 5, 5);
    adicionandoAlternativa(&roteiros[0].questoes[0].alternativas[3], "Jogar ou assistir videos", 1, 4, 2);

    roteiros[0].questoes[1].codigo = 1;
    roteiros[0].questoes[1].categoria = 0;
    strcpy(roteiros[0].questoes[1].enunciado, "Como voce costuma comecar o seu dia?");
    adicionandoAlternativa(&roteiros[0].questoes[1].alternativas[0], "Reviso metas e ja inicio uma tarefa", 3, 5, 8);
    adicionandoAlternativa(&roteiros[0].questoes[1].alternativas[1], "Leio ou estudo com calma pela manha", 3, 4, 3);
    adicionandoAlternativa(&roteiros[0].questoes[1].alternativas[2], "Tomo cafe e me preparo sem pressa", 2, 3, 6);
    adicionandoAlternativa(&roteiros[0].questoes[1].alternativas[3], "Adio o despertador e comeco tarde", 0, 1, 4);

    roteiros[0].questoes[2].codigo = 2;
    roteiros[0].questoes[2].categoria = 0;
    strcpy(roteiros[0].questoes[2].enunciado, "Qual periodo do dia voce sente maior produtividade?");
    adicionandoAlternativa(&roteiros[0].questoes[2].alternativas[0], "De manha, com energia renovada", 3, 5, 0);
    adicionandoAlternativa(&roteiros[0].questoes[2].alternativas[1], "A tarde, no ritmo do trabalho ou estudo", 2, 4, 8);
    adicionandoAlternativa(&roteiros[0].questoes[2].alternativas[2], "A noite, em um ambiente mais calmo", 2, 4, 9);
    adicionandoAlternativa(&roteiros[0].questoes[2].alternativas[3], "Nao tenho horario fixo de rendimento", 1, 1, 6);

    roteiros[0].questoes[3].codigo = 3;
    roteiros[0].questoes[3].categoria = 2;
    strcpy(roteiros[0].questoes[3].enunciado, "Como voce organiza as suas tarefas da rotina?");
    adicionandoAlternativa(&roteiros[0].questoes[3].alternativas[0], "Defino prioridades e sigo um plano", 3, 5, 8);
    adicionandoAlternativa(&roteiros[0].questoes[3].alternativas[1], "Anoto o que preciso fazer e avanco aos poucos", 2, 4, 0);
    adicionandoAlternativa(&roteiros[0].questoes[3].alternativas[2], "Resolvo conforme a urgencia do momento", 1, 2, 9);
    adicionandoAlternativa(&roteiros[0].questoes[3].alternativas[3], "Deixo para organizar apenas perto do prazo", 0, 1, 2);

    roteiros[0].questoes[4].codigo = 4;
    roteiros[0].questoes[4].categoria = 1;
    strcpy(roteiros[0].questoes[4].enunciado, "Quando uma tarefa exige mais esforco, o que voce faz?");
    adicionandoAlternativa(&roteiros[0].questoes[4].alternativas[0], "Divido em etapas e sigo ate concluir", 3, 5, 9);
    adicionandoAlternativa(&roteiros[0].questoes[4].alternativas[1], "Faco uma pausa curta e volto ao foco", 2, 3, 6);
    adicionandoAlternativa(&roteiros[0].questoes[4].alternativas[2], "Troco por outra atividade produtiva", 2, 3, 1);
    adicionandoAlternativa(&roteiros[0].questoes[4].alternativas[3], "Perco o ritmo e vou jogar ou ver videos", 0, 2, 4);

    roteiros[0].questoes[5].codigo = 5;
    roteiros[0].questoes[5].categoria = 0;
    strcpy(roteiros[0].questoes[5].enunciado, "Como voce reage a distracoes durante o dia?");
    adicionandoAlternativa(&roteiros[0].questoes[5].alternativas[0], "Bloqueio distracoes e retomo o foco", 3, 5, 0);
    adicionandoAlternativa(&roteiros[0].questoes[5].alternativas[1], "Respiro, ajusto o ritmo e continuo", 2, 3, 5);
    adicionandoAlternativa(&roteiros[0].questoes[5].alternativas[2], "Converso rapido com alguem e volto", 1, 2, 7);
    adicionandoAlternativa(&roteiros[0].questoes[5].alternativas[3], "Acabo passando horas em telas ou jogos", 0, 4, 2);

    roteiros[0].questoes[6].codigo = 6;
    roteiros[0].questoes[6].categoria = 4;
    strcpy(roteiros[0].questoes[6].enunciado, "Como voce lida com prazos e metas diarias?");
    adicionandoAlternativa(&roteiros[0].questoes[6].alternativas[0], "Planejo margem para entregar antes do prazo", 3, 5, 8);
    adicionandoAlternativa(&roteiros[0].questoes[6].alternativas[1], "Cumpro o combinado dentro do tempo previsto", 2, 4, 0);
    adicionandoAlternativa(&roteiros[0].questoes[6].alternativas[2], "Rendo mais quando o prazo esta apertado", 1, 2, 9);
    adicionandoAlternativa(&roteiros[0].questoes[6].alternativas[3], "Costumo atrasar ou deixar para depois", 0, 1, 4);

    roteiros[0].questoes[7].codigo = 7;
    roteiros[0].questoes[7].categoria = 0;
    strcpy(roteiros[0].questoes[7].enunciado, "Qual e o seu habito nos finais de semana?");
    adicionandoAlternativa(&roteiros[0].questoes[7].alternativas[0], "Avanco em projetos pessoais ou estudos", 3, 5, 9);
    adicionandoAlternativa(&roteiros[0].questoes[7].alternativas[1], "Pratico exercicios e cuido do bem-estar", 2, 5, 5);
    adicionandoAlternativa(&roteiros[0].questoes[7].alternativas[2], "Encontro amigos e saio da rotina", 2, 4, 7);
    adicionandoAlternativa(&roteiros[0].questoes[7].alternativas[3], "Descanso o maximo possivel sem planos", 1, 4, 6);

    roteiros[0].questoes[8].codigo = 8;
    roteiros[0].questoes[8].categoria = 1;
    strcpy(roteiros[0].questoes[8].enunciado, "Como anda a sua constancia nos habitos da semana?");
    adicionandoAlternativa(&roteiros[0].questoes[8].alternativas[0], "Mantenho constancia na maior parte dos dias", 3, 5, 5);
    adicionandoAlternativa(&roteiros[0].questoes[8].alternativas[1], "Tenho bons dias e outros mais lentos", 2, 3, 3);
    adicionandoAlternativa(&roteiros[0].questoes[8].alternativas[2], "Dependo muito do meu humor no dia", 1, 2, 7);
    adicionandoAlternativa(&roteiros[0].questoes[8].alternativas[3], "Comeco animado mas perco o ritmo rapido", 0, 1, 2);

    roteiros[0].questoes[9].codigo = 9;
    roteiros[0].questoes[9].categoria = 4;
    strcpy(roteiros[0].questoes[9].enunciado, "O que costuma fazer ao encerrar o dia?");
    adicionandoAlternativa(&roteiros[0].questoes[9].alternativas[0], "Organizo o proximo dia para ter clareza", 3, 5, 8);
    adicionandoAlternativa(&roteiros[0].questoes[9].alternativas[1], "Leio ou reviso o que aprendi no dia", 2, 4, 3);
    adicionandoAlternativa(&roteiros[0].questoes[9].alternativas[2], "Relaxo vendo videos, jogando ou conversando", 1, 3, 4);
    adicionandoAlternativa(&roteiros[0].questoes[9].alternativas[3], "Fico conectado ate tarde sem perceber a hora", 0, 3, 2);

    roteiros[1].questoes[0].codigo = 0;
    roteiros[1].questoes[0].categoria = 1;
    strcpy(roteiros[1].questoes[0].enunciado, "Quando um problema nao resolve de primeira, o que voce faz?");
    adicionandoAlternativa(&roteiros[1].questoes[0].alternativas[0], "Testo outras abordagens ate descobrir a causa", 3, 5, 1);
    adicionandoAlternativa(&roteiros[1].questoes[0].alternativas[1], "Pesquiso documentacao ou materiais de estudo", 3, 5, 0);
    adicionandoAlternativa(&roteiros[1].questoes[0].alternativas[2], "Peco ajuda ou troco ideias com alguem", 2, 3, 7);
    adicionandoAlternativa(&roteiros[1].questoes[0].alternativas[3], "Desisto na hora e vou fazer outra coisa", 0, 1, 2);

    roteiros[1].questoes[1].codigo = 1;
    roteiros[1].questoes[1].categoria = 1;
    strcpy(roteiros[1].questoes[1].enunciado, "Como voce reage quando um projeto demora mais que o esperado?");
    adicionandoAlternativa(&roteiros[1].questoes[1].alternativas[0], "Ajusto o cronograma e sigo firme ate o fim", 3, 5, 9);
    adicionandoAlternativa(&roteiros[1].questoes[1].alternativas[1], "Mantenho o ritmo diario sem perder o foco", 3, 5, 8);
    adicionandoAlternativa(&roteiros[1].questoes[1].alternativas[2], "Faco uma pausa para esfriar a cabeca e volto", 2, 3, 6);
    adicionandoAlternativa(&roteiros[1].questoes[1].alternativas[3], "Perco a motivacao e deixo o projeto parado", 0, 1, 4);

    roteiros[1].questoes[2].codigo = 2;
    roteiros[1].questoes[2].categoria = 1;
    strcpy(roteiros[1].questoes[2].enunciado, "Ao errar em uma tarefa importante, qual e a sua postura?");
    adicionandoAlternativa(&roteiros[1].questoes[2].alternativas[0], "Analiso o erro para nao repetir e refaco", 3, 5, 0);
    adicionandoAlternativa(&roteiros[1].questoes[2].alternativas[1], "Corrijo o ponto falho com calma e sigo", 2, 4, 1);
    adicionandoAlternativa(&roteiros[1].questoes[2].alternativas[2], "Comento com alguem para aliviar a tensao", 1, 2, 7);
    adicionandoAlternativa(&roteiros[1].questoes[2].alternativas[3], "Fico frustrado e evito mexer nisso de novo", 0, 1, 6);

    roteiros[1].questoes[3].codigo = 3;
    roteiros[1].questoes[3].categoria = 1;
    strcpy(roteiros[1].questoes[3].enunciado, "O que ajuda voce a continuar quando bate o cansaco?");
    adicionandoAlternativa(&roteiros[1].questoes[3].alternativas[0], "Lembrar do objetivo final da meta", 3, 4, 9);
    adicionandoAlternativa(&roteiros[1].questoes[3].alternativas[1], "Fazer um alongamento ou exercicio rapido", 2, 4, 5);
    adicionandoAlternativa(&roteiros[1].questoes[3].alternativas[2], "Tirar um descanso curto e bem definido", 2, 3, 6);
    adicionandoAlternativa(&roteiros[1].questoes[3].alternativas[3], "Assistir videos sem limite de tempo", 0, 3, 4);

    roteiros[1].questoes[4].codigo = 4;
    roteiros[1].questoes[4].categoria = 0;
    strcpy(roteiros[1].questoes[4].enunciado, "Como voce lida com conteudos ou habilidades dificeis?");
    adicionandoAlternativa(&roteiros[1].questoes[4].alternativas[0], "Pratico todos os dias um pouco ate fixar", 3, 5, 1);
    adicionandoAlternativa(&roteiros[1].questoes[4].alternativas[1], "Leio exemplos e resumo os conceitos chave", 3, 5, 3);
    adicionandoAlternativa(&roteiros[1].questoes[4].alternativas[2], "Estudo em grupo ou discuto com colegas", 2, 3, 7);
    adicionandoAlternativa(&roteiros[1].questoes[4].alternativas[3], "Adio o estudo ate a vespera da prova", 0, 1, 2);

    roteiros[1].questoes[5].codigo = 5;
    roteiros[1].questoes[5].categoria = 4;
    strcpy(roteiros[1].questoes[5].enunciado, "Quando um plano da errado no meio do caminho, o que voce faz?");
    adicionandoAlternativa(&roteiros[1].questoes[5].alternativas[0], "Reavalio as opcoes e crio um novo plano", 3, 4, 8);
    adicionandoAlternativa(&roteiros[1].questoes[5].alternativas[1], "Mantenho o que funciona e mudo apenas o necessario", 2, 4, 9);
    adicionandoAlternativa(&roteiros[1].questoes[5].alternativas[2], "Peco orientacao antes de tomar outro rumo", 2, 3, 0);
    adicionandoAlternativa(&roteiros[1].questoes[5].alternativas[3], "Fico indeciso e deixo o tempo passar", 0, 1, 4);

    roteiros[1].questoes[6].codigo = 6;
    roteiros[1].questoes[6].categoria = 1;
    strcpy(roteiros[1].questoes[6].enunciado, "Com que frequencia voce termina o que comeca?");
    adicionandoAlternativa(&roteiros[1].questoes[6].alternativas[0], "Quase sempre, mesmo que leve mais tempo", 3, 5, 9);
    adicionandoAlternativa(&roteiros[1].questoes[6].alternativas[1], "Na maioria das vezes em coisas obrigatorias", 2, 4, 8);
    adicionandoAlternativa(&roteiros[1].questoes[6].alternativas[2], "As vezes, quando o interesse se mantem", 1, 3, 1);
    adicionandoAlternativa(&roteiros[1].questoes[6].alternativas[3], "Raramente, costumo comecar varias coisas", 0, 1, 2);

    roteiros[1].questoes[7].codigo = 7;
    roteiros[1].questoes[7].categoria = 1;
    strcpy(roteiros[1].questoes[7].enunciado, "Como voce enfrenta dias com muitas pendencias acumuladas?");
    adicionandoAlternativa(&roteiros[1].questoes[7].alternativas[0], "Encaro uma por uma com foco e disciplina", 3, 5, 8);
    adicionandoAlternativa(&roteiros[1].questoes[7].alternativas[1], "Comeco pelas mais simples para ganhar impulso", 2, 4, 0);
    adicionandoAlternativa(&roteiros[1].questoes[7].alternativas[2], "Converso com alguem para organizar ideias", 1, 2, 7);
    adicionandoAlternativa(&roteiros[1].questoes[7].alternativas[3], "Sinto sobrecarga e acabo fugindo para jogos", 0, 2, 2);

    roteiros[1].questoes[8].codigo = 8;
    roteiros[1].questoes[8].categoria = 2;
    strcpy(roteiros[1].questoes[8].enunciado, "Durante uma fase puxada, o que voce costuma manter?");
    adicionandoAlternativa(&roteiros[1].questoes[8].alternativas[0], "Minha rotina basica de horarios e metas", 3, 5, 8);
    adicionandoAlternativa(&roteiros[1].questoes[8].alternativas[1], "Minha leitura ou estudo diario mesmo curto", 3, 4, 3);
    adicionandoAlternativa(&roteiros[1].questoes[8].alternativas[2], "Minha atividade fisica para aliviar a mente", 2, 4, 5);
    adicionandoAlternativa(&roteiros[1].questoes[8].alternativas[3], "Nada, deixo a rotina baguncar ate passar", 0, 1, 6);

    roteiros[1].questoes[9].codigo = 9;
    roteiros[1].questoes[9].categoria = 1;
    strcpy(roteiros[1].questoes[9].enunciado, "O que define a sua persistencia nos seus objetivos?");
    adicionandoAlternativa(&roteiros[1].questoes[9].alternativas[0], "Constancia diaria mesmo sem aplausos", 3, 5, 9);
    adicionandoAlternativa(&roteiros[1].questoes[9].alternativas[1], "Vontade de aprender e evoluir continuamente", 3, 5, 0);
    adicionandoAlternativa(&roteiros[1].questoes[9].alternativas[2], "Apoio e troca com pessoas proximas", 2, 3, 7);
    adicionandoAlternativa(&roteiros[1].questoes[9].alternativas[3], "Dependencia de motivacao repentina", 0, 1, 4);

    roteiros[2].questoes[0].codigo = 0;
    roteiros[2].questoes[0].categoria = 2;
    strcpy(roteiros[2].questoes[0].enunciado, "Como costuma estar o seu espaco de estudo ou trabalho?");
    adicionandoAlternativa(&roteiros[2].questoes[0].alternativas[0], "Limpo, organizado e com o que preciso a mao", 3, 5, 8);
    adicionandoAlternativa(&roteiros[2].questoes[0].alternativas[1], "Organizado no essencial, com alguns itens", 2, 4, 1);
    adicionandoAlternativa(&roteiros[2].questoes[0].alternativas[2], "Baguncado, mas eu sei onde esta cada coisa", 1, 2, 9);
    adicionandoAlternativa(&roteiros[2].questoes[0].alternativas[3], "Desorganizado e dificil de achar o que quero", 0, 1, 2);

    roteiros[2].questoes[1].codigo = 1;
    roteiros[2].questoes[1].categoria = 2;
    strcpy(roteiros[2].questoes[1].enunciado, "Como voce guarda arquivos, codigos ou anotacoes?");
    adicionandoAlternativa(&roteiros[2].questoes[1].alternativas[0], "Em pastas nomeadas, repositorios ou notas", 3, 5, 1);
    adicionandoAlternativa(&roteiros[2].questoes[1].alternativas[1], "Em cadernos ou documentos separados por tema", 3, 4, 3);
    adicionandoAlternativa(&roteiros[2].questoes[1].alternativas[2], "Em varios lugares e renomeio depois", 1, 2, 0);
    adicionandoAlternativa(&roteiros[2].questoes[1].alternativas[3], "Tudo solto na area de trabalho ou downloads", 0, 1, 4);

    roteiros[2].questoes[2].codigo = 2;
    roteiros[2].questoes[2].categoria = 2;
    strcpy(roteiros[2].questoes[2].enunciado, "Como voce planeja a sua semana?");
    adicionandoAlternativa(&roteiros[2].questoes[2].alternativas[0], "Separo dias e blocos para cada compromisso", 3, 5, 8);
    adicionandoAlternativa(&roteiros[2].questoes[2].alternativas[1], "Listo prioridades e deixo flexibilidade", 2, 4, 9);
    adicionandoAlternativa(&roteiros[2].questoes[2].alternativas[2], "Vou decidindo conforme os convites e demandas", 1, 2, 7);
    adicionandoAlternativa(&roteiros[2].questoes[2].alternativas[3], "Nao planejo a semana com antecedencia", 0, 1, 6);

    roteiros[2].questoes[3].codigo = 3;
    roteiros[2].questoes[3].categoria = 2;
    strcpy(roteiros[2].questoes[3].enunciado, "Quando tem varias tarefas ao mesmo tempo, o que faz?");
    adicionandoAlternativa(&roteiros[2].questoes[3].alternativas[0], "Ordeno por importancia e urgencia", 3, 5, 8);
    adicionandoAlternativa(&roteiros[2].questoes[3].alternativas[1], "Faco uma lista curta do que da para cumprir hoje", 3, 4, 0);
    adicionandoAlternativa(&roteiros[2].questoes[3].alternativas[2], "Pulso de uma tarefa para outra conforme o animo", 1, 2, 2);
    adicionandoAlternativa(&roteiros[2].questoes[3].alternativas[3], "Travo sem saber por onde comecar", 0, 1, 4);

    roteiros[2].questoes[4].codigo = 4;
    roteiros[2].questoes[4].categoria = 2;
    strcpy(roteiros[2].questoes[4].enunciado, "Qual e a sua relacao com horarios e pontualidade?");
    adicionandoAlternativa(&roteiros[2].questoes[4].alternativas[0], "Costumo chegar antes ou na hora certa", 3, 5, 8);
    adicionandoAlternativa(&roteiros[2].questoes[4].alternativas[1], "Calculo o deslocamento para nao atrasar", 2, 3, 5);
    adicionandoAlternativa(&roteiros[2].questoes[4].alternativas[2], "As vezes calculo mal o tempo e corro", 1, 2, 7);
    adicionandoAlternativa(&roteiros[2].questoes[4].alternativas[3], "Frequentemente saio atrasado de casa", 0, 1, 6);

    roteiros[2].questoes[5].codigo = 5;
    roteiros[2].questoes[5].categoria = 0;
    strcpy(roteiros[2].questoes[5].enunciado, "Como a organizacao influencia a sua produtividade?");
    adicionandoAlternativa(&roteiros[2].questoes[5].alternativas[0], "Rendo muito mais quando tudo esta claro", 3, 5, 0);
    adicionandoAlternativa(&roteiros[2].questoes[5].alternativas[1], "Economizo tempo e evito esquecimentos", 3, 5, 1);
    adicionandoAlternativa(&roteiros[2].questoes[5].alternativas[2], "Ajuda, mas nao ligo para pequenos detalhes", 2, 3, 9);
    adicionandoAlternativa(&roteiros[2].questoes[5].alternativas[3], "Acho excesso de organizacao cansativo", 1, 1, 6);

    roteiros[2].questoes[6].codigo = 6;
    roteiros[2].questoes[6].categoria = 2;
    strcpy(roteiros[2].questoes[6].enunciado, "Como voce lida com compromissos recorrentes (aulas, treinos, trabalho)?");
    adicionandoAlternativa(&roteiros[2].questoes[6].alternativas[0], "Sigo com regularidade e preparo o que preciso", 3, 5, 5);
    adicionandoAlternativa(&roteiros[2].questoes[6].alternativas[1], "Mantenho registro de horarios e entregas", 3, 5, 8);
    adicionandoAlternativa(&roteiros[2].questoes[6].alternativas[2], "Vou levando e ajusto quando precisa", 2, 3, 0);
    adicionandoAlternativa(&roteiros[2].questoes[6].alternativas[3], "Esqueco detalhes ou perco o ritmo facil", 0, 1, 4);

    roteiros[2].questoes[7].codigo = 7;
    roteiros[2].questoes[7].categoria = 2;
    strcpy(roteiros[2].questoes[7].enunciado, "O que voce faz quando percebe que sua rotina desandou?");
    adicionandoAlternativa(&roteiros[2].questoes[7].alternativas[0], "Reorganizo as prioridades e retomo o plano", 3, 4, 8);
    adicionandoAlternativa(&roteiros[2].questoes[7].alternativas[1], "Escolho uma meta simples para recomecar hoje", 2, 4, 3);
    adicionandoAlternativa(&roteiros[2].questoes[7].alternativas[2], "Descanso um pouco para recarregar as energias", 2, 3, 6);
    adicionandoAlternativa(&roteiros[2].questoes[7].alternativas[3], "Ignoro e continuo sem rumo definido", 0, 1, 2);

    roteiros[2].questoes[8].codigo = 8;
    roteiros[2].questoes[8].categoria = 4;
    strcpy(roteiros[2].questoes[8].enunciado, "Antes de iniciar um projeto pessoal, o que voce costuma fazer?");
    adicionandoAlternativa(&roteiros[2].questoes[8].alternativas[0], "Estruturo o escopo e os primeiros passos", 3, 5, 9);
    adicionandoAlternativa(&roteiros[2].questoes[8].alternativas[1], "Pesquiso referencias e ideias similares", 3, 4, 1);
    adicionandoAlternativa(&roteiros[2].questoes[8].alternativas[2], "Ja comeco testando na pratica e ajusto depois", 2, 4, 0);
    adicionandoAlternativa(&roteiros[2].questoes[8].alternativas[3], "Apenas imagino mas nao tiro do papel", 0, 1, 4);

    roteiros[2].questoes[9].codigo = 9;
    roteiros[2].questoes[9].categoria = 2;
    strcpy(roteiros[2].questoes[9].enunciado, "Qual frase melhor descreve o seu nivel de organizacao?");
    adicionandoAlternativa(&roteiros[2].questoes[9].alternativas[0], "Estruturado, metodico e atento aos prazos", 3, 5, 8);
    adicionandoAlternativa(&roteiros[2].questoes[9].alternativas[1], "Pratico, com organizacao funcional no dia a dia", 3, 4, 9);
    adicionandoAlternativa(&roteiros[2].questoes[9].alternativas[2], "Espontaneo, organizo quando necessario", 2, 2, 7);
    adicionandoAlternativa(&roteiros[2].questoes[9].alternativas[3], "Improvisado, quase sem planejamento", 0, 1, 2);

    roteiros[3].questoes[0].codigo = 0;
    roteiros[3].questoes[0].categoria = 3;
    strcpy(roteiros[3].questoes[0].enunciado, "Como voce recarrega suas energias apos um dia cheio?");
    adicionandoAlternativa(&roteiros[3].questoes[0].alternativas[0], "Conversando e saindo com amigos ou familia", 3, 5, 7);
    adicionandoAlternativa(&roteiros[3].questoes[0].alternativas[1], "Praticando esporte ou atividade em grupo", 3, 5, 5);
    adicionandoAlternativa(&roteiros[3].questoes[0].alternativas[2], "Ficando sozinho em casa em silencio", 1, 4, 6);
    adicionandoAlternativa(&roteiros[3].questoes[0].alternativas[3], "Jogando ou vendo conteudos sozinho", 0, 4, 2);

    roteiros[3].questoes[1].codigo = 1;
    roteiros[3].questoes[1].categoria = 3;
    strcpy(roteiros[3].questoes[1].enunciado, "Em trabalhos ou projetos em grupo, qual costuma ser o seu papel?");
    adicionandoAlternativa(&roteiros[3].questoes[1].alternativas[0], "Organizo tarefas, prazos e comunico a equipe", 3, 4, 8);
    adicionandoAlternativa(&roteiros[3].questoes[1].alternativas[1], "Cuido da parte tecnica, pesquisa ou codigo", 2, 5, 1);
    adicionandoAlternativa(&roteiros[3].questoes[1].alternativas[2], "Ajudo a manter o clima leve e integrado", 3, 4, 7);
    adicionandoAlternativa(&roteiros[3].questoes[1].alternativas[3], "Prefiro fazer minha parte isolado e sem reunioes", 0, 3, 0);

    roteiros[3].questoes[2].codigo = 2;
    roteiros[3].questoes[2].categoria = 3;
    strcpy(roteiros[3].questoes[2].enunciado, "Como voce se sente ao conhecer pessoas novas?");
    adicionandoAlternativa(&roteiros[3].questoes[2].alternativas[0], "A vontade e curioso para trocar experiencias", 3, 5, 7);
    adicionandoAlternativa(&roteiros[3].questoes[2].alternativas[1], "Amigavel, mas comeco conversando aos poucos", 2, 4, 7);
    adicionandoAlternativa(&roteiros[3].questoes[2].alternativas[2], "Reservado no inicio, mas solto com intimidade", 1, 2, 6);
    adicionandoAlternativa(&roteiros[3].questoes[2].alternativas[3], "Prefiro evitar interacoes longas com desconhecidos", 0, 3, 3);

    roteiros[3].questoes[3].codigo = 3;
    roteiros[3].questoes[3].categoria = 3;
    strcpy(roteiros[3].questoes[3].enunciado, "Quando surge um convite para sair no fim de semana, voce:");
    adicionandoAlternativa(&roteiros[3].questoes[3].alternativas[0], "Aceita quase sempre para socializar", 3, 5, 7);
    adicionandoAlternativa(&roteiros[3].questoes[3].alternativas[1], "Avalia o cansaco e combina se der certo", 2, 3, 5);
    adicionandoAlternativa(&roteiros[3].questoes[3].alternativas[2], "Prefere convites tranquilos ou em pequeno grupo", 2, 3, 6);
    adicionandoAlternativa(&roteiros[3].questoes[3].alternativas[3], "Costuma recusar para focar em projetos ou descanso", 0, 4, 9);

    roteiros[3].questoes[4].codigo = 4;
    roteiros[3].questoes[4].categoria = 3;
    strcpy(roteiros[3].questoes[4].enunciado, "Como voce costuma compartilhar o que esta aprendendo ou criando?");
    adicionandoAlternativa(&roteiros[3].questoes[4].alternativas[0], "Mostro para amigos, colegas ou comunidades", 3, 4, 1);
    adicionandoAlternativa(&roteiros[3].questoes[4].alternativas[1], "Debato ideias em conversas e estudos", 3, 4, 0);
    adicionandoAlternativa(&roteiros[3].questoes[4].alternativas[2], "Guardo para mim ate ficar bem maduro", 1, 3, 9);
    adicionandoAlternativa(&roteiros[3].questoes[4].alternativas[3], "Raramente compartilho o que estou fazendo", 0, 2, 3);

    roteiros[3].questoes[5].codigo = 5;
    roteiros[3].questoes[5].categoria = 4;
    strcpy(roteiros[3].questoes[5].enunciado, "Diante de um desentendimento em equipe, qual e a sua atitude?");
    adicionandoAlternativa(&roteiros[3].questoes[5].alternativas[0], "Converso com clareza para alinhar o objetivo", 3, 4, 7);
    adicionandoAlternativa(&roteiros[3].questoes[5].alternativas[1], "Escuto os lados e busco uma solucao pratica", 3, 4, 8);
    adicionandoAlternativa(&roteiros[3].questoes[5].alternativas[2], "Mantenho a calma e evito discussao quente", 2, 2, 6);
    adicionandoAlternativa(&roteiros[3].questoes[5].alternativas[3], "Me afasto e prefiro resolver sozinho", 1, 2, 0);

    roteiros[3].questoes[6].codigo = 6;
    roteiros[3].questoes[6].categoria = 3;
    strcpy(roteiros[3].questoes[6].enunciado, "Qual tipo de conversa mais prende a sua atencao?");
    adicionandoAlternativa(&roteiros[3].questoes[6].alternativas[0], "Projetos, tecnologia, carreira e ideias", 2, 5, 1);
    adicionandoAlternativa(&roteiros[3].questoes[6].alternativas[1], "Livros, historias, ciencia ou curiosidades", 2, 4, 3);
    adicionandoAlternativa(&roteiros[3].questoes[6].alternativas[2], "Esportes, lazer, jogos e entretenimento", 2, 4, 2);
    adicionandoAlternativa(&roteiros[3].questoes[6].alternativas[3], "Papo leve sobre o dia a dia e novidades", 3, 4, 7);

    roteiros[3].questoes[7].codigo = 7;
    roteiros[3].questoes[7].categoria = 3;
    strcpy(roteiros[3].questoes[7].enunciado, "Como voce lida com mensagens e chamadas ao longo do dia?");
    adicionandoAlternativa(&roteiros[3].questoes[7].alternativas[0], "Respondo quando posso sem perder o foco", 2, 3, 8);
    adicionandoAlternativa(&roteiros[3].questoes[7].alternativas[1], "Respondo rapido para manter contato proximo", 3, 5, 7);
    adicionandoAlternativa(&roteiros[3].questoes[7].alternativas[2], "Deixo para responder em horarios livres", 1, 2, 6);
    adicionandoAlternativa(&roteiros[3].questoes[7].alternativas[3], "Demoro horas ou dias para responder", 0, 1, 4);

    roteiros[3].questoes[8].codigo = 8;
    roteiros[3].questoes[8].categoria = 1;
    strcpy(roteiros[3].questoes[8].enunciado, "Quando um amigo precisa de ajuda em algo dificil, voce:");
    adicionandoAlternativa(&roteiros[3].questoes[8].alternativas[0], "Apoia de forma pratica e acompanha ate resolver", 3, 5, 7);
    adicionandoAlternativa(&roteiros[3].questoes[8].alternativas[1], "Ajuda com estudo, explicacao ou mao na massa", 3, 4, 0);
    adicionandoAlternativa(&roteiros[3].questoes[8].alternativas[2], "Ouve com atencao e da conselhos", 2, 3, 3);
    adicionandoAlternativa(&roteiros[3].questoes[8].alternativas[3], "Ajuda apenas se tiver sobra total de tempo", 0, 1, 6);

    roteiros[3].questoes[9].codigo = 9;
    roteiros[3].questoes[9].categoria = 3;
    strcpy(roteiros[3].questoes[9].enunciado, "Como voce equilibraria vida social e metas pessoais?");
    adicionandoAlternativa(&roteiros[3].questoes[9].alternativas[0], "Reservando momentos certos para cada um", 3, 4, 8);
    adicionandoAlternativa(&roteiros[3].questoes[9].alternativas[1], "Unindo pessoas aos meus estudos e projetos", 3, 5, 9);
    adicionandoAlternativa(&roteiros[3].questoes[9].alternativas[2], "Priorizando o descanso e o convivio leve", 2, 4, 7);
    adicionandoAlternativa(&roteiros[3].questoes[9].alternativas[3], "Focando mais no que da vontade na hora", 0, 2, 2);

    roteiros[4].questoes[0].codigo = 0;
    roteiros[4].questoes[0].categoria = 0;
    strcpy(roteiros[4].questoes[0].enunciado, "Entre essas atividades, qual atrai mais o seu interesse hoje?");
    adicionandoAlternativa(&roteiros[4].questoes[0].alternativas[0], "Criar sistemas, scripts ou resolver logica", 3, 5, 1);
    adicionandoAlternativa(&roteiros[4].questoes[0].alternativas[1], "Aprofundar conhecimentos ou ler livros", 3, 5, 3);
    adicionandoAlternativa(&roteiros[4].questoes[0].alternativas[2], "Treinar, correr ou movimentar o corpo", 3, 5, 5);
    adicionandoAlternativa(&roteiros[4].questoes[0].alternativas[3], "Jogar partidas ou assistir videos", 1, 4, 2);

    roteiros[4].questoes[1].codigo = 1;
    roteiros[4].questoes[1].categoria = 0;
    strcpy(roteiros[4].questoes[1].enunciado, "Qual tipo de leitura ou conteudo voce consome mais?");
    adicionandoAlternativa(&roteiros[4].questoes[1].alternativas[0], "Tecnologia, programacao e produtividade", 3, 5, 1);
    adicionandoAlternativa(&roteiros[4].questoes[1].alternativas[1], "Artigos, livros tecnicos ou educacionais", 3, 5, 0);
    adicionandoAlternativa(&roteiros[4].questoes[1].alternativas[2], "Ficcao, filosofia, historia ou cultura", 2, 4, 3);
    adicionandoAlternativa(&roteiros[4].questoes[1].alternativas[3], "Entretenimento, games, memes e vlogs", 1, 4, 4);

    roteiros[4].questoes[2].codigo = 2;
    roteiros[4].questoes[2].categoria = 1;
    strcpy(roteiros[4].questoes[2].enunciado, "O que motiva voce a iniciar um projeto proprio?");
    adicionandoAlternativa(&roteiros[4].questoes[2].alternativas[0], "Construir algo util e ver funcionando", 3, 5, 9);
    adicionandoAlternativa(&roteiros[4].questoes[2].alternativas[1], "Aprender uma ferramenta ou linguagem nova", 3, 5, 1);
    adicionandoAlternativa(&roteiros[4].questoes[2].alternativas[2], "Resolver um problema real do meu dia a dia", 3, 4, 8);
    adicionandoAlternativa(&roteiros[4].questoes[2].alternativas[3], "Apenas curiosidade passageira", 0, 2, 4);

    roteiros[4].questoes[3].codigo = 3;
    roteiros[4].questoes[3].categoria = 0;
    strcpy(roteiros[4].questoes[3].enunciado, "Como voce costuma relaxar apos estudar ou trabalhar?");
    adicionandoAlternativa(&roteiros[4].questoes[3].alternativas[0], "Fazendo atividade fisica ou caminhando", 3, 4, 5);
    adicionandoAlternativa(&roteiros[4].questoes[3].alternativas[1], "Lendo algo leve ou ouvindo musica calma", 2, 4, 3);
    adicionandoAlternativa(&roteiros[4].questoes[3].alternativas[2], "Conversando com amigos ou familia", 2, 4, 7);
    adicionandoAlternativa(&roteiros[4].questoes[3].alternativas[3], "Jogando ou maratonando videos", 1, 4, 2);

    roteiros[4].questoes[4].codigo = 4;
    roteiros[4].questoes[4].categoria = 2;
    strcpy(roteiros[4].questoes[4].enunciado, "Qual ambiente favorece mais a sua concentracao?");
    adicionandoAlternativa(&roteiros[4].questoes[4].alternativas[0], "Silencioso e organizado, sem interrupcoes", 3, 5, 0);
    adicionandoAlternativa(&roteiros[4].questoes[4].alternativas[1], "Com musica instrumental ou som ambiente", 2, 4, 1);
    adicionandoAlternativa(&roteiros[4].questoes[4].alternativas[2], "Compartilhado com pessoas focadas", 2, 3, 8);
    adicionandoAlternativa(&roteiros[4].questoes[4].alternativas[3], "Qualquer lugar, desde que eu tenha animo", 0, 1, 6);

    roteiros[4].questoes[5].codigo = 5;
    roteiros[4].questoes[5].categoria = 3;
    strcpy(roteiros[4].questoes[5].enunciado, "Em um dia livre inteiro, qual seria a sua combinacao ideal?");
    adicionandoAlternativa(&roteiros[4].questoes[5].alternativas[0], "Um pouco de projeto pessoal e encontro com amigos", 3, 5, 9);
    adicionandoAlternativa(&roteiros[4].questoes[5].alternativas[1], "Exercicio pela manha, leitura e descanso", 2, 4, 5);
    adicionandoAlternativa(&roteiros[4].questoes[5].alternativas[2], "Estudar algo novo e jogar no fim do dia", 1, 4, 0);
    adicionandoAlternativa(&roteiros[4].questoes[5].alternativas[3], "Dormir ate tarde, jogar e ver videos", 0, 4, 2);

    roteiros[4].questoes[6].codigo = 6;
    roteiros[4].questoes[6].categoria = 4;
    strcpy(roteiros[4].questoes[6].enunciado, "Ao escolher uma nova atividade para o dia a dia, voce prioriza:");
    adicionandoAlternativa(&roteiros[4].questoes[6].alternativas[0], "Crescimento pessoal e ganho de habilidade", 3, 5, 0);
    adicionandoAlternativa(&roteiros[4].questoes[6].alternativas[1], "Saude, energia e disposicao fisica", 3, 5, 5);
    adicionandoAlternativa(&roteiros[4].questoes[6].alternativas[2], "Conexao com outras pessoas", 2, 4, 7);
    adicionandoAlternativa(&roteiros[4].questoes[6].alternativas[3], "Diversao imediata e sem esforco", 0, 3, 4);

    roteiros[4].questoes[7].codigo = 7;
    roteiros[4].questoes[7].categoria = 0;
    strcpy(roteiros[4].questoes[7].enunciado, "Como voce costuma usar o computador ou celular no tempo livre?");
    adicionandoAlternativa(&roteiros[4].questoes[7].alternativas[0], "Programando, praticando exercicios ou estudando", 3, 5, 1);
    adicionandoAlternativa(&roteiros[4].questoes[7].alternativas[1], "Organizando projetos, notas ou leituras", 3, 5, 9);
    adicionandoAlternativa(&roteiros[4].questoes[7].alternativas[2], "Conversando com amigos ou participando de grupos", 2, 4, 7);
    adicionandoAlternativa(&roteiros[4].questoes[7].alternativas[3], "Jogando ou rolando feed de videos", 1, 4, 2);

    roteiros[4].questoes[8].codigo = 8;
    roteiros[4].questoes[8].categoria = 1;
    strcpy(roteiros[4].questoes[8].enunciado, "Qual habito voce gostaria de fortalecer mais este mes?");
    adicionandoAlternativa(&roteiros[4].questoes[8].alternativas[0], "Estudar ou programar com mais constancia", 3, 5, 1);
    adicionandoAlternativa(&roteiros[4].questoes[8].alternativas[1], "Manter regularidade nas atividades fisicas", 3, 5, 5);
    adicionandoAlternativa(&roteiros[4].questoes[8].alternativas[2], "Ler mais livros e reduzir telas", 3, 5, 3);
    adicionandoAlternativa(&roteiros[4].questoes[8].alternativas[3], "Descansar melhor sem culpa", 1, 4, 6);

    roteiros[4].questoes[9].codigo = 9;
    roteiros[4].questoes[9].categoria = 4;
    strcpy(roteiros[4].questoes[9].enunciado, "O que mais pesa na hora de escolher o que fazer agora?");
    adicionandoAlternativa(&roteiros[4].questoes[9].alternativas[0], "O impacto que isso traz para meus objetivos", 3, 4, 8);
    adicionandoAlternativa(&roteiros[4].questoes[9].alternativas[1], "O quanto eu vou aprender com a experiencia", 3, 4, 0);
    adicionandoAlternativa(&roteiros[4].questoes[9].alternativas[2], "Meu nivel de energia fisica e mental no momento", 2, 3, 6);
    adicionandoAlternativa(&roteiros[4].questoes[9].alternativas[3], "A facilidade e rapidez de dar prazer", 0, 3, 4);

    roteiros[5].questoes[0].codigo = 0;
    roteiros[5].questoes[0].categoria = 4;
    strcpy(roteiros[5].questoes[0].enunciado, "Como voce costuma tomar decisoes importantes?");
    adicionandoAlternativa(&roteiros[5].questoes[0].alternativas[0], "Analiso pros, contras e consequencias a longo prazo", 3, 4, 8);
    adicionandoAlternativa(&roteiros[5].questoes[0].alternativas[1], "Busco informacoes e dados antes de escolher", 3, 4, 0);
    adicionandoAlternativa(&roteiros[5].questoes[0].alternativas[2], "Peco opiniao de pessoas de confianca", 2, 3, 7);
    adicionandoAlternativa(&roteiros[5].questoes[0].alternativas[3], "Decido no impulso da hora ou adio ao maximo", 0, 2, 4);

    roteiros[5].questoes[1].codigo = 1;
    roteiros[5].questoes[1].categoria = 4;
    strcpy(roteiros[5].questoes[1].enunciado, "Quando ha duas boas opcoes, o que voce faz?");
    adicionandoAlternativa(&roteiros[5].questoes[1].alternativas[0], "Escolho a que mais se alinha as minhas metas", 3, 5, 9);
    adicionandoAlternativa(&roteiros[5].questoes[1].alternativas[1], "Defino um criterio claro de desempate e sigo", 3, 4, 8);
    adicionandoAlternativa(&roteiros[5].questoes[1].alternativas[2], "Tento conciliar um pouco de cada uma", 2, 3, 1);
    adicionandoAlternativa(&roteiros[5].questoes[1].alternativas[3], "Fico em duvida e perco tempo pensando", 0, 1, 6);

    roteiros[5].questoes[2].codigo = 2;
    roteiros[5].questoes[2].categoria = 4;
    strcpy(roteiros[5].questoes[2].enunciado, "Como voce reage sob pressao ou tempo curto para decidir?");
    adicionandoAlternativa(&roteiros[5].questoes[2].alternativas[0], "Mantenho a calma e foco na acao mais viavel", 3, 4, 8);
    adicionandoAlternativa(&roteiros[5].questoes[2].alternativas[1], "Priorizo o essencial e descarto o secundario", 3, 4, 0);
    adicionandoAlternativa(&roteiros[5].questoes[2].alternativas[2], "Consulto alguem rapido para validar a escolha", 2, 2, 7);
    adicionandoAlternativa(&roteiros[5].questoes[2].alternativas[3], "Fico ansioso e tenho dificuldade de escolher", 0, 1, 2);

    roteiros[5].questoes[3].codigo = 3;
    roteiros[5].questoes[3].categoria = 4;
    strcpy(roteiros[5].questoes[3].enunciado, "Apos tomar uma decisao, qual e o seu comportamento?");
    adicionandoAlternativa(&roteiros[5].questoes[3].alternativas[0], "Assumo a responsabilidade e executo com foco", 3, 5, 9);
    adicionandoAlternativa(&roteiros[5].questoes[3].alternativas[1], "Acompanho os resultados e ajusto se preciso", 3, 4, 1);
    adicionandoAlternativa(&roteiros[5].questoes[3].alternativas[2], "As vezes fico pensando se outra seria melhor", 1, 2, 3);
    adicionandoAlternativa(&roteiros[5].questoes[3].alternativas[3], "Costumo voltar atras sem concluir nada", 0, 1, 4);

    roteiros[5].questoes[4].codigo = 4;
    roteiros[5].questoes[4].categoria = 2;
    strcpy(roteiros[5].questoes[4].enunciado, "Como voce avalia riscos antes de agir?");
    adicionandoAlternativa(&roteiros[5].questoes[4].alternativas[0], "Calculo o risco e preparo um plano de contingencia", 3, 4, 8);
    adicionandoAlternativa(&roteiros[5].questoes[4].alternativas[1], "Testo em pequena escala antes de apostar alto", 3, 4, 1);
    adicionandoAlternativa(&roteiros[5].questoes[4].alternativas[2], "Vou com cautela e observo o cenario", 2, 3, 0);
    adicionandoAlternativa(&roteiros[5].questoes[4].alternativas[3], "Nao avalio riscos e deixo acontecer", 0, 1, 2);

    roteiros[5].questoes[5].codigo = 5;
    roteiros[5].questoes[5].categoria = 4;
    strcpy(roteiros[5].questoes[5].enunciado, "Quando precisa dizer 'nao' a algo que atrapalha seu foco, voce:");
    adicionandoAlternativa(&roteiros[5].questoes[5].alternativas[0], "Diz nao com educacao e protege sua rotina", 3, 4, 8);
    adicionandoAlternativa(&roteiros[5].questoes[5].alternativas[1], "Explica que esta focado em outra prioridade", 3, 4, 9);
    adicionandoAlternativa(&roteiros[5].questoes[5].alternativas[2], "Hesita um pouco, mas recusa se for pesado", 2, 2, 5);
    adicionandoAlternativa(&roteiros[5].questoes[5].alternativas[3], "Aceita tudo e acaba ficando sobrecarregado", 0, 1, 6);

    roteiros[5].questoes[6].codigo = 6;
    roteiros[5].questoes[6].categoria = 3;
    strcpy(roteiros[5].questoes[6].enunciado, "Qual o peso da opiniao de outras pessoas nas suas escolhas?");
    adicionandoAlternativa(&roteiros[5].questoes[6].alternativas[0], "Serve como referencia, mas a decisao e minha", 3, 4, 9);
    adicionandoAlternativa(&roteiros[5].questoes[6].alternativas[1], "Ajuda muito quando envolve trabalho ou equipe", 3, 4, 7);
    adicionandoAlternativa(&roteiros[5].questoes[6].alternativas[2], "Peso bastante para evitar conflitos", 1, 2, 6);
    adicionandoAlternativa(&roteiros[5].questoes[6].alternativas[3], "Dependo demais do que os outros acham", 0, 1, 4);

    roteiros[5].questoes[7].codigo = 7;
    roteiros[5].questoes[7].categoria = 4;
    strcpy(roteiros[5].questoes[7].enunciado, "Como voce decide como gastar o seu tempo livre?");
    adicionandoAlternativa(&roteiros[5].questoes[7].alternativas[0], "Equilibro lazer com algo que me faca evoluir", 3, 4, 0);
    adicionandoAlternativa(&roteiros[5].questoes[7].alternativas[1], "Escolho conforme o que sinto que preciso no dia", 2, 3, 5);
    adicionandoAlternativa(&roteiros[5].questoes[7].alternativas[2], "Combinando algo com pessoas que gosto", 2, 4, 7);
    adicionandoAlternativa(&roteiros[5].questoes[7].alternativas[3], "Abro o primeiro app ou jogo que vejo", 1, 3, 2);

    roteiros[5].questoes[8].codigo = 8;
    roteiros[5].questoes[8].categoria = 1;
    strcpy(roteiros[5].questoes[8].enunciado, "Se uma escolha exigir abrir mao de conforto imediato, o que faz?");
    adicionandoAlternativa(&roteiros[5].questoes[8].alternativas[0], "Abro mao do conforto pelo resultado futuro", 3, 5, 9);
    adicionandoAlternativa(&roteiros[5].questoes[8].alternativas[1], "Faco o esforco necessario com disciplina", 3, 5, 8);
    adicionandoAlternativa(&roteiros[5].questoes[8].alternativas[2], "Faco por partes para nao pesar tanto", 2, 3, 1);
    adicionandoAlternativa(&roteiros[5].questoes[8].alternativas[3], "Escolho o conforto imediato na maioria das vezes", 0, 2, 2);

    roteiros[5].questoes[9].codigo = 9;
    roteiros[5].questoes[9].categoria = 4;
    strcpy(roteiros[5].questoes[9].enunciado, "Como voce costuma avaliar suas decisoes depois de um tempo?");
    adicionandoAlternativa(&roteiros[5].questoes[9].alternativas[0], "Reflito sobre o resultado e aprendo para as proximas", 3, 4, 0);
    adicionandoAlternativa(&roteiros[5].questoes[9].alternativas[1], "Vejo se gerou avanco real nos meus objetivos", 3, 4, 8);
    adicionandoAlternativa(&roteiros[5].questoes[9].alternativas[2], "Comento com alguem proximo sobre a experiencia", 2, 3, 7);
    adicionandoAlternativa(&roteiros[5].questoes[9].alternativas[3], "Quase nao paro para avaliar o que aconteceu", 1, 1, 6);
}

//FUNÇÕES PARA MODIFICAR INTERFACE
void pausarSegundos(double segundos) {
    fflush(stdout);
    #ifdef _WIN32
        Sleep((DWORD)(segundos * 1000));
    #else
        usleep((useconds_t)(segundos * 1000000));
    #endif
}
void limparTela(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
void pontinhosPiscando(char mensagem[101]){
    for(int i = 0; i < 3; i++){
        printf("%s", mensagem);
        printf(".");
        pausarSegundos(1);
        printf(".");
        pausarSegundos(1);
        printf(".");
        pausarSegundos(1.5);
        limparTela();
    }
}

