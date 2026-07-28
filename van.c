#include "van.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"

struct Van {
    int restricao_assinatura, restricao_idade, ano_fabricacao, qtd_assentos;
    int viagens_fretadas;
    char *nome, *marca, *placa;
    float nota, quilometragem;
};

tVan *criaVan(char *linha) {
    tVan *v = malloc(sizeof(tVan));
    if (v == NULL)
        return NULL;
    
    v->placa = malloc(sizeof(char) * (MAX_COD_VEICULO + 1));
    v->marca = malloc(sizeof(char) * (MAX_MARCA + 1));
    v->nome = malloc(sizeof(char) * (MAX_NOME + 1));
    
    v->nota = 0.0;
    
    char kmStr[32];
    
    sscanf(linha,
           "#%[^;]; %[^;]; %[^;]; %d; %d; %d; %[^;]; %d; %d",
           v->placa,
           v->nome,
           v->marca,
           &v->restricao_assinatura,
           &v->restricao_idade,
           &v->ano_fabricacao,
           kmStr,
           &v->qtd_assentos,
           &v->viagens_fretadas);

    int campos = sscanf(linha,
           "#%[^;]; %[^;]; %[^;]; %d; %d; %d; %[^;]; %d; %d",
           v->placa,
           v->nome,
           v->marca,
           &v->restricao_assinatura,
           &v->restricao_idade,
           &v->ano_fabricacao,
           kmStr,
           &v->qtd_assentos,
           &v->viagens_fretadas);

        if(campos != 9)
        {
        printf("ATRIBUTO(S) FALTANTE(S)! FAVOR INICIAR O CADASTRO NOVAMENTE.\n");
        free(v->placa);
        free(v->nome);
        free(v->marca);
        free(v);
        return NULL;
        }

    v->quilometragem = parseNumeroBr(kmStr);
    return v;
}

void liberaVan(void *dado) {
    if (!dado) return;
    tVan *v = (tVan*)dado;
    free(v->nome);
    free(v->marca);
    free(v->placa);
    free(v);
}

float getNotaMediaVan(void *dado) {
    if (!dado) return 0.0f;
    tVan *v = (tVan*)dado;
    return v->nota;
}

void setNotaMediaVan(tVan *v, float nota) {
    if (v) v->nota = nota;
}

int ComparaVan(char *placa, tVan *v) {
    if (!v || !placa) return 0;
    return strcmp(v->placa, placa) == 0;
}

TipoAssinatura getRestricaoAssinaturaVan(void *dado) {
    if (!dado) return PADRAO;
    tVan *v = (tVan*)dado;
    return v->restricao_assinatura;
}

TipoUsuario getRestricaoIdadeVan(void *dado) {
    if (!dado) return ADULTO;
    tVan *v = (tVan*)dado;
    return v->restricao_idade;
}

char getLetraTipoVan(void) {
    return 'V';
}

char* getCodVan(void *dado) {
    if (!dado) return NULL;
    tVan *v = (tVan*)dado;
    return v->placa;
}

char* getMarcaVan(void *dado) {
    if (!dado) return NULL;
    tVan *v = (tVan*)dado;
    return v->marca;
}

float getKmVan(void *dado) {
    if (!dado) return 0.0f;
    tVan *v = (tVan*)dado;
    return v->quilometragem;
}

int getAssentosVan(void *dado) {
    if (!dado) return 0;
    tVan *v = (tVan*)dado;
    return v->qtd_assentos;
}

char* getNomeVan(void *dado) {
    if (!dado) return NULL;
    tVan *v = (tVan*)dado;
    return v->nome;
}

int getAnoVan(void *dado) {
    if (!dado) return 0;
    tVan *v = (tVan*)dado;
    return v->ano_fabricacao;
}

int getViagensFretadasVan(void *dado) {
    if (!dado) return 0;
    tVan *v = (tVan*)dado;
    return v->viagens_fretadas;
}

void setAssentosVan(tVan *v, int assentos) {
    if (v) v->qtd_assentos = assentos;
}

void printaVan(void *dado) {
    if (!dado) return;
    tVan *v = (tVan*)dado;
    
    printf("V; %s; %s; %d; %.2f; %d; %s\n",v->placa,v->nome,v->qtd_assentos,v->quilometragem,v->ano_fabricacao,v->marca);
}
