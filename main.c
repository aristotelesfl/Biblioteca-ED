#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livro.h"
#include "arvore.h"
#include "fila.h"
#include "lista.h"

static void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void exibirMenu() {
    printf("\n========================================\n");
    printf("  SISTEMA DE GERENCIAMENTO DE BIBLIOTECA\n");
    printf("========================================\n");
    printf("  1.  Cadastrar novo livro\n");
    printf("  2.  Buscar livro por codigo\n");
    printf("  3.  Listar livros em ordem crescente\n");
    printf("  4.  Listar livros em pre-ordem\n");
    printf("  5.  Listar livros em pos-ordem\n");
    printf("  6.  Realizar emprestimo de livro\n");
    printf("  7.  Devolver livro\n");
    printf("  8.  Exibir fila de reservas\n");
    printf("  9.  Exibir historico de emprestimos\n");
    printf("  10. Exibir quantidade de livros\n");
    printf("  11. Exibir altura da arvore\n");
    printf("  0.  Sair\n");
    printf("========================================\n");
    printf("Opcao: ");
}

static void cadastrarLivro(Arvore* arvore) {
    int codigo, ano, quantidade;
    char titulo[100], autor[100];

    printf("\n--- Cadastro de Livro ---\n");
    printf("Codigo: ");
    if (scanf("%d", &codigo) != 1) {
        printf("Erro: codigo invalido.\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    if (buscarLivroArvore(arvore, codigo) != NULL) {
        printf("Erro: ja existe um livro com o codigo %d.\n", codigo);
        return;
    }

    printf("Titulo: ");
    fgets(titulo, 100, stdin);
    titulo[strcspn(titulo, "\n")] = '\0';

    printf("Autor: ");
    fgets(autor, 100, stdin);
    autor[strcspn(autor, "\n")] = '\0';

    printf("Ano de publicacao: ");
    if (scanf("%d", &ano) != 1) {
        printf("Erro: ano invalido.\n");
        limparBuffer();
        return;
    }

    printf("Quantidade de exemplares: ");
    if (scanf("%d", &quantidade) != 1) {
        printf("Erro: quantidade invalida.\n");
        limparBuffer();
        return;
    }

    if (quantidade <= 0) {
        printf("Erro: quantidade deve ser maior que zero.\n");
        return;
    }

    Livro* livro = criarLivro(codigo, titulo, autor, ano, quantidade);
    if (livro != NULL) {
        inserirLivroArvore(arvore, livro);
        printf("Livro cadastrado com sucesso!\n");
    }
}

static void buscarLivro(Arvore* arvore) {
    int codigo;
    printf("\n--- Busca de Livro ---\n");
    printf("Codigo do livro: ");
    scanf("%d", &codigo);

    Livro* livro = buscarLivroArvore(arvore, codigo);
    if (livro != NULL) {
        printf("\nLivro encontrado:\n");
        exibirLivro(livro);
    } else {
        printf("Livro com codigo %d nao encontrado.\n", codigo);
    }
}

static void realizarEmprestimo(Arvore* arvore, Fila* fila, Lista* historico) {
    int codigo;
    char nomeUsuario[100];

    printf("\n--- Emprestimo de Livro ---\n");
    printf("Nome do usuario: ");
    limparBuffer();
    fgets(nomeUsuario, 100, stdin);
    nomeUsuario[strcspn(nomeUsuario, "\n")] = '\0';

    printf("Codigo do livro: ");
    scanf("%d", &codigo);

    Livro* livro = buscarLivroArvore(arvore, codigo);
    if (livro == NULL) {
        printf("Livro com codigo %d nao encontrado.\n", codigo);
        return;
    }

    if (obterQuantidadeDisponivel(livro) > 0) {
        emprestarExemplar(livro);

        Emprestimo emp;
        strcpy(emp.nomeUsuario, nomeUsuario);
        emp.codigoLivro = codigo;
        strcpy(emp.tituloLivro, livro->titulo);
        inserirEmprestimo(historico, emp);

        printf("Emprestimo realizado com sucesso!\n");
        printf("Exemplares disponiveis: %d\n", obterQuantidadeDisponivel(livro));
    } else {
        char opcao;
        printf("Nenhum exemplar disponivel para o livro \"%s\".\n", livro->titulo);
        printf("Deseja entrar na fila de reservas? (s/n): ");
        scanf(" %c", &opcao);

        if (opcao == 's' || opcao == 'S') {
            Reserva res;
            strcpy(res.nomeUsuario, nomeUsuario);
            res.codigoLivro = codigo;
            enfileirarReserva(fila, res);
            printf("Reserva registrada com sucesso!\n");
        } else {
            printf("Reserva cancelada.\n");
        }
    }
}

static void devolverLivro(Arvore* arvore, Fila* fila) {
    int codigo;
    printf("\n--- Devolucao de Livro ---\n");
    printf("Codigo do livro: ");
    scanf("%d", &codigo);

    Livro* livro = buscarLivroArvore(arvore, codigo);
    if (livro == NULL) {
        printf("Livro com codigo %d nao encontrado.\n", codigo);
        return;
    }

    devolverExemplar(livro);
    printf("Livro \"%s\" devolvido com sucesso!\n", livro->titulo);
    printf("Exemplares disponiveis: %d\n", obterQuantidadeDisponivel(livro));

    if (!filaVazia(fila)) {
        NoFila* atual = fila->inicio;
        int encontrou = 0;
        while (atual != NULL) {
            if (atual->reserva.codigoLivro == codigo) {
                encontrou = 1;
                break;
            }
            atual = atual->proximo;
        }
        if (encontrou) {
            printf("Aviso: ha usuarios na fila de reservas aguardando este livro.\n");
        }
    }
}

static void liberarFila(Fila* fila) {
    if (fila == NULL) return;
    while (!filaVazia(fila)) {
        desenfileirarReserva(fila);
    }
    free(fila);
}

static void liberarLista(Lista* lista) {
    if (lista == NULL) return;
    NoLista* atual = lista->inicio;
    while (atual != NULL) {
        NoLista* temp = atual;
        atual = atual->proximo;
        free(temp);
    }
    free(lista);
}

static void liberarNos(NoArvore* no) {
    if (no == NULL) return;
    liberarNos(no->esquerda);
    liberarNos(no->direita);
    free(no->livro);
    free(no);
}

static void liberarArvore(Arvore* arvore) {
    if (arvore == NULL) return;
    liberarNos(arvore->raiz);
    free(arvore);
}

int main() {
    Arvore* arvore = criarArvore();
    Fila* fila = criarFila();
    Lista* historico = criarLista();
    int opcao;

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("\nOpcao invalida. Tente novamente.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                cadastrarLivro(arvore);
                break;
            case 2:
                buscarLivro(arvore);
                break;
            case 3:
                listarLivrosEmOrdem(arvore);
                break;
            case 4:
                listarLivrosPreOrdem(arvore);
                break;
            case 5:
                listarLivrosPosOrdem(arvore);
                break;
            case 6:
                realizarEmprestimo(arvore, fila, historico);
                break;
            case 7:
                devolverLivro(arvore, fila);
                break;
            case 8:
                exibirReservas(fila);
                break;
            case 9:
                listarEmprestimos(historico);
                break;
            case 10:
                printf("\nQuantidade de livros cadastrados: %d\n", contarLivros(arvore));
                break;
            case 11:
                printf("\nAltura da arvore: %d\n", calcularAlturaArvore(arvore));
                break;
            case 0:
                printf("\nEncerrando o sistema. Ate logo!\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    liberarArvore(arvore);
    liberarFila(fila);
    liberarLista(historico);

    return 0;
}
