#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

typedef struct {
    char nome[50];
    int idade;
} Usuario;

#define MAX_CATEGORIAS 5
#define MAX_ATIVIDADES 10
#define MAX_ALTERNATIVAS 4
#define TOTAL_QUESTOES 50
#define SEM_PROXIMA -1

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
} Atividades;

typedef struct {
    char descricao[100];
    int pontuacao;
    int codigoDeAtividadeRelacionada;
    int codigoDaProximaPerguntaPossivel;
} Alternativa;

typedef struct {
    int codigo;
    char enunciado[200];
    int categoria;
    Alternativa alternativas[MAX_ALTERNATIVAS];
} Questao;

void adicionandoAlternativa(Alternativa *alt, const char *descricao, int pontuacao, int codigoAtividade, int proximaPergunta){
    strcpy(alt->descricao, descricao);
    alt->pontuacao = pontuacao;
    alt->codigoDeAtividadeRelacionada = codigoAtividade;
    alt->codigoDaProximaPerguntaPossivel = proximaPergunta;
}

void criandoCategorias(Categoria categorias[]) {
    categorias[0].codigo = 0;
    strcpy(categorias[0].nome, "produtividade");
    categorias[0].pontuacao = 0;
    categorias[0].quantidadeDeVezesEscolhidas = 0;

    categorias[1].codigo = 1;
    strcpy(categorias[1].nome, "persistência");
    categorias[1].pontuacao = 0;
    categorias[1].quantidadeDeVezesEscolhidas = 0;

    categorias[2].codigo = 2;
    strcpy(categorias[2].nome, "organização");
    categorias[2].pontuacao = 0;
    categorias[2].quantidadeDeVezesEscolhidas = 0;

    categorias[3].codigo = 3;
    strcpy(categorias[3].nome, "sociabilidade");
    categorias[3].pontuacao = 0;
    categorias[3].quantidadeDeVezesEscolhidas = 0;

    categorias[4].codigo = 4;
    strcpy(categorias[4].nome, "decisão");
    categorias[4].pontuacao = 0;
    categorias[4].quantidadeDeVezesEscolhidas = 0;
}

void criandoAtividades(Atividades atividades[]) {
    atividades[0].codigo = 0;
    strcpy(atividades[0].nome, "Programar");
    atividades[0].pontuacao = 0;
    atividades[0].quantidadeDeVezesEscolhidas = 0;

    atividades[1].codigo = 1;
    strcpy(atividades[1].nome, "Estudar");
    atividades[1].pontuacao = 0;
    atividades[1].quantidadeDeVezesEscolhidas = 0;

    atividades[2].codigo = 2;
    strcpy(atividades[2].nome, "Atividades fisicas");
    atividades[2].pontuacao = 0;
    atividades[2].quantidadeDeVezesEscolhidas = 0;

    atividades[3].codigo = 3;
    strcpy(atividades[3].nome, "Jogar");
    atividades[3].pontuacao = 0;
    atividades[3].quantidadeDeVezesEscolhidas = 0;

    atividades[4].codigo = 4;
    strcpy(atividades[4].nome, "Assistir videos");
    atividades[4].pontuacao = 0;
    atividades[4].quantidadeDeVezesEscolhidas = 0;

    atividades[5].codigo = 5;
    strcpy(atividades[5].nome, "Ler");
    atividades[5].pontuacao = 0;
    atividades[5].quantidadeDeVezesEscolhidas = 0;

    atividades[6].codigo = 6;
    strcpy(atividades[6].nome, "Descansar");
    atividades[6].pontuacao = 0;
    atividades[6].quantidadeDeVezesEscolhidas = 0;

    atividades[7].codigo = 7;
    strcpy(atividades[7].nome, "Socializar");
    atividades[7].pontuacao = 0;
    atividades[7].quantidadeDeVezesEscolhidas = 0;

    atividades[8].codigo = 8;
    strcpy(atividades[8].nome, "Trabalhar");
    atividades[8].pontuacao = 0;
    atividades[8].quantidadeDeVezesEscolhidas = 0;

    atividades[9].codigo = 9;
    strcpy(atividades[9].nome, "Projetos pessoais");
    atividades[9].pontuacao = 0;
    atividades[9].quantidadeDeVezesEscolhidas = 0;
}

void criandoQuestoes(Questao questoes[TOTAL_QUESTOES]) {
    // CATEGORIA 0: PRODUTIVIDADE (0 a 9)
    questoes[0].codigo = 0;
    strcpy(questoes[0].enunciado, "O que voce gosta de fazer no seu tempo livre para render mais?");
    questoes[0].categoria = 0;
    adicionandoAlternativa(&questoes[0].alternativas[0], "Programar ou praticar para evoluir no trabalho", 3, 0, 1);
    adicionandoAlternativa(&questoes[0].alternativas[1], "Estudar algo novo", 2, 1, 2);
    adicionandoAlternativa(&questoes[0].alternativas[2], "Fazer atividades fisicas", 2, 2, 3);
    adicionandoAlternativa(&questoes[0].alternativas[3], "Jogar para relaxar", 1, 3, -1);

    questoes[1].codigo = 1;
    strcpy(questoes[1].enunciado, "Quando surge uma meta importante no trabalho ou em projetos pessoais, o que voce faz?");
    questoes[1].categoria = 0;
    adicionandoAlternativa(&questoes[1].alternativas[0], "Programo e divido em etapas para comecar logo", 3, 0, 2);
    adicionandoAlternativa(&questoes[1].alternativas[1], "Estudo o assunto antes de executar", 2, 1, 20);
    adicionandoAlternativa(&questoes[1].alternativas[2], "Socializo e alinho com a equipe", 2, 7, -1);
    adicionandoAlternativa(&questoes[1].alternativas[3], "Descanso ou assisto videos antes de pensar", 1, 6, -1);

    questoes[2].codigo = 2;
    strcpy(questoes[2].enunciado, "Como voce lida com tarefas repetitivas ou rotineiras no dia a dia?");
    questoes[2].categoria = 0;
    adicionandoAlternativa(&questoes[2].alternativas[0], "Automatizo programando ou executo rapido", 3, 0, 3);
    adicionandoAlternativa(&questoes[2].alternativas[1], "Crio um metodo de estudo ou organizacao", 2, 1, 21);
    adicionandoAlternativa(&questoes[2].alternativas[2], "Intercalo com atividades fisicas ou pausas", 2, 2, -1);
    adicionandoAlternativa(&questoes[2].alternativas[3], "Adio ate nao ter mais como evitar", 1, -1, -1);

    questoes[3].codigo = 3;
    strcpy(questoes[3].enunciado, "Em qual momento do dia voce rende mais nas suas atividades?");
    questoes[3].categoria = 0;
    adicionandoAlternativa(&questoes[3].alternativas[0], "Na manha, logo cedo", 3, 8, 4);
    adicionandoAlternativa(&questoes[3].alternativas[1], "A tarde, apos organizar o dia", 2, 8, 22);
    adicionandoAlternativa(&questoes[3].alternativas[2], "A noite, estudando ou programando em silencio", 2, 0, -1);
    adicionandoAlternativa(&questoes[3].alternativas[3], "Nao tenho horario fixo de rendimento", 1, -1, -1);

    questoes[4].codigo = 4;
    strcpy(questoes[4].enunciado, "O que mais costuma atrapalhar seu rendimento ao estudar ou programar?");
    questoes[4].categoria = 0;
    adicionandoAlternativa(&questoes[4].alternativas[0], "Excesso de tarefas e projetos abertos", 3, 9, 20);
    adicionandoAlternativa(&questoes[4].alternativas[1], "Assistir videos sem foco ou rolar feed", 2, 4, 40);
    adicionandoAlternativa(&questoes[4].alternativas[2], "Conversas e notificacoes constantes", 2, 7, -1);
    adicionandoAlternativa(&questoes[4].alternativas[3], "Falta de vontade ou cansaco fisico", 1, 6, -1);

    questoes[5].codigo = 5;
    strcpy(questoes[5].enunciado, "Quando termina uma atividade antes do previsto, o que voce faz?");
    questoes[5].categoria = 0;
    adicionandoAlternativa(&questoes[5].alternativas[0], "Avanco em projetos pessoais ou codigo", 3, 9, 6);
    adicionandoAlternativa(&questoes[5].alternativas[1], "Leio ou estudo um topico complementar", 2, 5, 23);
    adicionandoAlternativa(&questoes[5].alternativas[2], "Faco atividades fisicas ou descanso", 2, 2, -1);
    adicionandoAlternativa(&questoes[5].alternativas[3], "Vou jogar ou assistir videos", 1, 3, -1);

    questoes[6].codigo = 6;
    strcpy(questoes[6].enunciado, "Como voce mede se o seu dia foi produtivo?");
    questoes[6].categoria = 0;
    adicionandoAlternativa(&questoes[6].alternativas[0], "Pelo que consegui concluir no trabalho e nos estudos", 3, 8, 7);
    adicionandoAlternativa(&questoes[6].alternativas[1], "Pela constancia em programar ou ler", 2, 0, 12);
    adicionandoAlternativa(&questoes[6].alternativas[2], "Pelo equilibrio com atividades fisicas e descanso", 2, 2, -1);
    adicionandoAlternativa(&questoes[6].alternativas[3], "Pela sensacao de estar tranquilo", 1, 6, -1);

    questoes[7].codigo = 7;
    strcpy(questoes[7].enunciado, "Diante de um prazo curto para entregar algo, como voce reage?");
    questoes[7].categoria = 0;
    adicionandoAlternativa(&questoes[7].alternativas[0], "Foco total na execucao ate concluir", 3, 8, 40);
    adicionandoAlternativa(&questoes[7].alternativas[1], "Priorizo o que tem maior impacto", 2, -1, 41);
    adicionandoAlternativa(&questoes[7].alternativas[2], "Peco ajuda ou divido com outras pessoas", 2, 7, -1);
    adicionandoAlternativa(&questoes[7].alternativas[3], "Fico tenso e perco o ritmo", 1, -1, -1);

    questoes[8].codigo = 8;
    strcpy(questoes[8].enunciado, "Qual atividade costuma dar mais sensacao de avanco real para voce?");
    questoes[8].categoria = 0;
    adicionandoAlternativa(&questoes[8].alternativas[0], "Programar e construir algo funcional", 3, 0, 9);
    adicionandoAlternativa(&questoes[8].alternativas[1], "Estudar ou ler algo novo", 2, 1, 13);
    adicionandoAlternativa(&questoes[8].alternativas[2], "Praticar atividades fisicas", 2, 2, -1);
    adicionandoAlternativa(&questoes[8].alternativas[3], "Jogar ou assistir videos", 1, 3, -1);

    questoes[9].codigo = 9;
    strcpy(questoes[9].enunciado, "Quando precisa alternar de atividade para manter o ritmo, o que escolhe?");
    questoes[9].categoria = 0;
    adicionandoAlternativa(&questoes[9].alternativas[0], "Trocar estudar por programar (ou vice-versa)", 3, 0, 0);
    adicionandoAlternativa(&questoes[9].alternativas[1], "Fazer atividades fisicas para renovar a energia", 2, 2, 14);
    adicionandoAlternativa(&questoes[9].alternativas[2], "Descansar ou socializar rapidamente", 2, 6, -1);
    adicionandoAlternativa(&questoes[9].alternativas[3], "Jogar ou assistir videos por tempo livre", 1, 4, -1);

    // CATEGORIA 1: PERSISTENCIA (10 a 19)
    questoes[10].codigo = 10;
    strcpy(questoes[10].enunciado, "Quando um bug ou problema nao se resolve na primeira tentativa, o que voce faz?");
    questoes[10].categoria = 1;
    adicionandoAlternativa(&questoes[10].alternativas[0], "Continuo programando e testando ate resolver", 3, 0, 11);
    adicionandoAlternativa(&questoes[10].alternativas[1], "Estudo ou leio documentacao sobre o erro", 2, 1, 42);
    adicionandoAlternativa(&questoes[10].alternativas[2], "Faco uma pausa com atividade fisica ou descanso", 2, 2, -1);
    adicionandoAlternativa(&questoes[10].alternativas[3], "Largo tudo para jogar ou assistir videos", 1, 3, -1);

    questoes[11].codigo = 11;
    strcpy(questoes[11].enunciado, "O que ajuda voce a nao desistir de um estudo ou projeto longo?");
    questoes[11].categoria = 1;
    adicionandoAlternativa(&questoes[11].alternativas[0], "Disciplina diaria mesmo sem animo", 3, -1, 12);
    adicionandoAlternativa(&questoes[11].alternativas[1], "Acompanhar pequenos avancos praticos", 2, 9, 24);
    adicionandoAlternativa(&questoes[11].alternativas[2], "Ter apoio de amigos ou colegas ao socializar", 2, 7, -1);
    adicionandoAlternativa(&questoes[11].alternativas[3], "Mudar de atividade quando bate o cansaco", 1, -1, -1);

    questoes[12].codigo = 12;
    strcpy(questoes[12].enunciado, "Como voce reage quando comeca a estudar ou treinar e bate o cansaco?");
    questoes[12].categoria = 1;
    adicionandoAlternativa(&questoes[12].alternativas[0], "Termino pelo menos a parte combinada", 3, 1, 13);
    adicionandoAlternativa(&questoes[12].alternativas[1], "Reduzo o ritmo, mas continuo", 2, 2, 14);
    adicionandoAlternativa(&questoes[12].alternativas[2], "Descanso um pouco e retomo depois", 2, 6, -1);
    adicionandoAlternativa(&questoes[12].alternativas[3], "Abandono e deixo para outro dia", 1, -1, -1);

    questoes[13].codigo = 13;
    strcpy(questoes[13].enunciado, "Diante de um assunto dificil ao ler ou estudar, qual e sua postura?");
    questoes[13].categoria = 1;
    adicionandoAlternativa(&questoes[13].alternativas[0], "Releio e pratico ate fixar", 3, 5, 14);
    adicionandoAlternativa(&questoes[13].alternativas[1], "Busco exemplos praticos ou exercicios", 2, 1, 43);
    adicionandoAlternativa(&questoes[13].alternativas[2], "Converso com alguem para tirar duvidas", 2, 7, -1);
    adicionandoAlternativa(&questoes[13].alternativas[3], "Evito mexer nisso por um tempo", 1, -1, -1);

    questoes[14].codigo = 14;
    strcpy(questoes[14].enunciado, "Com que frequencia voce mantem suas atividades fisicas ou rotina de treino?");
    questoes[14].categoria = 1;
    adicionandoAlternativa(&questoes[14].alternativas[0], "Quase sempre, com regularidade", 3, 2, 15);
    adicionandoAlternativa(&questoes[14].alternativas[1], "Mantenho quando encaixo bem na semana", 2, 2, 44);
    adicionandoAlternativa(&questoes[14].alternativas[2], "Vou quando alguem acompanha ou socializa junto", 2, 7, -1);
    adicionandoAlternativa(&questoes[14].alternativas[3], "Costumo comecar e parar com facilidade", 1, -1, -1);

    questoes[15].codigo = 15;
    strcpy(questoes[15].enunciado, "Quando algo da errado no meio de um projeto pessoal, voce pensa em:");
    questoes[15].categoria = 1;
    adicionandoAlternativa(&questoes[15].alternativas[0], "Como contornar e seguir programando ou executando", 3, 9, 16);
    adicionandoAlternativa(&questoes[15].alternativas[1], "Ajustar o plano sem perder o foco", 2, -1, 41);
    adicionandoAlternativa(&questoes[15].alternativas[2], "Conversar sobre o que aconteceu", 2, 7, -1);
    adicionandoAlternativa(&questoes[15].alternativas[3], "Reavaliar se ainda vale a pena", 1, -1, -1);

    questoes[16].codigo = 16;
    strcpy(questoes[16].enunciado, "Qual frase combina mais com a sua persistencia?");
    questoes[16].categoria = 1;
    adicionandoAlternativa(&questoes[16].alternativas[0], "Constancia vence falta de motivacao", 3, -1, 17);
    adicionandoAlternativa(&questoes[16].alternativas[1], "Cada tentativa traz aprendizado", 2, -1, 1);
    adicionandoAlternativa(&questoes[16].alternativas[2], "Com calma e apoio da pra chegar la", 2, 7, -1);
    adicionandoAlternativa(&questoes[16].alternativas[3], "As vezes e melhor mudar de rumo", 1, -1, -1);

    questoes[17].codigo = 17;
    strcpy(questoes[17].enunciado, "Se voce pula um dia de estudo ou atividade fisica, o que acontece depois?");
    questoes[17].categoria = 1;
    adicionandoAlternativa(&questoes[17].alternativas[0], "Retomo normalmente no dia seguinte", 3, 1, 18);
    adicionandoAlternativa(&questoes[17].alternativas[1], "Reorganizo o tempo sem culpa excessiva", 2, -1, 22);
    adicionandoAlternativa(&questoes[17].alternativas[2], "Peco incentivo a amigos ou colegas", 2, 7, -1);
    adicionandoAlternativa(&questoes[17].alternativas[3], "Acabo deixando a rotina de lado", 1, -1, -1);

    questoes[18].codigo = 18;
    strcpy(questoes[18].enunciado, "Em um jogo ou desafio dificil, como voce costuma agir?");
    questoes[18].categoria = 1;
    adicionandoAlternativa(&questoes[18].alternativas[0], "Tento varias vezes ate vencer a fase", 3, 3, 19);
    adicionandoAlternativa(&questoes[18].alternativas[1], "Estudo estrategias para melhorar", 2, 1, 2);
    adicionandoAlternativa(&questoes[18].alternativas[2], "Jogo em equipe para ajudar", 2, 3, -1);
    adicionandoAlternativa(&questoes[18].alternativas[3], "Troco de jogo ou de atividade logo", 1, -1, -1);

    questoes[19].codigo = 19;
    strcpy(questoes[19].enunciado, "O que mantem voce firme quando uma atividade exige mais paciencia?");
    questoes[19].categoria = 1;
    adicionandoAlternativa(&questoes[19].alternativas[0], "Saber que o resultado final compensa", 3, -1, 11);
    adicionandoAlternativa(&questoes[19].alternativas[1], "Dividir em metas menores", 2, 9, 25);
    adicionandoAlternativa(&questoes[19].alternativas[2], "Fazer pausas curtas para descansar", 2, 6, -1);
    adicionandoAlternativa(&questoes[19].alternativas[3], "Buscar algo mais rapido de concluir", 1, -1, -1);

    // CATEGORIA 2: ORGANIZACAO (20 a 29)
    questoes[20].codigo = 20;
    strcpy(questoes[20].enunciado, "Como voce costuma organizar suas atividades da semana?");
    questoes[20].categoria = 2;
    adicionandoAlternativa(&questoes[20].alternativas[0], "Separo por prioridade e dia da semana", 3, -1, 21);
    adicionandoAlternativa(&questoes[20].alternativas[1], "Defino blocos para trabalhar, estudar e treinar", 2, 8, 22);
    adicionandoAlternativa(&questoes[20].alternativas[2], "Combino horarios quando vou socializar", 2, 7, -1);
    adicionandoAlternativa(&questoes[20].alternativas[3], "Vou fazendo conforme aparece", 1, -1, -1);

    questoes[21].codigo = 21;
    strcpy(questoes[21].enunciado, "Como esta o seu espaco para programar, estudar ou ler normalmente?");
    questoes[21].categoria = 2;
    adicionandoAlternativa(&questoes[21].alternativas[0], "Organizado e com tudo a mao", 3, 0, 22);
    adicionandoAlternativa(&questoes[21].alternativas[1], "Arrumado quando preciso de foco", 2, 1, 23);
    adicionandoAlternativa(&questoes[21].alternativas[2], "Compartilhado ou adaptado ao momento", 2, -1, -1);
    adicionandoAlternativa(&questoes[21].alternativas[3], "Baguncado, mas sei onde esta tudo", 1, -1, -1);

    questoes[22].codigo = 22;
    strcpy(questoes[22].enunciado, "Quando voce tem trabalho, estudo e lazer no mesmo dia, o que faz?");
    questoes[22].categoria = 2;
    adicionandoAlternativa(&questoes[22].alternativas[0], "Defino horarios e margens para cada atividade", 3, -1, 23);
    adicionandoAlternativa(&questoes[22].alternativas[1], "Anoto as prioridades principais do dia", 2, 8, 24);
    adicionandoAlternativa(&questoes[22].alternativas[2], "Ajusto encontros e socializacao ao redor", 2, 7, -1);
    adicionandoAlternativa(&questoes[22].alternativas[3], "Sigo de cabeca e vejo como fica", 1, -1, -1);

    questoes[23].codigo = 23;
    strcpy(questoes[23].enunciado, "Como voce guarda anotacoes de estudo, leitura ou codigo?");
    questoes[23].categoria = 2;
    adicionandoAlternativa(&questoes[23].alternativas[0], "Em pastas ou topicos bem estruturados", 3, 1, 24);
    adicionandoAlternativa(&questoes[23].alternativas[1], "Com nomes claros para consultar depois", 2, 5, 25);
    adicionandoAlternativa(&questoes[23].alternativas[2], "Compartilhando com colegas de estudo ou grupo", 2, 7, -1);
    adicionandoAlternativa(&questoes[23].alternativas[3], "Soltas em varios lugares", 1, -1, -1);

    questoes[24].codigo = 24;
    strcpy(questoes[24].enunciado, "Antes de comecar um projeto ou programa, voce costuma:");
    questoes[24].categoria = 2;
    adicionandoAlternativa(&questoes[24].alternativas[0], "Estruturar os passos e recursos antes", 3, 9, 25);
    adicionandoAlternativa(&questoes[24].alternativas[1], "Fazer um rascunho ou teste rapido", 2, 0, 41);
    adicionandoAlternativa(&questoes[24].alternativas[2], "Conversar para alinhar ideias com alguem", 2, 7, -1);
    adicionandoAlternativa(&questoes[24].alternativas[3], "Ir direto para a pratica sem planejar", 1, -1, -1);

    questoes[25].codigo = 25;
    strcpy(questoes[25].enunciado, "O que acontece quando um imprevisto quebra seu planejamento do dia?");
    questoes[25].categoria = 2;
    adicionandoAlternativa(&questoes[25].alternativas[0], "Reorganizo a fila de prioridades na hora", 3, -1, 26);
    adicionandoAlternativa(&questoes[25].alternativas[1], "Mudo o horario do estudo ou treino", 2, 2, 40);
    adicionandoAlternativa(&questoes[25].alternativas[2], "Aviso quem depende de mim", 2, 7, -1);
    adicionandoAlternativa(&questoes[25].alternativas[3], "Sinto que o dia perdeu o rumo", 1, -1, -1);

    questoes[26].codigo = 26;
    strcpy(questoes[26].enunciado, "Com que frequencia voce revisa suas metas e tarefas pendentes?");
    questoes[26].categoria = 2;
    adicionandoAlternativa(&questoes[26].alternativas[0], "Todo dia ou toda semana", 3, -1, 27);
    adicionandoAlternativa(&questoes[26].alternativas[1], "Sempre que inicio um novo ciclo de estudo/trabalho", 2, 1, 43);
    adicionandoAlternativa(&questoes[26].alternativas[2], "Em conversas com colegas ou familia", 2, 7, -1);
    adicionandoAlternativa(&questoes[26].alternativas[3], "Apenas quando acumula demais", 1, -1, -1);

    questoes[27].codigo = 27;
    strcpy(questoes[27].enunciado, "Qual nivel de rotina combina mais com suas atividades diarias?");
    questoes[27].categoria = 2;
    adicionandoAlternativa(&questoes[27].alternativas[0], "Rotina estruturada com horarios claros", 3, -1, 0);
    adicionandoAlternativa(&questoes[27].alternativas[1], "Base fixa com liberdade nos detalhes", 2, -1, 28);
    adicionandoAlternativa(&questoes[27].alternativas[2], "Rotina flexivel conforme encontros e pessoas", 2, 7, -1);
    adicionandoAlternativa(&questoes[27].alternativas[3], "Pouca rotina, prefiro improviso", 1, -1, -1);

    questoes[28].codigo = 28;
    strcpy(questoes[28].enunciado, "Como voce organiza seu tempo de descanso, ler, jogar ou assistir videos?");
    questoes[28].categoria = 2;
    adicionandoAlternativa(&questoes[28].alternativas[0], "Apos cumprir as tarefas principais do dia", 3, 6, 29);
    adicionandoAlternativa(&questoes[28].alternativas[1], "Em intervalos definidos entre blocos de foco", 2, 5, 5);
    adicionandoAlternativa(&questoes[28].alternativas[2], "Quando combinado com amigos ou familia", 2, 3, -1);
    adicionandoAlternativa(&questoes[28].alternativas[3], "A qualquer hora, conforme a vontade", 1, 4, -1);

    questoes[29].codigo = 29;
    strcpy(questoes[29].enunciado, "Quando precisa lidar com varias atividades diferentes, o que ajuda mais?");
    questoes[29].categoria = 2;
    adicionandoAlternativa(&questoes[29].alternativas[0], "Uma lista clara do que fazer agora e depois", 3, -1, 20);
    adicionandoAlternativa(&questoes[29].alternativas[1], "Separar ambientes ou ferramentas por tarefa", 2, 9, 21);
    adicionandoAlternativa(&questoes[29].alternativas[2], "Trocar ideias com alguem do mesmo meio", 2, 7, -1);
    adicionandoAlternativa(&questoes[29].alternativas[3], "Fazer o que parecer mais facil na hora", 1, -1, -1);

    // CATEGORIA 3: SOCIABILIDADE (30 a 39)
    questoes[30].codigo = 30;
    strcpy(questoes[30].enunciado, "Como voce recarrega suas energias apos um dia de trabalho ou estudo?");
    questoes[30].categoria = 3;
    adicionandoAlternativa(&questoes[30].alternativas[0], "Socializando ou conversando com pessoas proximas", 3, 7, 31);
    adicionandoAlternativa(&questoes[30].alternativas[1], "Praticando atividade fisica ou esporte em grupo", 2, 2, 32);
    adicionandoAlternativa(&questoes[30].alternativas[2], "Jogando ou assistindo algo junto com alguem", 2, 3, -1);
    adicionandoAlternativa(&questoes[30].alternativas[3], "Ficando sozinho, lendo ou descansando", 1, 5, -1);

    questoes[31].codigo = 31;
    strcpy(questoes[31].enunciado, "Em projetos ou estudos em grupo, qual papel voce costuma assumir?");
    questoes[31].categoria = 3;
    adicionandoAlternativa(&questoes[31].alternativas[0], "Conectar pessoas e manter a comunicacao", 3, 7, 32);
    adicionandoAlternativa(&questoes[31].alternativas[1], "Organizar divisao de tarefas e prazos", 2, 9, 20);
    adicionandoAlternativa(&questoes[31].alternativas[2], "Ajudar a destravar duvidas da equipe", 2, 1, -1);
    adicionandoAlternativa(&questoes[31].alternativas[3], "Fazer minha parte isolado", 1, 0, -1);

    questoes[32].codigo = 32;
    strcpy(questoes[32].enunciado, "Como voce se sente em ambientes com pessoas novas ou grupos de estudo/trabalho?");
    questoes[32].categoria = 3;
    adicionandoAlternativa(&questoes[32].alternativas[0], "A vontade e curioso para conversar", 3, 7, 33);
    adicionandoAlternativa(&questoes[32].alternativas[1], "Amigavel apos os primeiros minutos", 2, 7, 34);
    adicionandoAlternativa(&questoes[32].alternativas[2], "Observador no inicio, mas participativo", 2, -1, -1);
    adicionandoAlternativa(&questoes[32].alternativas[3], "Mais reservado e quieto", 1, -1, -1);

    questoes[33].codigo = 33;
    strcpy(questoes[33].enunciado, "Quando um amigo ou colega precisa de ajuda com codigo, estudo ou tarefa:");
    questoes[33].categoria = 3;
    adicionandoAlternativa(&questoes[33].alternativas[0], "Ofereco apoio e ajudo na pratica", 3, 0, 34);
    adicionandoAlternativa(&questoes[33].alternativas[1], "Explico o raciocinio ou indico leitura/video", 2, 5, 43);
    adicionandoAlternativa(&questoes[33].alternativas[2], "Converso com ele para entender o cenario", 2, 7, -1);
    adicionandoAlternativa(&questoes[33].alternativas[3], "Espero ele pedir com mais detalhes", 1, -1, -1);

    questoes[34].codigo = 34;
    strcpy(questoes[34].enunciado, "Qual tipo de lazer voce prefere quando esta com outras pessoas?");
    questoes[34].categoria = 3;
    adicionandoAlternativa(&questoes[34].alternativas[0], "Conversar, sair ou socializar", 3, 7, 35);
    adicionandoAlternativa(&questoes[34].alternativas[1], "Fazer atividade fisica ou esporte juntos", 2, 2, 36);
    adicionandoAlternativa(&questoes[34].alternativas[2], "Jogar ou assistir filmes/videos em companhia", 2, 3, -1);
    adicionandoAlternativa(&questoes[34].alternativas[3], "Prefiro atividades individuais na maior parte", 1, 6, -1);

    questoes[35].codigo = 35;
    strcpy(questoes[35].enunciado, "Como voce lida com divergencia de opiniao em conversa ou equipe?");
    questoes[35].categoria = 3;
    adicionandoAlternativa(&questoes[35].alternativas[0], "Busco entender o outro lado com dialogo", 3, 7, 36);
    adicionandoAlternativa(&questoes[35].alternativas[1], "Aponto fatos e testes para chegar a um acordo", 2, -1, 43);
    adicionandoAlternativa(&questoes[35].alternativas[2], "Procuro um meio-termo equilibrado", 2, -1, -1);
    adicionandoAlternativa(&questoes[35].alternativas[3], "Prefiro evitar o debate", 1, -1, -1);

    questoes[36].codigo = 36;
    strcpy(questoes[36].enunciado, "O que voce mais valoriza ao socializar ou trabalhar com outras pessoas?");
    questoes[36].categoria = 3;
    adicionandoAlternativa(&questoes[36].alternativas[0], "Parceria e presenca constante", 3, 7, 37);
    adicionandoAlternativa(&questoes[36].alternativas[1], "Troca sincera de ideias e aprendizados", 2, 1, 44);
    adicionandoAlternativa(&questoes[36].alternativas[2], "Leveza e bom humor no dia a dia", 2, -1, -1);
    adicionandoAlternativa(&questoes[36].alternativas[3], "Respeito ao espaco de cada um", 1, -1, -1);

    questoes[37].codigo = 37;
    strcpy(questoes[37].enunciado, "Com que facilidade voce compartilha seus projetos, leituras ou ideias?");
    questoes[37].categoria = 3;
    adicionandoAlternativa(&questoes[37].alternativas[0], "Com facilidade, gosto de trocar ideias", 3, 7, 30);
    adicionandoAlternativa(&questoes[37].alternativas[1], "Compartilho quando o assunto faz sentido", 2, 9, 45);
    adicionandoAlternativa(&questoes[37].alternativas[2], "Mostro quando ja tenho algo pronto", 2, -1, -1);
    adicionandoAlternativa(&questoes[37].alternativas[3], "Guardo para mim na maior parte do tempo", 1, -1, -1);

    questoes[38].codigo = 38;
    strcpy(questoes[38].enunciado, "Quando esta jogando ou participando de atividades em grupo, voce:");
    questoes[38].categoria = 3;
    adicionandoAlternativa(&questoes[38].alternativas[0], "Incentiva e interage bastante com o grupo", 3, 3, 39);
    adicionandoAlternativa(&questoes[38].alternativas[1], "Ajuda na estrategia e combinacao", 2, 3, 31);
    adicionandoAlternativa(&questoes[38].alternativas[2], "Mantem o clima leve e divertido", 2, 7, -1);
    adicionandoAlternativa(&questoes[38].alternativas[3], "Foca mais no seu proprio desempenho", 1, -1, -1);

    questoes[39].codigo = 39;
    strcpy(questoes[39].enunciado, "Apos um dia intenso sozinho estudando ou programando, o que voce busca?");
    questoes[39].categoria = 3;
    adicionandoAlternativa(&questoes[39].alternativas[0], "Conversar ou socializar com alguem", 3, 7, 30);
    adicionandoAlternativa(&questoes[39].alternativas[1], "Sair para caminhar ou fazer atividade fisica", 2, 2, 14);
    adicionandoAlternativa(&questoes[39].alternativas[2], "Assistir algo ou jogar com companhia", 2, 4, -1);
    adicionandoAlternativa(&questoes[39].alternativas[3], "Continuar no meu espaco descansando", 1, 6, -1);

    // CATEGORIA 4: TOMADA DE DECISAO (40 a 49)
    questoes[40].codigo = 40;
    strcpy(questoes[40].enunciado, "Quando precisa decidir entre estudar, programar ou descansar agora, voce:");
    questoes[40].categoria = 4;
    adicionandoAlternativa(&questoes[40].alternativas[0], "Avalia o que gera mais resultado agora", 3, 0, 41);
    adicionandoAlternativa(&questoes[40].alternativas[1], "Olha o que ficou pendente no planejamento", 2, 1, 22);
    adicionandoAlternativa(&questoes[40].alternativas[2], "Consulta a opiniao de alguem proximo", 2, 7, -1);
    adicionandoAlternativa(&questoes[40].alternativas[3], "Escolhe pelo impulso ou cansaco do momento", 1, 6, -1);

    questoes[41].codigo = 41;
    strcpy(questoes[41].enunciado, "Como voce decide quando ha duas boas atividades para fazer?");
    questoes[41].categoria = 4;
    adicionandoAlternativa(&questoes[41].alternativas[0], "Escolho a que traz mais resultado no longo prazo", 3, -1, 42);
    adicionandoAlternativa(&questoes[41].alternativas[1], "Vejo qual encaixa melhor na minha rotina", 2, -1, 22);
    adicionandoAlternativa(&questoes[41].alternativas[2], "Converso sobre as duas antes de fechar", 2, 7, -1);
    adicionandoAlternativa(&questoes[41].alternativas[3], "Fico em duvida e demoro para escolher", 1, -1, -1);

    questoes[42].codigo = 42;
    strcpy(questoes[42].enunciado, "Diante de uma escolha arriscada em um projeto ou carreira, o que pesa mais?");
    questoes[42].categoria = 4;
    adicionandoAlternativa(&questoes[42].alternativas[0], "Preparo previo e plano de contingencia", 3, 9, 43);
    adicionandoAlternativa(&questoes[42].alternativas[1], "Relacao entre risco, estudo e ganho real", 2, 1, 44);
    adicionandoAlternativa(&questoes[42].alternativas[2], "Impacto nas pessoas ao redor", 2, -1, -1);
    adicionandoAlternativa(&questoes[42].alternativas[3], "Vontade de testar algo novo na hora", 1, -1, -1);

    questoes[43].codigo = 43;
    strcpy(questoes[43].enunciado, "Depois de tomar uma decisao sobre uma atividade ou projeto, voce:");
    questoes[43].categoria = 4;
    adicionandoAlternativa(&questoes[43].alternativas[0], "Assume a escolha e segue firme", 3, 9, 44);
    adicionandoAlternativa(&questoes[43].alternativas[1], "Acompanha os resultados para ajustar", 2, -1, 45);
    adicionandoAlternativa(&questoes[43].alternativas[2], "Compartilha como ficou com outras pessoas", 2, 7, -1);
    adicionandoAlternativa(&questoes[43].alternativas[3], "Fica pensando se deveria ter feito diferente", 1, -1, -1);

    questoes[44].codigo = 44;
    strcpy(questoes[44].enunciado, "Quando falta tempo para analisar tudo antes de agir, como voce decide?");
    questoes[44].categoria = 4;
    adicionandoAlternativa(&questoes[44].alternativas[0], "Foco nos criterios principais e decido", 3, -1, 45);
    adicionandoAlternativa(&questoes[44].alternativas[1], "Uso experiencias passadas parecidas", 2, -1, 46);
    adicionandoAlternativa(&questoes[44].alternativas[2], "Consulto rapido alguem experiente", 2, -1, -1);
    adicionandoAlternativa(&questoes[44].alternativas[3], "Deixo a decisao para o ultimo momento", 1, -1, -1);

    questoes[45].codigo = 45;
    strcpy(questoes[45].enunciado, "O que faz voce mudar de ideia sobre uma escolha ja feita?");
    questoes[45].categoria = 4;
    adicionandoAlternativa(&questoes[45].alternativas[0], "Evidencias claras de que ha caminho melhor", 3, -1, 46);
    adicionandoAlternativa(&questoes[45].alternativas[1], "Mudanca relevante nas prioridades do dia", 2, -1, 47);
    adicionandoAlternativa(&questoes[45].alternativas[2], "Novo ponto de vista em conversa", 2, 7, -1);
    adicionandoAlternativa(&questoes[45].alternativas[3], "Cansaco ou perda de interesse", 1, -1, -1);

    questoes[46].codigo = 46;
    strcpy(questoes[46].enunciado, "Em situacoes de pressao ou prazo apertado, voce prefere decidir:");
    questoes[46].categoria = 4;
    adicionandoAlternativa(&questoes[46].alternativas[0], "Com calma, passo a passo", 3, -1, 47);
    adicionandoAlternativa(&questoes[46].alternativas[1], "Com foco direto na solucao pratica", 2, 8, 1);
    adicionandoAlternativa(&questoes[46].alternativas[2], "Em conjunto com quem esta junto", 2, 7, -1);
    adicionandoAlternativa(&questoes[46].alternativas[3], "Rapido so para encerrar logo", 1, -1, -1);

    questoes[47].codigo = 47;
    strcpy(questoes[47].enunciado, "Como voce avalia se uma decisao sobre seu tempo foi boa?");
    questoes[47].categoria = 4;
    adicionandoAlternativa(&questoes[47].alternativas[0], "Pelos resultados praticos obtidos", 3, 8, 6);
    adicionandoAlternativa(&questoes[47].alternativas[1], "Pelo aprendizado ao estudar, ler ou programar", 2, 1, 16);
    adicionandoAlternativa(&questoes[47].alternativas[2], "Pela harmonia e boas trocas com pessoas", 2, 7, -1);
    adicionandoAlternativa(&questoes[47].alternativas[3], "Pelo alivio de ter resolvido", 1, 6, -1);

    questoes[48].codigo = 48;
    strcpy(questoes[48].enunciado, "Quando percebe que esta ha horas jogando ou assistindo videos, voce:");
    questoes[48].categoria = 4;
    adicionandoAlternativa(&questoes[48].alternativas[0], "Estabelece um limite e volta ao foco", 3, -1, 49);
    adicionandoAlternativa(&questoes[48].alternativas[1], "Troca por ler, estudar ou fazer atividade fisica", 2, 5, 14);
    adicionandoAlternativa(&questoes[48].alternativas[2], "Combina de encerrar junto com o grupo", 2, 3, -1);
    adicionandoAlternativa(&questoes[48].alternativas[3], "Continua ate o cansaco bater de vez", 1, 4, -1);

    questoes[49].codigo = 49;
    strcpy(questoes[49].enunciado, "Ao olhar para suas escolhas de atividades recentes, o que mais define seu momento?");
    questoes[49].categoria = 4;
    adicionandoAlternativa(&questoes[49].alternativas[0], "Foco em evoluir, programar e entregar bem", 3, 0, 6);
    adicionandoAlternativa(&questoes[49].alternativas[1], "Busca por mais ordem, leitura e estudo", 2, 5, 27);
    adicionandoAlternativa(&questoes[49].alternativas[2], "Valorizacao de pessoas e momentos sociais", 2, 7, -1);
    adicionandoAlternativa(&questoes[49].alternativas[3], "Adaptacao conforme o dia pede", 1, -1, -1);
}


void mostrarQuestaos(Questao questao[], int codigoDaQuestao, Categoria categorias[]){
    printf("\n%s\n\n", questao[codigoDaQuestao].enunciado);
    categorias[questao[codigoDaQuestao].categoria].quantidadeDeVezesEscolhidas++;
    for (int i = 0; i < MAX_ALTERNATIVAS; i++) {
        printf("%d - %s\n", i, questao[codigoDaQuestao].alternativas[i].descricao);
    }
}

void pausarSegundos(double segundos) {
#ifdef _WIN32
Sleep(segundos * 1000);
#else
sleep(segundos);
#endif
}

void inicializarSistema(){
    printf("=================================\n");
    printf("       SIMULADOR DE HABITOS      \n");
    printf("=================================\n");
    printf("\nOlá! Sou uma mente digital.\n");
    printf("Quero conhecer seus hábitos,\npreferências e decisões.\n");
    printf("\nVamos começar? (aperte enter para continuar)");
    getchar();
    pausarSegundos(1);
    system("cls");

    for(int i=0; i < 3; i++){
        printf("\n\nCarregando arquivos");
        printf(".");
        fflush(stdout);
        pausarSegundos(1);
        printf(".");
        fflush(stdout);
        pausarSegundos(1);
        printf(".");
        fflush(stdout);
        pausarSegundos(1.5);
        system("cls");
    }
}

void cadastrarUsuario(Usuario *usuario){
    printf("=================================\n");
    printf("        CADASTRAR USUÁRIO        \n");
    printf("=================================\n\n");

    printf("Digite seu nome de usuário: ");
    scanf(" %49[^\n]", usuario->nome);

    int idadeValida = 1;
    do{
        printf("Digite sua idade: ");
        scanf("%d", &usuario->idade);
        if(usuario->idade < 0){
            printf("Não sabia que existiam crianças com esta idade...\nPode digitar sua idade real que não vou roubar seus dados, ainda.\nPara utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n");
        }else if(usuario->idade <= 4){
            printf("Não sabia que crianças desta idade já sabiam ler...\nPara utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n");
        }else if(usuario->idade <= 8){
            printf("Infelizmente você ainda não possui idade suficente para utilizar o programa, mas não desista...\nPara utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n");
        }else if(usuario->idade >= 95 && usuario->idade < 120){
            printf("Que iisso senhor(a)! ta vivendo bastante em kkkk\n");
            pausarSegundos(1.5);
            idadeValida = 0;
        }else if(usuario->idade > 120){
            printf("Impossível!!!!! Em toda minha existência nunca vi ninguem chegar a está idade...\nPode digitar sua idade real que não vou roubar seus dados, ainda.\nPara utilizar o programa é necessário que o usuário tenha pelo menos 9 anos!\n");
        }else{
            idadeValida = 0;
        }
    }while(idadeValida);
    pausarSegundos(0.8);
    system("cls");
}

int escolherNumeroDeInteracoes(){
    printf("=================================\n");
    printf("     QUANTIDADE DE INTERAÇÕES    \n");
    printf("=================================\n\n");
    printf("Escolha quantas perguntas você deseja responder...\nQuanto mais perguntas você responder mais preciso será o relatório.\n\n");
    printf("0 - 10 perguntas\n");
    printf("1 - 20 perguntas\n");
    printf("2 - 30 perguntas\n");
    printf("3 - 40 perguntas\n");
    printf("4 - Personalizado\n");
    int escolha;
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
                pausarSegundos(0.6);
                system("cls");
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

int escolherAlternativa(Questao questao[], Categoria categoria[], Atividades atividades[], int questaoEscolhida, int atividadesEscolhidasAntes[], int contInteracoes){
    int alternativa;
    do{
        scanf("%d", &alternativa);
        getchar();
        if(alternativa < 0 || alternativa > 3){
            printf("ERRO! Escolha apenas uma das opções acima... \n");
        }
    }while(alternativa < 0 || alternativa > 3);
    categoria[questao[questaoEscolhida].categoria].pontuacao += questao[questaoEscolhida].alternativas[alternativa].pontuacao;
    if(questao[questaoEscolhida].alternativas[alternativa].codigoDeAtividadeRelacionada != -1){
        atividades[questao[questaoEscolhida].alternativas[alternativa].codigoDeAtividadeRelacionada].quantidadeDeVezesEscolhidas += 1;
        atividadesEscolhidasAntes[contInteracoes] = questao[questaoEscolhida].alternativas[alternativa].codigoDeAtividadeRelacionada;
    }
    return questao[questaoEscolhida].alternativas[alternativa].codigoDaProximaPerguntaPossivel;
}

int verificarSeQuestaoJaFoiSelecionada(int questaoEscolhida, int questoesJaEscolhidas[]){
    for(int i = 0; i < 50; i++){
        if(questaoEscolhida == questoesJaEscolhidas[i]){
            return 1;
        }
    }
    return 0;
}

float calcularNivel(Categoria categorias[], int idDaCategoria){
    if((categorias[idDaCategoria].quantidadeDeVezesEscolhidas * 3) == 0){
        return 0;
    }else{
        return (categorias[idDaCategoria].pontuacao / (categorias[idDaCategoria].quantidadeDeVezesEscolhidas * 3.0)) * 100.0;
    }
}

void mensagemIdade(int idade, Categoria categoria[], int categoriaComMaiorPorcentagem, float porcentagem) {
    char faixaEtaria[31];
    char nivelPorcentagem[31];

    if (idade < 11) {
        strcpy(faixaEtaria, "crianca");
    } else if (idade < 15) {
        strcpy(faixaEtaria, "pre-adolescente");
    } else if (idade < 18) {
        strcpy(faixaEtaria, "adolescente");
    } else if (idade < 22) {
        strcpy(faixaEtaria, "jovem adulto");
    } else if (idade < 35) {
        strcpy(faixaEtaria, "adulto jovem");
    } else if (idade < 60) {
        strcpy(faixaEtaria, "adulto");
    } else {
        strcpy(faixaEtaria, "idoso");
    }

    if (porcentagem < 40.0f) {
        strcpy(nivelPorcentagem, "muito(a) baixo(a)");
    } else if (porcentagem < 60.0f) {
        strcpy(nivelPorcentagem, "razoavel");
    } else if (porcentagem < 80.0f) {
        strcpy(nivelPorcentagem, "forte");
    } else {
        strcpy(nivelPorcentagem, "muito(a) alta");
    }

    printf("Como %s, seu destaque é %s em %s.\n",
           faixaEtaria, nivelPorcentagem,
           categoria[categoriaComMaiorPorcentagem].nome);

    switch (categoriaComMaiorPorcentagem) {
        case 0:
            if (idade < 15) {
                if (porcentagem < 40.0f)
                    printf("Ainda esta bem no comeco para manter o ritmo, mas com calma e ajuda voce pega o jeito!\n");
                else if (porcentagem < 60.0f)
                    printf("Ja consegue fazer suas coisinhas no ritmo certo, sem perder a graca de brincar.\n");
                else if (porcentagem < 80.0f)
                    printf("Mandando muito bem para sua idade! Faz o que precisa e ainda sobra tempo para curtir.\n");
                else
                    printf("Impressionante para a sua idade: entrega tudo com foco e ainda sobra energia!\n");
            } else if (idade < 60) {
                if (porcentagem < 40.0f)
                    printf("A produtividade ta baixa: sem desculpa, e hora de cortar distracoes e comecar a entregar.\n");
                else if (porcentagem < 60.0f)
                    printf("Da para produzir, mas ainda oscila demais. Ajuste o foco se quiser resultados mais firmes.\n");
                else if (porcentagem < 80.0f)
                    printf("Bom ritmo de entrega: voce toca o que importa sem enrolar tanto.\n");
                else
                    printf("Enquanto muita gente ainda procura o carregador, voce ja entregou, revisou e pegou o cafe!\n");
            } else {
                if (porcentagem < 40.0f)
                    printf("No seu ritmo atual, o importante e ir no seu tempo e aproveitar o dia com tranquilidade.\n");
                else if (porcentagem < 60.0f)
                    printf("Mantem uma rotina equilibrada e sem pressa desnecessaria, no seu proprio compasso.\n");
                else if (porcentagem < 80.0f)
                    printf("Otima constancia! Mostra que experiencia ajuda a fazer o que importa sem correria.\n");
                else
                    printf("Elogio total: manter produtividade alta nessa fase e pura sabedoria e ritmo de vida!\n");
            }
            break;

        case 1:
            if (idade < 15) {
                if (porcentagem < 40.0f)
                    printf("Desanimar rapido acontece quando a coisa aperta, mas tentar de novo faz parte de crescer.\n");
                else if (porcentagem < 60.0f)
                    printf("Ja segura as pontas em varios desafios; com mais um pouquinho, vai longe!\n");
                else if (porcentagem < 80.0f)
                    printf("Muito firme para quem ainda ta crescendo! Quando empaca, procura um jeito de resolver.\n");
                else
                    printf("Que garra para a sua idade! Cai, sacode a poeira e tenta de novo ate dar certo.\n");
            } else if (idade < 60) {
                if (porcentagem < 40.0f)
                    printf("Persistencia baixa: parar no primeiro perrengue segura seu avanco. É hora de criar mais casca.\n");
                else if (porcentagem < 60.0f)
                    printf("Resiste ate certo ponto, mas ainda cede quando exige mais tempo ou esforco.\n");
                else if (porcentagem < 80.0f)
                    printf("Boa resistência: quando o problema aperta, voce nao larga mao facil.\n");
                else
                    printf("Cai, levanta, sacode a poeira e pergunta se tem mais obstaculo. Teimosia do bem!\n");
            } else {
                if (porcentagem < 40.0f)
                    printf("Sem pressa para forcar alem da conta: o mais importante e cuidar de voce no seu ritmo.\n");
                else if (porcentagem < 60.0f)
                    printf("Mostra firmeza na medida certa, escolhendo bem onde vale gastar energia.\n");
                else if (porcentagem < 80.0f)
                    printf("Bela firmeza! A vivencia deixa claro o que vale a pena sustentar ate o fim.\n");
                else
                    printf("Admiravel demais: manter persistencia tao alta nessa fase e um exemplo de forca e vivencia!\n");
            }
            break;

        case 2:
            if (idade < 15) {
                if (porcentagem < 40.0f)
                    printf("Tudo meio espalhado ainda, normal na sua idade — comecar guardando uma coisa por vez ja ajuda.\n");
                else if (porcentagem < 60.0f)
                    printf("Ja consegue separar algumas coisas, mesmo que de vez em quando vire bagunca.\n");
                else if (porcentagem < 80.0f)
                    printf("Bem organizado para a sua idade! Sabe onde estao suas coisas e o que vem primeiro.\n");
                else
                    printf("Organizacao exemplar para a sua idade! Ate os brinquedos e tarefas parecem ter lugar certo.\n");
            } else if (idade < 60) {
                if (porcentagem < 40.0f)
                    printf("Desorganizacao pesa caro: deixar tudo solto e em cima da hora so multiplica o aperto.\n");
                else if (porcentagem < 60.0f)
                    printf("Tem alguma ordem, mas ainda falta constancia para nao deixar acumular.\n");
                else if (porcentagem < 80.0f)
                    printf("Boa organizacao: voce planeja e mantem o controle da maior parte das tarefas.\n");
                else
                    printf("Aposto que cada item tem seu lugar e sua lista tem sublista. Ordem de respeito!\n");
            } else {
                if (porcentagem < 40.0f)
                    printf("Nao precisa de rigidez excessiva: uma rotina simples e leve ja resolve bem o dia a dia.\n");
                else if (porcentagem < 60.0f)
                    printf("Mantem uma ordem pratica e funcional, sem complicar o que nao precisa.\n");
                else if (porcentagem < 80.0f)
                    printf("Muito bem estruturado! Mostra cuidado e clareza para conduzir o cotidiano.\n");
                else
                    printf("De tirar o chapeu: manter esse nivel de organizacao e clareza e um grande merito!\n");
            }
            break;

        case 3:
            if (idade < 15) {
                if (porcentagem < 40.0f)
                    printf("Ser mais quieto ou timido e super normal na sua idade; cada um se solta no seu tempo.\n");
                else if (porcentagem < 60.0f)
                    printf("Conversa e brinca bem quando se sente a vontade com a turma.\n");
                else if (porcentagem < 80.0f)
                    printf("Bem sociavel! Faz amizade facil e sabe compartilhar bons momentos.\n");
                else
                    printf("Cheio de energia para fazer amigos e animar qualquer roda de conversa!\n");
            } else if (idade < 60) {
                if (porcentagem < 40.0f)
                    printf("Sociabilidade baixa: se isolar demais pode travar trocas importantes. Vale puxar mais conversa.\n");
                else if (porcentagem < 60.0f)
                    printf("Interage quando necessario, mas ainda fica mais na sua do que poderia.\n");
                else if (porcentagem < 80.0f)
                    printf("Boa facilidade de troca: sabe dialogar e trabalhar bem com outras pessoas.\n");
                else
                    printf("Puxa assunto em qualquer lugar e faz conexao facil. O mundo e o seu grupo!\n");
            } else {
                if (porcentagem < 40.0f)
                    printf("Prefere momentos mais calmos e seletivos, o que e perfeitamente natural e respeitavel.\n");
                else if (porcentagem < 60.0f)
                    printf("Mantem boas trocas sem precisar de agito o tempo todo.\n");
                else if (porcentagem < 80.0f)
                    printf("Presenca agradavel e acolhedora! Conversas com voce costumam render boas trocas.\n");
                else
                    printf("Que riqueza de convivio: manter tanta abertura e troca com as pessoas e inspirador!\n");
            }
            break;

        case 4:
            if (idade < 15) {
                if (porcentagem < 40.0f)
                    printf("Escolher ainda da duvida as vezes, e isso e parte de aprender a decidir sozinho.\n");
                else if (porcentagem < 60.0f)
                    printf("Ja consegue escolher bem na maioria das situacoes simples do dia.\n");
                else if (porcentagem < 80.0f)
                    printf("Decide com bastante seguranca para a sua idade, pensando no que vai fazer.\n");
                else
                    printf("Resolve escolhas com rapidez e clareza muito acima da media para a sua idade!\n");
            } else if (idade < 60) {
                if (porcentagem < 40.0f)
                    printf("Decisao fraca: ficar em cima do muro ou agir no impulso custa caro. Hora de avaliar melhor.\n");
                else if (porcentagem < 60.0f)
                    printf("Decide razoavelmente, mas as vezes demora demais ou pesa pouco as consequencias.\n");
                else if (porcentagem < 80.0f)
                    printf("Boa capacidade de escolha: pesa o cenario e segue em frente com firmeza.\n");
                else
                    printf("Enquanto outros passam 40 minutos em duvida, voce ja decidiu e partiu para a acao!\n");
            } else {
                if (porcentagem < 40.0f)
                    printf("Sem pressa para decidir: o importante e escolher com calma e sem peso.\n");
                else if (porcentagem < 60.0f)
                    printf("Avalia as opcoes com cautela e sem necessidade de correria.\n");
                else if (porcentagem < 80.0f)
                    printf("Escolhas ponderadas e seguras, refletindo a experiencia acumulada ao longo da vida.\n");
                else
                    printf("Clareza e seguranca admiraveis para decidir — resultado de muita experiencia de vida!\n");
            }
            break;
    }
}

void imprimirBarraColorida(float porcentagem) {
    int preenchidos = (int)((porcentagem / 100.0f) * 33);

    char cor[20];
    if (porcentagem < 45.0f) {
        strcpy(cor, "\033[36m");
    } else if (porcentagem < 75.0f ) {
        strcpy(cor, "\033[33m");
    } else {
        strcpy(cor, "\033[32m");
    }

    printf("%s", cor);
    for (int i = 0; i < 33; i++) {
        if (i < preenchidos) {
            printf("#");
        } else {
            printf("-");
        }
    }
    printf("\033[0m\n\n");
}

void gerarRelatorio(Usuario usuario, Categoria categoria[], Atividades atividades[], int numeroInteracoes){
    float porcentagemNivel[5];
    for(int i = 0; i < 5; i++){
        porcentagemNivel[i] = calcularNivel(categoria, i);
    }
    float maior = -1.0f;
    int categoriaComMaiorPorcentagem = 0;
    for(int i = 0; i < 5; i++){
        if(porcentagemNivel[i] > maior){
            maior = porcentagemNivel[i];
            categoriaComMaiorPorcentagem = i;
        }
    }

    int maiorNumAtividades[MAX_ATIVIDADES] = {0}, maiorQuantidade = 0, atividadeMaisEscolhida = 0;
    for(int i = 0; i < MAX_ATIVIDADES; i++){
        if(atividades[i].quantidadeDeVezesEscolhidas > maiorQuantidade){
            maiorQuantidade = atividades[i].quantidadeDeVezesEscolhidas;
            atividadeMaisEscolhida = i;
        }
        maiorNumAtividades[i] = atividades[i].quantidadeDeVezesEscolhidas;
    }

    printf("=================================\n");
    printf("              PERFIL             \n");
    printf("=================================\n\n");
    printf("Usuário: %s\n", usuario.nome);
    printf("Idade: %d\n", usuario.idade);
    printf("Atividade preferida: %s\n", atividades[atividadeMaisEscolhida].nome);
    printf("Comportamento predominante: %s\n\n", categoria[categoriaComMaiorPorcentagem].nome);
    fflush(stdout);
    pausarSegundos(1);
    system("cls");

    for(int i=0; i < 5; i++){
        printf("=================================\n");
        printf("              PERFIL             \n");
        printf("=================================\n\n");
        printf("Usuário: %s\n", usuario.nome);
        printf("Idade: %d\n", usuario.idade);
        printf("Atividade preferida: %s\n", atividades[atividadeMaisEscolhida].nome);
        printf("Comportamento predominante: %s\n\n", categoria[categoriaComMaiorPorcentagem].nome);
        printf("Gerando relatório");
        printf(".");
        fflush(stdout);
        pausarSegundos(1);
        printf(".");
        fflush(stdout);
        pausarSegundos(1);
        printf(".");
        fflush(stdout);
        pausarSegundos(1.5);
        system("cls");
    }

    printf("=================================\n");
    printf("              PERFIL             \n");
    printf("=================================\n\n");
    printf("Usuário: %s\n", usuario.nome);
    printf("Idade: %d\n", usuario.idade);
    printf("Atividade preferida: %s\n", atividades[atividadeMaisEscolhida].nome);
    printf("Comportamento predominante: %s\n\n", categoria[categoriaComMaiorPorcentagem].nome);

    printf("=================================\n");
    printf("            RELÁTORIO            \n");
    printf("=================================\n\n");

    printf("Nível de %s       %.1f%%\n\n", categoria[categoriaComMaiorPorcentagem].nome, maior);
    imprimirBarraColorida(maior);
    mensagemIdade(usuario.idade, categoria, categoriaComMaiorPorcentagem, maior);

}

int main(){
    setlocale(LC_ALL, "Portuguese_Brazil.1252");

    Categoria categorias[MAX_CATEGORIAS];
    Atividades atividades[MAX_ATIVIDADES];

    //TESTAR ESSA FUNCIONALIDADE
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    int atividadesEscolhidasAntes[MAX_ATIVIDADES][MAX_ATIVIDADES];
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    Questao questoes[50];
    Usuario usuario;

    criandoCategorias(categorias);
    criandoAtividades(atividades);
    criandoQuestoes(questoes);

    //inicializarSistema();
    cadastrarUsuario(&usuario);
    int numeroInteracoes = escolherNumeroDeInteracoes();
    int valoresTemporarios[2] = {0}, contIntercaoes = 0;

    srand((unsigned int)time(NULL));
    int questaoEscolhida = -1;

    int questoesJaEscolhidas[50] = {0};
    for(int i = 0; i < 50; i++){
        questoesJaEscolhidas[i] = -2;
    }
    int indiceDeNumerosEscolhidos = 0;

    while(numeroInteracoes > 0){
        int questaoJaFoiEscolhida = 1, contInteracoes = 0;
        if(questaoEscolhida < 0 || verificarSeQuestaoJaFoiSelecionada(questaoEscolhida, questoesJaEscolhidas)){
            while(questaoJaFoiEscolhida){
                questaoEscolhida = rand() % 50;
                questaoJaFoiEscolhida = verificarSeQuestaoJaFoiSelecionada(questaoEscolhida, questoesJaEscolhidas);
            }
        }

        if(indiceDeNumerosEscolhidos < 50){
            questoesJaEscolhidas[indiceDeNumerosEscolhidos] = questaoEscolhida;
            indiceDeNumerosEscolhidos++;
        }

        mostrarQuestaos(questoes, questaoEscolhida, categorias);
        questaoEscolhida = escolherAlternativa(questoes, categorias, atividades, questaoEscolhida, valoresTemporarios, contInteracoes);
        contInteracoes++;
        if(contInteracoes > 1){
            atividadesEscolhidasAntes[valoresTemporarios[0]][valoresTemporarios[1]]++;
            contInteracoes = 0;
        }
        numeroInteracoes--;
    }
    pausarSegundos(1);
    system("cls");
    gerarRelatorio(usuario, categorias, atividades, numeroInteracoes);

    return 0;
}
