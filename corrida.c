#include "corrida.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct Corrida {
    char *codVeiculo;
    char *nomeVeiculo;
    int duracao; 
    char *origem;
    char *destino;
    char *data;   
    int assentos;
    tAvaliacao *avaliacao;
};

tCorrida *criaCorrida(char *codVeiculo, char *nomeVeiculo, int duracao,
                       char *origem, char *destino, char *data, int assentos) {
    if (!codVeiculo || !nomeVeiculo || !origem || !destino || !data) {
        return NULL;
    }
    
    tCorrida *c = (tCorrida*)malloc(sizeof(tCorrida));
    if (!c) return NULL;
    
    c->codVeiculo = strdup(codVeiculo);
    c->nomeVeiculo = strdup(nomeVeiculo);
    c->origem = strdup(origem);
    c->destino = strdup(destino);
    c->data = strdup(data);
    c->duracao = duracao;
    c->assentos = assentos;
    c->avaliacao = NULL;
    
    return c;
}

char *getCodVeiculoCorrida(tCorrida *c) {
    return c ? c->codVeiculo : NULL;
}

char *getNomeVeiculoCorrida(tCorrida *c) {
    return c ? c->nomeVeiculo : NULL;
}

int getDuracaoCorrida(tCorrida *c) {
    return c ? c->duracao : 0;
}

char *getOrigemCorrida(tCorrida *c) {
    return c ? c->origem : NULL;
}

char *getDestinoCorrida(tCorrida *c) {
    return c ? c->destino : NULL;
}

char *getDataCorrida(tCorrida *c) {
    return c ? c->data : NULL;
}

int getAssentosCorrida(tCorrida *c) {
    return c ? c->assentos : 0;
}

tAvaliacao *getAvaliacaoCorrida(tCorrida *c) {
    return c ? c->avaliacao : NULL;
}

void setAvaliacaoCorrida(tCorrida *c, tAvaliacao *avaliacao) {
    if (c) {
        c->avaliacao = avaliacao;
    }
}

void printaCorrida(tCorrida *c) {
    if (!c) return;
    
    int horas = c->duracao / 60;
    int minutos = c->duracao % 60;
    
    printf("%s; %s; %d:%d; %s; %s; %s; %d",
           c->codVeiculo,
           c->nomeVeiculo,
           horas, minutos,
           c->origem,
           c->destino,
           c->data,
           c->assentos);
}

void liberaCorrida(tCorrida *c) {
    if (!c) return;
    
    free(c->codVeiculo);
    free(c->nomeVeiculo);
    free(c->origem);
    free(c->destino);
    free(c->data);
    if (c->avaliacao) {
        liberaAvaliacao(c->avaliacao);
    }
    free(c);
}