#include "servico.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// a ideia aqui eh usar funcoes como se fossem "metodos" de uma classe
// cada servico pode ser corrida ou entrega, e as funcoes apontam para
// a implementacao correta

struct Servico {
    void *dado;  // o dado especifico (corrida ou entrega)
    
    // ponteiros para funcoes - cada um aponta para a funcao certa
    func_ptr_codVeiculoServico codVeiculo;
    func_ptr_nomeVeiculoServico nomeVeiculo;
    func_ptr_duracaoServico duracao;
    func_ptr_origemServico origem;
    func_ptr_destinoServico destino;
    func_ptr_dataServico data;
    func_ptr_assentosServico assentos;
    func_ptr_avaliacaoServico avaliacao;
    func_ptr_setAvaliacaoServico setAvaliacao;
    func_ptr_printaServico printa;
    func_ptr_liberaServico libera;
    
    int tipo; // 0 = corrida, 1 = entrega
};

// estrutura interna para corrida - so o servico enxerga
struct CorridaInterna {
    char *codVeiculo;
    char *nomeVeiculo;
    int duracao;
    char *origem;
    char *destino;
    char *data;
    int assentos;
    tAvaliacao *avaliacao;
};

// estrutura interna para entrega
struct EntregaInterna {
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

// -------- funcoes estaticas para corrida ----------
// cada funcao so pega o dado e retorna o campo certo

char *cod_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    return c->codVeiculo;
}

char *nome_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    return c->nomeVeiculo;
}

int duracao_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    return c->duracao;
}

char *origem_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    return c->origem;
}

char *destino_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    return c->destino;
}

char *data_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    return c->data;
}

int assentos_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    return c->assentos;
}

tAvaliacao *avaliacao_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    return c->avaliacao;
}

void set_avaliacao_corrida(void *dado, tAvaliacao *avaliacao) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    c->avaliacao = avaliacao;
}

void print_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    int horas = c->duracao / 60;
    int minutos = c->duracao % 60;
    
    printf("%s; %s; %02d:%02d; %s; %s; %s; %d",c->codVeiculo, c->nomeVeiculo, horas, minutos,c->origem, c->destino, c->data, c->assentos);
}

void libera_corrida(void *dado) {
    struct CorridaInterna *c = (struct CorridaInterna*)dado;
    free(c->codVeiculo);
    free(c->nomeVeiculo);
    free(c->origem);
    free(c->destino);
    free(c->data);
    free(c);
}

// -------- funcoes estaticas para entrega ----------
// mesma ideia da corrida, mas com um campo extra (codigoRastreio)

char *cod_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    return e->codVeiculo;
}

char *nome_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    return e->nomeVeiculo;
}

int duracao_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    return e->duracao;
}

char *origem_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    return e->origem;
}

char *destino_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    return e->destino;
}

char *data_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    return e->data;
}

int assentos_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    return e->assentos;
}

tAvaliacao *avaliacao_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    return e->avaliacao;
}

void set_avaliacao_entrega(void *dado, tAvaliacao *avaliacao) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    e->avaliacao = avaliacao;
}

void print_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    int horas = e->duracao / 60;
    int minutos = e->duracao % 60;
    
    printf("%s; %s; %02d:%02d; %s; %s; %s; %d; %s",e->codVeiculo, e->nomeVeiculo, horas, minutos,e->origem, e->destino, e->data, e->assentos, e->codigoRastreio);
}

void libera_entrega(void *dado) {
    struct EntregaInterna *e = (struct EntregaInterna*)dado;
    free(e->codVeiculo);
    free(e->nomeVeiculo);
    free(e->origem);
    free(e->destino);
    free(e->data);
    free(e->codigoRastreio);
    free(e);
}

// -------- funcoes publicas ----------

// cria um servico do tipo corrida
tServico *criaServicoCorrida(char *codVeiculo, char *nomeVeiculo, int duracao,
                              char *origem, char *destino, char *data, int assentos) {
    if (!codVeiculo || !nomeVeiculo || !origem || !destino || !data) return NULL;
    
    tServico *s = malloc(sizeof(tServico));
    if (!s) return NULL;
    
    struct CorridaInterna *c = malloc(sizeof(struct CorridaInterna));
    if (!c) {
        free(s);
        return NULL;
    }
    
    // copia os dados
    c->codVeiculo = strdup(codVeiculo);
    c->nomeVeiculo = strdup(nomeVeiculo);
    c->origem = strdup(origem);
    c->destino = strdup(destino);
    c->data = strdup(data);
    c->duracao = duracao;
    c->assentos = assentos;
    c->avaliacao = NULL;
    
    // configura os ponteiros para as funcoes de corrida
    s->dado = c;
    s->codVeiculo = cod_corrida;
    s->nomeVeiculo = nome_corrida;
    s->duracao = duracao_corrida;
    s->origem = origem_corrida;
    s->destino = destino_corrida;
    s->data = data_corrida;
    s->assentos = assentos_corrida;
    s->avaliacao = avaliacao_corrida;
    s->setAvaliacao = set_avaliacao_corrida;
    s->printa = print_corrida;
    s->libera = libera_corrida;
    s->tipo = 0;
    
    return s;
}

// cria um servico do tipo entrega
tServico *criaServicoEntrega(char *codVeiculo, char *nomeVeiculo, int duracao,
                              char *origem, char *destino, char *data, 
                              int assentos, char *codigoRastreio) {
    if (!codVeiculo || !nomeVeiculo || !origem || !destino || !data || !codigoRastreio) return NULL;
    
    tServico *s = malloc(sizeof(tServico));
    if (!s) return NULL;
    
    struct EntregaInterna *e = malloc(sizeof(struct EntregaInterna));
    if (!e) {
        free(s);
        return NULL;
    }
    
    // copia os dados (tem um campo a mais)
    e->codVeiculo = strdup(codVeiculo);
    e->nomeVeiculo = strdup(nomeVeiculo);
    e->origem = strdup(origem);
    e->destino = strdup(destino);
    e->data = strdup(data);
    e->codigoRastreio = strdup(codigoRastreio);
    e->duracao = duracao;
    e->assentos = assentos;
    e->avaliacao = NULL;
    
    // configura os ponteiros para as funcoes de entrega
    s->dado = e;
    s->codVeiculo = cod_entrega;
    s->nomeVeiculo = nome_entrega;
    s->duracao = duracao_entrega;
    s->origem = origem_entrega;
    s->destino = destino_entrega;
    s->data = data_entrega;
    s->assentos = assentos_entrega;
    s->avaliacao = avaliacao_entrega;
    s->setAvaliacao = set_avaliacao_entrega;
    s->printa = print_entrega;
    s->libera = libera_entrega;
    s->tipo = 1;
    
    return s;
}

// -------- funcoes getter que usam os ponteiros ----------
// todas sao simples - chamam a funcao certa atraves do ponteiro

char *getCodVeiculoServico(tServico *s) {
    if (!s) return NULL;
    return s->codVeiculo(s->dado);
}

char *getNomeVeiculoServico(tServico *s) {
    if (!s) return NULL;
    return s->nomeVeiculo(s->dado);
}

int getDuracaoServico(tServico *s) {
    if (!s) return 0;
    return s->duracao(s->dado);
}

char *getOrigemServico(tServico *s) {
    if (!s) return NULL;
    return s->origem(s->dado);
}

char *getDestinoServico(tServico *s) {
    if (!s) return NULL;
    return s->destino(s->dado);
}

char *getDataServico(tServico *s) {
    if (!s) return NULL;
    return s->data(s->dado);
}

int getAssentosServico(tServico *s) {
    if (!s) return 0;
    return s->assentos(s->dado);
}

tAvaliacao *getAvaliacaoServico(tServico *s) {
    if (!s) return NULL;
    return s->avaliacao(s->dado);
}

void setAvaliacaoServico(tServico *s, tAvaliacao *avaliacao) {
    if (!s) return;
    s->setAvaliacao(s->dado, avaliacao);
}

int isCorridaServico(tServico *s) {
    if (!s) return 0;
    return s->tipo == 0;
}

int isEntregaServico(tServico *s) {
    if (!s) return 0;
    return s->tipo == 1;
}

void printaServico(tServico *s) {
    if (!s) return;
    s->printa(s->dado);
}

void liberaServico(tServico *s) {
    if (!s) return;
    s->libera(s->dado);
    free(s);
}