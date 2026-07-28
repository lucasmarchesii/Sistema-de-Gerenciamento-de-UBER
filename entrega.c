#include "entrega.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct Entrega {
    char *codVeiculo;
    char *nomeVeiculo;
    int duracao; 
    char *origem;
    char *destino;
    char *data; 
    int assentos;
    char *codigoRastreio;
    tAvaliacao *avaliacao;
};

tEntrega *criaEntrega(char *codVeiculo, char *nomeVeiculo, int duracao,
                       char *origem, char *destino, char *data, 
                       int assentos, char *codigoRastreio) {
    if (!codVeiculo || !nomeVeiculo || !origem || !destino || !data || !codigoRastreio) {
        return NULL;
    }
    
    tEntrega *e = (tEntrega*)malloc(sizeof(tEntrega));
    if (!e) return NULL;
    
    e->codVeiculo = strdup(codVeiculo);
    e->nomeVeiculo = strdup(nomeVeiculo);
    e->origem = strdup(origem);
    e->destino = strdup(destino);
    e->data = strdup(data);
    e->codigoRastreio = strdup(codigoRastreio);
    e->duracao = duracao;
    e->assentos = assentos;
    e->avaliacao = NULL;
    
    return e;
}

char *getCodVeiculoEntrega(tEntrega *e) {
    return e ? e->codVeiculo : NULL;
}

char *getNomeVeiculoEntrega(tEntrega *e) {
    return e ? e->nomeVeiculo : NULL;
}

int getDuracaoEntrega(tEntrega *e) {
    return e ? e->duracao : 0;
}

char *getOrigemEntrega(tEntrega *e) {
    return e ? e->origem : NULL;
}

char *getDestinoEntrega(tEntrega *e) {
    return e ? e->destino : NULL;
}

char *getDataEntrega(tEntrega *e) {
    return e ? e->data : NULL;
}

int getAssentosEntrega(tEntrega *e) {
    return e ? e->assentos : 0;
}

char *getCodigoRastreioEntrega(tEntrega *e) {
    return e ? e->codigoRastreio : NULL;
}

tAvaliacao *getAvaliacaoEntrega(tEntrega *e) {
    return e ? e->avaliacao : NULL;
}

void setAvaliacaoEntrega(tEntrega *e, tAvaliacao *avaliacao) {
    if (e) {
        e->avaliacao = avaliacao;
    }
}

void printaEntrega(tEntrega *e) {
    if (!e) return;
    
    int horas = e->duracao / 60;
    int minutos = e->duracao % 60;
    
    printf("%s; %s; %02d:%02d; %s; %s; %s; %d; %s",
           e->codVeiculo,
           e->nomeVeiculo,
           horas, minutos,
           e->origem,
           e->destino,
           e->data,
           e->assentos,
           e->codigoRastreio);
}

void liberaEntrega(tEntrega *e) {
    if (!e) return;
    
    free(e->codVeiculo);
    free(e->nomeVeiculo);
    free(e->origem);
    free(e->destino);
    free(e->data);
    free(e->codigoRastreio);
    if (e->avaliacao) {
        liberaAvaliacao(e->avaliacao);
    }
    free(e);
}