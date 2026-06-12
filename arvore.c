#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

Arvore* criarArvore() {
    Arvore* arvore = (Arvore*)malloc(sizeof(Arvore));
    if (arvore == NULL) {
        printf("Erro ao alocar memoria para a arvore.\n");
        return NULL;
    }
    arvore->raiz = NULL;
    return arvore;
}

static NoArvore* criarNoArvore(Livro* livro) {
    NoArvore* no = (NoArvore*)malloc(sizeof(NoArvore));
    if (no == NULL) {
        printf("Erro ao alocar memoria para o no.\n");
        return NULL;
    }
    no->livro = livro;
    no->esquerda = NULL;
    no->direita = NULL;
    return no;
}

static NoArvore* inserirNo(NoArvore* no, Livro* livro) {
    if (no == NULL) {
        return criarNoArvore(livro);
    }
    int codigo = obterCodigoLivro(livro);
    int codigoNo = obterCodigoLivro(no->livro);

    if (codigo < codigoNo) {
        no->esquerda = inserirNo(no->esquerda, livro);
    } else if (codigo > codigoNo) {
        no->direita = inserirNo(no->direita, livro);
    } else {
        printf("Erro: livro com codigo %d ja existe no acervo.\n", codigo);
    }
    return no;
}

void inserirLivroArvore(Arvore* arvore, Livro* livro) {
    if (arvore == NULL || livro == NULL) return;
    arvore->raiz = inserirNo(arvore->raiz, livro);
}

static Livro* buscarNo(NoArvore* no, int codigo) {
    if (no == NULL) return NULL;
    int codigoNo = obterCodigoLivro(no->livro);

    if (codigo == codigoNo) {
        return no->livro;
    } else if (codigo < codigoNo) {
        return buscarNo(no->esquerda, codigo);
    } else {
        return buscarNo(no->direita, codigo);
    }
}

Livro* buscarLivroArvore(Arvore* arvore, int codigo) {
    if (arvore == NULL) return NULL;
    return buscarNo(arvore->raiz, codigo);
}

static void emOrdem(NoArvore* no) {
    if (no == NULL) return;
    emOrdem(no->esquerda);
    exibirLivro(no->livro);
    printf("----------------------------\n");
    emOrdem(no->direita);
}

void listarLivrosEmOrdem(Arvore* arvore) {
    if (arvore == NULL || arvore->raiz == NULL) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    printf("=== Listagem Em Ordem (crescente) ===\n");
    emOrdem(arvore->raiz);
}

static void preOrdem(NoArvore* no) {
    if (no == NULL) return;
    exibirLivro(no->livro);
    printf("----------------------------\n");
    preOrdem(no->esquerda);
    preOrdem(no->direita);
}

void listarLivrosPreOrdem(Arvore* arvore) {
    if (arvore == NULL || arvore->raiz == NULL) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    printf("=== Listagem Pre-Ordem ===\n");
    preOrdem(arvore->raiz);
}

static void posOrdem(NoArvore* no) {
    if (no == NULL) return;
    posOrdem(no->esquerda);
    posOrdem(no->direita);
    exibirLivro(no->livro);
    printf("----------------------------\n");
}

void listarLivrosPosOrdem(Arvore* arvore) {
    if (arvore == NULL || arvore->raiz == NULL) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    printf("=== Listagem Pos-Ordem ===\n");
    posOrdem(arvore->raiz);
}

static int contarNos(NoArvore* no) {
    if (no == NULL) return 0;
    return 1 + contarNos(no->esquerda) + contarNos(no->direita);
}

int contarLivros(Arvore* arvore) {
    if (arvore == NULL) return 0;
    return contarNos(arvore->raiz);
}

static int alturaNo(NoArvore* no) {
    if (no == NULL) return 0;
    int altEsq = alturaNo(no->esquerda);
    int altDir = alturaNo(no->direita);
    return 1 + (altEsq > altDir ? altEsq : altDir);
}

int calcularAlturaArvore(Arvore* arvore) {
    if (arvore == NULL) return 0;
    return alturaNo(arvore->raiz);
}
