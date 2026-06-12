# Sistema de Gerenciamento de Biblioteca

Trabalho da disciplina de Estrutura de Dados — UECE  
Professor: Bonfim Amaro Junior

## Equipe

- Aristóteles Feitosa Leal - 1700883
- Gabriel Marques Araújo - 1695518
- Victor Manoel Magalhães Timbó - 1700812

## Compilacao

```bash
gcc main.c livro.c arvore.c fila.c lista.c -o biblioteca
```

## Execucao

```bash
./biblioteca
```

## Funcionalidades implementadas

### Estruturas de Dados

- **Arvore Binaria de Busca (ABB)** — armazena os livros ordenados por codigo, com percursos em ordem, pre-ordem e pos-ordem, contagem de nos e calculo de altura
- **Fila encadeada (FIFO)** — gerencia reservas de livros indisponiveis, respeitando a ordem de chegada
- **Lista encadeada** — mantem o historico de todos os emprestimos realizados

### TAD Livro

- Criacao com alocacao dinamica
- Controle de exemplares (total e disponivel)
- Emprestimo e devolucao com verificacao de limites

### Menu interativo

1. Cadastrar novo livro (com rejeicao de codigo duplicado)
2. Buscar livro por codigo
3. Listar livros em ordem crescente de codigo (in-order)
4. Listar livros em pre-ordem
5. Listar livros em pos-ordem
6. Realizar emprestimo (com opcao de fila de reservas quando indisponivel)
7. Devolver livro (com aviso de reservas pendentes)
8. Exibir fila de reservas
9. Exibir historico de emprestimos
10. Exibir quantidade de livros cadastrados
11. Exibir altura da arvore

### Funcionalidades extras

- Liberacao adequada de memoria (free) ao encerrar o programa

## Analise de Complexidade

| Operacao          | Caso medio | Pior caso |
| ----------------- | ---------- | --------- |
| Insercao na ABB   | O(log n)   | O(n)      |
| Busca na ABB      | O(log n)   | O(n)      |
| Percurso em ordem | O(n)       | O(n)      |
| Insercao na fila  | O(1)       | O(1)      |
| Remocao da fila   | O(1)       | O(1)      |
| Insercao na lista | O(1)       | O(1)      |

O pior caso da ABB ocorre quando os livros sao inseridos em ordem crescente ou decrescente de codigo, formando uma lista encadeada (arvore degenerada).

## Limitacoes conhecidas

- Remocao de livros da ABB nao implementada
- Dados nao persistidos entre execucoes
- Atendimento automatico da fila na devolucao nao implementado
