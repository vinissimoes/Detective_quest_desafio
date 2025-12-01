# Detective_quest_desafio

Sobre o Projeto

Esse trabalho é dividido em três níveis (Novato, Aventureiro e Mestre).
A ideia geral é simular partes do jogo Detective Quest, usando diferentes estruturas de dados que a gente estudou na matéria.

Cada fase vai evoluindo em cima da anterior, então a lógica vai ficando mais elaborada conforme avançamos.

No nível mestre (o último), que é o que esse README explica melhor, a gente junta tudo:

Árvore binária -> as salas da mansão

BST (árvore de busca) -> pistas que o jogador coleta

Tabela Hash -> associa cada pista com um suspeito

Exploração interativa -> navegar, coletar pistas e decidir quem é o culpado

A ideia final é que o jogador explore os cômodos, colete pistas automaticamente e no final tente acusar alguém, e o programa verifica se faz sentido ou não.



NÍVEL NOVATO (Resumo rápido)

No primeiro nível, só criamos um mapa da mansão usando árvore binária.
O jogador:

começa no Hall de Entrada

escolhe esquerda (e) ou direita (d)

chega até um nó-folha

o programa só mostra os nomes das salas visitadas

Tudo sem pistas ainda.
É basicamente aprender a navegar entre ponteiros.




NÍVEL AVENTUREIRO (Resumo rápido)

Aqui as salas ganham pistas associadas.
E criamos uma BST só para guardar as pistas coletadas.

O jogador:

visita salas

cada sala tem uma pista (ou não)

ao visitar, a pista vai automaticamente para a árvore BST

no final, imprime todas as pistas em ordem alfabética

Ainda não tem suspeitos nem julgamentos.





NÍVEL MESTRE (Explicação detalhada)

No nível mestre, que é onde está o código principal do repositório, a gente finalmente junta tudo que aprendeu.

✔ Estruturas usadas:
 1. Árvore Binária (mapa da mansão)

Cada sala tem:

nome

pista (uma string)

ponteiro para a esquerda

ponteiro para a direita

flag “já pegou” para não pegar pista repetida

A árvore é fixa, construída no main.


2. BST para pistas coletadas

Cada pista coletada vira um nó na BST.

Ela serve para:

não repetir pista

manter tudo organizado alfabeticamente

imprimir no final da investigação


3. Hash Table de suspeitos

Aqui cada pista aponta para um suspeito, tipo:

Pista	Suspeito
Pegadas sujas…	Sr. Verde
Bilhete rasgado	Sra. Rosa

Essa tabela é criada antes do jogo começar.
O jogador não mexe nela.

 
 
 Como o jogo funciona
1- O jogador começa no Hall de Entrada

Se a sala tiver pista e ainda não foi coletada, o programa já mostra e adiciona à BST.

2- Navegar pela mansão

O jogador escolhe:

e (vai para a sala da esquerda)

d (vai para a sala da direita)

s (para e vai para a fase final)

Cada nova sala pode ter uma pista nova.

3-Terminar a exploração

O programa mostra todas as pistas pegas, em ordem alfabética.

4- Fazer uma acusação

O jogador digita um nome, por exemplo:

Sra. Rosa


O programa conta quantas pistas coletadas apontam para essa pessoa.

5- Resultado

Se tiver 2 ou mais pistas, a acusação é considerada plausível.
Senão, aparece que não tem provas suficientes.



Estrutura do Código (bem simples)
Funções principais:

criarSala -> monta uma sala com nome e pista

explorar -> navegação e coleta de pistas

inserirPista -> coloca pista na BST

mostrarPistas -> imprime pistas em ordem

colocarHash -> guarda suspeito para cada pista

buscaSuspeito -> procura o suspeito certo

contar → verifica quantas pistas apontam para o acusado

Nada muito complicado, mas junta vários conteúdos da matéria.



COMO RODAR O PROJETO

No terminal:

gcc detective_quest_mestre.c -o mestre
./mestre


