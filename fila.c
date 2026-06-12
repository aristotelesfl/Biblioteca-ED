#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fila.h"

Fila* criarFila() {
    Fila* fila = (Fila*)malloc(sizeof(Fila));
    if (fila == NULL) {
        printf("Erro ao alocar memoria para a fila.\n");
        return NULL;
    }
    fila->inicio = NULL;
    fila->fim = NULL;
    return fila;
}

void enfileirarReserva(Fila* fila, Reserva reserva) {
    if (fila == NULL) return;
    NoFila* novo = (NoFila*)malloc(sizeof(NoFila));
    if (novo == NULL) {
        printf("Erro ao alocar memoria para a reserva.\n");
        return;
    }
    novo->reserva = reserva;
    novo->proximo = NULL;

    if (fila->fim == NULL) {
        fila->inicio = novo;
        fila->fim = novo;
    } else {
        fila->fim->proximo = novo;
        fila->fim = novo;
    }
}

Reserva desenfileirarReserva(Fila* fila) {
    Reserva vazia;
    memset(&vazia, 0, sizeof(Reserva));

    if (fila == NULL || filaVazia(fila)) {
        printf("Fila vazia, nenhuma reserva para remover.\n");
        return vazia;
    }

    NoFila* removido = fila->inicio;
    Reserva reserva = removido->reserva;
    fila->inicio = removido->proximo;

    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }

    free(removido);
    return reserva;
}

int filaVazia(Fila* fila) {
    if (fila == NULL) return 1;
    return fila->inicio == NULL;
}

void exibirReservas(Fila* fila) {
    if (fila == NULL || filaVazia(fila)) {
        printf("Nenhuma reserva na fila.\n");
        return;
    }
    printf("=== Fila de Reservas ===\n");
    NoFila* atual = fila->inicio;
    int posicao = 1;
    while (atual != NULL) {
        printf("%d. Usuario: %s | Codigo do Livro: %d\n",
               posicao, atual->reserva.nomeUsuario, atual->reserva.codigoLivro);
        atual = atual->proximo;
        posicao++;
    }
}
