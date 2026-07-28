#include "veiculo.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// a mesma ideia do servico - usamos ponteiros para funcoes
// para que um veiculo generico possa ser carro, moto ou van

struct Veiculo {
    void *dado;  // o veiculo especifico (carro, moto, van)
    
    // ponteiros para funcoes especificas de cada tipo
    func_ptr_anoVeiculo anoVeiculo;
    func_ptr_codVeiculo codVeiculo;
    func_ptr_notaMediaVeiculo notaMedia;
    func_ptr_nomeVeiculo nome;
    func_ptr_assentosVeiculo assentos;
    func_ptr_kmVeiculo km;
    func_ptr_marcaVeiculo marca;
    func_ptr_printaVeiculo printaVeiculo;
    func_ptr_restricaoAssinaturaVeiculo restricaoAssinatura;
    func_ptr_tipoVeiculo tipoVeiculo;
    func_ptr_restricaoIdadeVeiculo restricaoIdade;
    func_ptr_liberaVeiculo liberaVeiculo;
    
    // vetor de avaliacoes do veiculo
    tAvaliacao **avaliacoes;
    int qtdAvaliacoes;
    int capacidadeAvaliacoes;
};

#define CAPACIDADE_INICIAL_AVALIACOES 5

// cria um veiculo generico - recebe o dado especifico e todas as funcoes
tVeiculo *criaVeiculo(void *dado,
                      func_ptr_anoVeiculo anoVeiculo,
                      func_ptr_codVeiculo codVeiculo,
                      func_ptr_notaMediaVeiculo notaMedia,
                      func_ptr_nomeVeiculo nome,
                      func_ptr_assentosVeiculo assentos,
                      func_ptr_kmVeiculo km,
                      func_ptr_marcaVeiculo marca,
                      func_ptr_printaVeiculo printaVeiculo,
                      func_ptr_restricaoAssinaturaVeiculo restricaoAssinatura,
                      func_ptr_tipoVeiculo tipoVeiculo,
                      func_ptr_restricaoIdadeVeiculo restricaoIdade,
                      func_ptr_liberaVeiculo liberaVeiculo) {
    
    if (dado == NULL)
    return NULL;
    
    tVeiculo *v = (tVeiculo*)malloc(sizeof(tVeiculo));
    if(v == NULL)
    return v;
    
    // guarda o dado e as funcoes
    v->dado = dado;
    v->anoVeiculo = anoVeiculo;
    v->codVeiculo = codVeiculo;
    v->notaMedia = notaMedia;
    v->nome = nome;
    v->assentos = assentos;
    v->km = km;
    v->marca = marca;
    v->printaVeiculo = printaVeiculo;
    v->restricaoAssinatura = restricaoAssinatura;
    v->tipoVeiculo = tipoVeiculo;
    v->restricaoIdade = restricaoIdade;
    v->liberaVeiculo = liberaVeiculo;
    
    // inicializa o vetor de avaliacoes
    v->capacidadeAvaliacoes = CAPACIDADE_INICIAL_AVALIACOES;
    v->qtdAvaliacoes = 0;
    v->avaliacoes = (tAvaliacao**)malloc(v->capacidadeAvaliacoes * sizeof(tAvaliacao*));
    
    return v;
}

// funcoes que chamam as funcoes especificas atraves dos ponteiros
TipoAssinatura getRestricaoAssinaturaVeiculo(tVeiculo *v) {
    return v->restricaoAssinatura(v->dado);
}

void printaVeiculo(tVeiculo *v) {
    if (v && v->printaVeiculo) {
        v->printaVeiculo(v->dado);
    }
}

char getTipoVeiculoLetra(tVeiculo *v) {
    return v->tipoVeiculo();
}

char *getCodVeiculo(tVeiculo *v) {
    return v->codVeiculo(v->dado);
}

TipoUsuario getRestricaoIdadeVeiculo(tVeiculo *v) {
    return v->restricaoIdade(v->dado);
}

char *getNomeVeiculo(tVeiculo *v) {
    return v->nome(v->dado);
}

// calcula a nota media a partir das avaliacoes armazenadas
float getNotaMediaVeiculo(tVeiculo *v) {
    float soma = 0.0f;
    if(v->qtdAvaliacoes == 0)
    {
        return 0.00;
    }
    for (int i = 0; i < v->qtdAvaliacoes; i++) {
        soma += getNotaAvaliacao(v->avaliacoes[i]);
    }
    return soma / v->qtdAvaliacoes;
}

// insere uma avaliacao no vetor do veiculo
void inserirAvaliacaoVeiculo(tVeiculo *v, tAvaliacao *a) {
    if (!v || !a) 
    return;
    
    // se o vetor estiver cheio, dobra o tamanho
    if (v->qtdAvaliacoes >= v->capacidadeAvaliacoes) {
        v->capacidadeAvaliacoes *= 2;
        v->avaliacoes = (tAvaliacao**)realloc(v->avaliacoes, 
                        v->capacidadeAvaliacoes * sizeof(tAvaliacao*));
    }
    
    v->avaliacoes[v->qtdAvaliacoes++] = a;
}

void printaVeiculoComNota(tVeiculo *v, char *cpf) {
    if (!v || !cpf) return;
    if(v->qtdAvaliacoes > 0)
    {
       printaVeiculo(v);  
    }
}

// busca uma avaliacao especifica de um usuario
tAvaliacao *buscaNotaAvaliacaoVeiculo(tVeiculo *v, char *cpf) {
    if (!v || !cpf) return NULL;
    
    for (int i = 0; i < v->qtdAvaliacoes; i++) {
        if (strcmp(getCpfAvaliacao(v->avaliacoes[i]), cpf) == 0) {
            return v->avaliacoes[i];
        }
    }
    return NULL;
}

int getQtdAvaliacoesVeiculo(tVeiculo *v) {
    return v ? v->qtdAvaliacoes : 0;
}

tAvaliacao *getAvaliacaoPosicaoVeiculo(tVeiculo *v, int pos) {
    if (!v || pos < 0 || pos >= v->qtdAvaliacoes) return NULL;
    return v->avaliacoes[pos];
}

// libera o veiculo e todas as avaliacoes
void liberaVeiculo(tVeiculo *v) {
    if (v == NULL) 
    return;

    for (int i = 0; i < v->qtdAvaliacoes; i++) {
        liberaAvaliacao(v->avaliacoes[i]);
    }
    free(v->avaliacoes);
    
    if (v->liberaVeiculo) {
        v->liberaVeiculo(v->dado);
    }
    
    free(v);
}

// funcoes getter simples
void *getDadoVeiculo(tVeiculo *v) {
    return v->dado;
}

int getAssentosVeiculo(tVeiculo *v) {
    return v->assentos(v->dado);
}

int getAnoVeiculo(tVeiculo *v) {
    return v->anoVeiculo(v->dado);
}

float getKmVeiculo(tVeiculo *v) {
    return v->km(v->dado);
}

char *getMarcaVeiculo(tVeiculo *v) {
    return v->marca(v->dado);
}