#include "moto.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "servico.h"
#include "util.h"
#include "avaliacao.h"

#define MAX_AVALIACOES 100

struct Moto
{
    int restricao_assinatura, restricao_idade, ano_fabricacao, qtd_assentos, bagageiro;
    char *nome, *marca, *condicao_pneu, *placa;
    float nota, quilometragem;
    int qtd_avaliacoes;
    int capacidade_avaliacoes;
};

tMoto *criaMoto(char *linha)
{
    tMoto *m = malloc(sizeof(tMoto));
    if (m == NULL)
        return NULL;
    
    m->placa = malloc(sizeof(char) * (MAX_COD_VEICULO + 1));
    m->marca = malloc(sizeof(char) * (MAX_MARCA + 1));
    m->nome = malloc(sizeof(char) * (MAX_NOME + 1));
    m->condicao_pneu = malloc(sizeof(char) * (MAX_CONDICAO_PNEUS + 1));
    
    m->nota = 0.0;
    
    char kmStr[32];
    
    // Formato da linha: M; #PLACA; NOME; MARCA; REST_ASSINATURA; REST_IDADE; ANO; KM; ASSENTOS; COND_PNEU; BAGAGEIRO
    sscanf(linha,
            "#%[^;]; %[^;]; %[^;]; %d; %d; %d; %[^;]; %d; %[^;]; %d",
           m->placa,
           m->nome,
           m->marca,
           &m->restricao_assinatura,
           &m->restricao_idade,
           &m->ano_fabricacao,
           kmStr,
           &m->qtd_assentos,
           m->condicao_pneu,
           &m->bagageiro);

        int campos = sscanf(linha,
            "#%[^;]; %[^;]; %[^;]; %d; %d; %d; %[^;]; %d; %[^;]; %d",
           m->placa,
           m->nome,
           m->marca,
           &m->restricao_assinatura,
           &m->restricao_idade,
           &m->ano_fabricacao,
           kmStr,
           &m->qtd_assentos,
           m->condicao_pneu,
           &m->bagageiro);
           if(campos != 10)
           {
            printf("ATRIBUTO(S) FALTANTE(S)! FAVOR INICIAR O CADASTRO NOVAMENTE.\n");
            free(m->condicao_pneu);
            free(m->nome);
            free(m->marca);
            free(m->placa);
            free(m);
            return NULL;
           }
    m->quilometragem = parseNumeroBr(kmStr);
    return m;
}

void liberaMoto(void *dado)
{
    if (!dado) return;
    tMoto *m = (tMoto*) dado;
    free(m->condicao_pneu);
    free(m->nome);
    free(m->marca);
    free(m->placa);
    free(m);
}

/*void adicionarAvaliacaoMoto(tMoto *moto, tAvaliacao *avaliacao)
{
    if (!moto || !avaliacao) return;
    
    if (moto->qtd_avaliacoes >= moto->capacidade_avaliacoes) {
        moto->capacidade_avaliacoes *= 2;
        moto->avaliacoes = realloc(moto->avaliacoes, 
                                    sizeof(tAvaliacao*) * moto->capacidade_avaliacoes);
    }
    
    moto->avaliacoes[moto->qtd_avaliacoes++] = avaliacao;

    float soma = 0;
    for (int i = 0; i < moto->qtd_avaliacoes; i++) {
        soma += getNotaAvaliacao(moto->avaliacoes[i]);
    }
    moto->nota = soma / moto->qtd_avaliacoes;
}*/

float getNotaMediaMoto(void *dado)
{
    if (!dado) return 0.0f;
    tMoto *m = (tMoto*) dado;
    return m->nota;
}

TipoAssinatura getRestricaoAssinaturaMoto(void *dado)
{
    if (!dado) return PADRAO;
    tMoto *m = (tMoto*) dado;
    return m->restricao_assinatura;
}

TipoUsuario getRestricaoIdadeMoto(void *dado)
{
    if (!dado) return ADULTO;
    tMoto *m = (tMoto*) dado;
    return m->restricao_idade;
}

char getLetraTipoMoto(void)
{
    return 'M';
}

char* getCodMoto(void *dado)
{
    if (!dado) return NULL;
    tMoto *m = (tMoto*) dado;
    return m->placa;
}

char* getMarcaMoto(void *dado)
{
    if (!dado) return NULL;
    tMoto *m = (tMoto*) dado;
    return m->marca;
}

float getKmMoto(void *dado)
{
    if (!dado) return 0.0f;
    tMoto *m = (tMoto*) dado;
    return m->quilometragem;
}

int getAssentosMoto(void *dado)
{
    if (!dado) return 0;
    tMoto *m = (tMoto*) dado;
    return m->qtd_assentos;
}

char* getNomeMoto(void *dado)
{
    if (!dado) return NULL;
    tMoto *m = (tMoto*) dado;
    return m->nome;
}

int getAnoMoto(void *dado)
{
    if (!dado) return 0;
    tMoto *m = (tMoto*) dado;
    return m->ano_fabricacao;
}

void printaMoto(void *dado)
{
    if (!dado) return;
    tMoto *m = (tMoto*) dado;

    printf("M; %s; %s; %d; %.2f; %d; %s",m->placa,m->nome,m->qtd_assentos,m->quilometragem,m->ano_fabricacao,m->marca);
}
