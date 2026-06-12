#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

Lista* criarLista() {
    Lista* lista = (Lista*)malloc(sizeof(Lista));
    if (lista == NULL) {
        printf("Erro ao alocar memoria para a lista.\n");
        return NULL;
    }
    lista->inicio = NULL;
    return lista;
}

void inserirEmprestimo(Lista* lista, Emprestimo emprestimo) {
    if (lista == NULL) return;
    NoLista* novo = (NoLista*)malloc(sizeof(NoLista));
    if (novo == NULL) {
        printf("Erro ao alocar memoria para o emprestimo.\n");
        return;
    }
    novo->emprestimo = emprestimo;
    novo->proximo = lista->inicio;
    lista->inicio = novo;
}

void listarEmprestimos(Lista* lista) {
    if (lista == NULL || listaVazia(lista)) {
        printf("Nenhum emprestimo registrado.\n");
        return;
    }
    printf("=== Historico de Emprestimos ===\n");
    NoLista* atual = lista->inicio;
    int numero = 1;
    while (atual != NULL) {
        printf("%d. Usuario: %s | Codigo: %d | Titulo: %s\n",
               numero,
               atual->emprestimo.nomeUsuario,
               atual->emprestimo.codigoLivro,
               atual->emprestimo.tituloLivro);
        atual = atual->proximo;
        numero++;
    }
}

int listaVazia(Lista* lista) {
    if (lista == NULL) return 1;
    return lista->inicio == NULL;
}
