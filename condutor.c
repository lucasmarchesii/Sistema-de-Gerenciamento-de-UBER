#include "condutor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACIDADE_INICIAL_VEICULOS 5

struct Condutor {
    char *nome;
    char *cnpj;
    char *telefone;
    char *endereco;
    char *nomeUsuario;
    char *senha;
    
    int numVeiculosOfertados;
    tVeiculo **veiculos;
    int qtdVeiculos;
    int capacidadeVeiculos;
};

tCondutor *criaCondutor(char *linha) {
    tCondutor *c = malloc(sizeof(tCondutor));
    if (!c) return NULL;
    
    c->nome = malloc(sizeof(char) * (MAX_NOME + 1));
    c->cnpj = malloc(sizeof(char) * (MAX_CNPJ + 1));
    c->telefone = malloc(sizeof(char) * (MAX_TELEFONE + 1));
    c->endereco = malloc(sizeof(char) * (MAX_ENDERECO + 1));
    c->nomeUsuario = malloc(sizeof(char) * (MAX_NOME_USUARIO + 1));
    c->senha = malloc(sizeof(char) * (MAX_SENHA + 1));
    
    c->capacidadeVeiculos = CAPACIDADE_INICIAL_VEICULOS;
    c->qtdVeiculos = 0;
    c->veiculos = malloc(sizeof(tVeiculo*) * c->capacidadeVeiculos);
    c->numVeiculosOfertados = 0;
    
    sscanf(linha,
           "%[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]",
           c->nome,
           c->cnpj,
           c->telefone,
           c->endereco,
           c->nomeUsuario,
           c->senha);
    int campos = sscanf(linha,
           "%[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]",
           c->nome,
           c->cnpj,
           c->telefone,
           c->endereco,
           c->nomeUsuario,
           c->senha);
           if(campos != 6)
           {
            printf("ATRIBUTO(S) FALTANTE(S)! FAVOR INICIAR O CADASTRO NOVAMENTE.\n");
            liberaCondutor(c);
            return NULL;
           }
           
    return c;
}

void liberaCondutor(tCondutor *c) {
    if (!c) return;
    
    free(c->nome);
    free(c->cnpj);
    free(c->telefone);
    free(c->endereco);
    free(c->nomeUsuario);
    free(c->senha);
    
    // Os veiculos pertencem ao sistema; o condutor guarda apenas referencias.
    free(c->veiculos);
    
    free(c);
}

char *getCnpjCondutor(tCondutor *c) {
    return c ? c->cnpj : NULL;
}

char *getNomeCondutor(tCondutor *c) {
    return c ? c->nome : NULL;
}

char *getSenhaCondutor(tCondutor *c) {
    return c ? c->senha : NULL;
}

char *getNomeUsuarioCondutor(tCondutor *c) {
    return c ? c->nomeUsuario : NULL;
}

void adicionarVeiculoCondutor(tCondutor *c, tVeiculo *v) {
    if (!c || !v) return;
    
    if (c->qtdVeiculos >= c->capacidadeVeiculos) {
        c->capacidadeVeiculos *= 2;
        c->veiculos = realloc(c->veiculos, 
                               sizeof(tVeiculo*) * c->capacidadeVeiculos);
    }
    
    c->veiculos[c->qtdVeiculos++] = v;
    c->numVeiculosOfertados = c->qtdVeiculos;
}

tVeiculo *getVeiculoCondutor(tCondutor *c, char *placa) {
    if (!c || !placa) return NULL;
    
    for (int i = 0; i < c->qtdVeiculos; i++) {
        if (strcmp(getCodVeiculo(c->veiculos[i]), placa) == 0) {
            return c->veiculos[i];
        }
    }
    return NULL;
}

int getQtdVeiculosCondutor(tCondutor *c) {
    return c ? c->qtdVeiculos : 0;
}

tVeiculo *getVeiculoPosicaoCondutor(tCondutor *c, int pos) {
    if (!c || pos < 0 || pos >= c->qtdVeiculos) return NULL;
    return c->veiculos[pos];
}

int veiculoPertenceCondutor(tCondutor *c, char *placa) {
    if (!c || !placa) return 0;
    
    for (int i = 0; i < c->qtdVeiculos; i++) {
        if (strcmp(getCodVeiculo(c->veiculos[i]), placa) == 0) {
            return 1;
        }
    }
    return 0;
}

/*void atualizarAssentosVanCondutor(tCondutor *c, char *placa, int novosAssentos) {
    if (!c || !placa) return;
    
    for (int i = 0; i < c->qtdVeiculos; i++) {
        if (strcmp(getCodVeiculo(c->veiculos[i]), placa) == 0) {
            if (getTipoVeiculoLetra(c->veiculos[i]) == 'V') {
                // setAssentosVan(getDadoVeiculo(c->veiculos[i]), novosAssentos);
            }
            return;
        }
    }
}*/

