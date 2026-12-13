# Simulador de Hábitos (em C)

Simulador interativo em **C** que aplica questionários temáticos para analisar o desempenho do usuário por categoria, a afinidade com atividades e sugerir ajustes de rotina.

## Funcionalidades

- Cadastro de usuário com validação de nome e idade.
- Escolha da quantidade de perguntas (opções prontas ou valor personalizado).
- Seleção de roteiros temáticos com sorteio inicial usando `rand()` e encadeamento entre roteiros.
- Cálculo de desempenho percentual por categoria com barra visual e média de afinidade por atividade.
- Sugestões de rotina baseadas na atividade de maior afinidade e na categoria com menor desempenho, usando matrizes de strings.
- Menu final para fazer mais interações, ver o relatório novamente ou sair do sistema.
