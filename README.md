#  Simulador de hábitos (em C)
Simulador interativo em linguagem C que conduz o usuário por questionários temáticos para analisar desempenho por categoria, afinidade com atividades e sugestões de rotina.

Funcionalidades
Cadastro de usuário com validação de nome e idade.
Seleção da quantidade de perguntas (pacotes fixos ou personalizado até o limite do sistema).
Navegação encadeada entre roteiros temáticos com sorteio inicial via rand().
Cálculo de desempenho percentual por categoria com barra visual e média de afinidade por atividade.
Sugestões dinâmicas de rotina baseadas na maior afinidade e na categoria a evoluir, utilizando matrizes de strings.
Menu de sessão para continuar respondendo, rever o relatório ou sair.

Estrutura do projeto
structs (Usuario, Questao, Alternativa, Categoria, Atividade, Roteiro) para organizar os dados.
Funções de entrada, validação, cálculo de métricas, geração de relatório e controle de interface no terminal.
