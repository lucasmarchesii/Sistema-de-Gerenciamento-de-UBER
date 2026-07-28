#include "usuario.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACIDADE_INICIAL_SERVICOS 5
#define CAPACIDADE_INICIAL_HISTORICO 5

struct Usuario {
    char *nome;
    char *cpf;
    char *telefone;
    char *endereco;
    char *nomeUsuario;
    char *senha;
    char *dataNascimento;
    char *email;
    
    int tipo;  // 0: padrao, 1: premium, 2: infantil
    
    char *cartaoCredito;     // para 18+
    char *cpfResponsavel;    // para infantil
    

    int numServicosConsumidos;
    int numAvaliacoesRealizadas;
    int totalMinutos;
    

    tServico **listaServicos;
    int qtdListaServicos;
    int capacidadeListaServicos;
    

    tServico **historico;
    int qtdHistorico;
    int capacidadeHistorico;
};

tUsuario *criaUsuario(char *linha, TipoUsuarioCadastro tipo) {
    tUsuario *u = malloc(sizeof(tUsuario));
    if (!u) return NULL;

    u->nome = malloc(sizeof(char) * (MAX_NOME + 1));
    u->cpf = malloc(sizeof(char) * (MAX_CPF + 1));
    u->telefone = malloc(sizeof(char) * (MAX_TELEFONE + 1));
    u->endereco = malloc(sizeof(char) * (MAX_ENDERECO + 1));
    u->nomeUsuario = malloc(sizeof(char) * (MAX_NOME_USUARIO + 1));
    u->senha = malloc(sizeof(char) * (MAX_SENHA + 1));
    u->dataNascimento = malloc(sizeof(char) * 11); // DD/MM/AAAA + \0
    u->email = malloc(sizeof(char) * (MAX_EMAIL + 1));
    
    u->cartaoCredito = NULL;
    u->cpfResponsavel = NULL;
    u->tipo = tipo;
    
    u->numServicosConsumidos = 0;
    u->numAvaliacoesRealizadas = 0;
    u->totalMinutos = 0;
    

    u->capacidadeListaServicos = CAPACIDADE_INICIAL_SERVICOS;
    u->qtdListaServicos = 0;
    u->listaServicos = malloc(sizeof(tServico*) * u->capacidadeListaServicos);
    
    u->capacidadeHistorico = CAPACIDADE_INICIAL_HISTORICO;
    u->qtdHistorico = 0;
    u->historico = malloc(sizeof(tServico*) * u->capacidadeHistorico);
    

    if (tipo == USUARIO_INFANTIL) {
        u->cpfResponsavel = malloc(sizeof(char) * (MAX_CPF + 1));
        sscanf(linha,
               "%[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]",
               u->nome,
               u->cpf,
               u->telefone,
               u->endereco,
               u->nomeUsuario,
               u->senha,
               u->dataNascimento,
               u->email,
               u->cpfResponsavel);
            int campos = sscanf(linha,
               "%[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]",
               u->nome,
               u->cpf,
               u->telefone,
               u->endereco,
               u->nomeUsuario,
               u->senha,
               u->dataNascimento,
               u->email,
               u->cpfResponsavel);
               if(campos != 9)
            {
                printf("ATRIBUTO(S) FALTANTE(S)! FAVOR INICIAR O CADASTRO NOVAMENTE.\n");
                liberaUsuario(u);
                return NULL;
            }

    } else {
        u->cartaoCredito = malloc(sizeof(char) * (MAX_CARTAO + 1));
        sscanf(linha,
               "%[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]",
               u->nome,
               u->cpf,
               u->telefone,
               u->endereco,
               u->nomeUsuario,
               u->senha,
               u->dataNascimento,
               u->email,
               u->cartaoCredito);
                int campos = sscanf(linha,
               "%[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]; %[^;]",
               u->nome,
               u->cpf,
               u->telefone,
               u->endereco,
               u->nomeUsuario,
               u->senha,
               u->dataNascimento,
               u->email,
               u->cartaoCredito);
               if(campos != 9)
            {
                printf("ATRIBUTO(S) FALTANTE(S)! FAVOR INICIAR O CADASTRO NOVAMENTE.\n");
                liberaUsuario(u);
                return NULL;
            }
    }
    return u;
}

void liberaUsuario(tUsuario *u) {
    if (!u) return;
    
    free(u->nome);
    free(u->cpf);
    free(u->telefone);
    free(u->endereco);
    free(u->nomeUsuario);
    free(u->senha);
    free(u->dataNascimento);
    free(u->email);
    
    if (u->cartaoCredito) free(u->cartaoCredito);
    if (u->cpfResponsavel) free(u->cpfResponsavel);
    
    for (int i = 0; i < u->qtdListaServicos; i++) {
        liberaServico(u->listaServicos[i]);
    }
    free(u->listaServicos);
    
    for (int i = 0; i < u->qtdHistorico; i++) {
        liberaServico(u->historico[i]);
    }
    free(u->historico);
    
    free(u);
}

char *getCpfUsuario(tUsuario *u) {
    return u ? u->cpf : NULL;
}

char *getNomeUsuario(tUsuario *u) {
    return u ? u->nome : NULL;
}

char *getSenhaUsuario(tUsuario *u) {
    return u ? u->senha : NULL;
}

TipoAssinatura getAssinaturaUsuario(tUsuario *u) {
    if (!u) return PADRAO;
    if (u->tipo == USUARIO_PREMIUM) return PREMIUM;
    if (u->tipo == USUARIO_INFANTIL && strcmp(getCpfResponsavelUsuario(u), "PREMIUM") == 0) return PREMIUM;
    return PADRAO;
}

int isInfantilUsuario(tUsuario *u) {
    return u ? (u->tipo == USUARIO_INFANTIL) : 0;
}

char *getCpfResponsavelUsuario(tUsuario *u) {
    return u ? u->cpfResponsavel : NULL;
}

void adicionarServicoListaUsuario(tUsuario *u, tServico *s) {
    if (!u || !s) return;
    
    if (u->qtdListaServicos >= u->capacidadeListaServicos) {
        u->capacidadeListaServicos *= 2;
        u->listaServicos = realloc(u->listaServicos, 
                                    sizeof(tServico*) * u->capacidadeListaServicos);
    }
    
    u->listaServicos[u->qtdListaServicos++] = s;
}

void removerServicoListaUsuario(tUsuario *u, char *codVeiculo) {
    if (!u || !codVeiculo) return;
    
    for (int i = 0; i < u->qtdListaServicos; i++) {
        if (strcmp(getCodVeiculoServico(u->listaServicos[i]), codVeiculo) == 0) {
            liberaServico(u->listaServicos[i]);
            for (int j = i; j < u->qtdListaServicos - 1; j++) {
                u->listaServicos[j] = u->listaServicos[j + 1];
            }
            u->qtdListaServicos--;
            return;
        }
    }
}

tServico *getPrimeiroServicoListaUsuario(tUsuario *u) {
    if (!u || u->qtdListaServicos == 0) return NULL;
    return u->listaServicos[0];
}

void consumirServicoUsuario(tUsuario *u) {
    if (!u || u->qtdListaServicos == 0) return;
    
    tServico *s = u->listaServicos[0];
    
    for (int i = 0; i < u->qtdListaServicos - 1; i++) {
        u->listaServicos[i] = u->listaServicos[i + 1];
    }
    u->qtdListaServicos--;
    
    if (u->qtdHistorico >= u->capacidadeHistorico) {
        u->capacidadeHistorico *= 2;
        u->historico = realloc(u->historico, 
                                sizeof(tServico*) * u->capacidadeHistorico);
    }
    u->historico[u->qtdHistorico++] = s;
    
    
    u->numServicosConsumidos++;
    u->totalMinutos += getDuracaoServico(s);
}

int getQtdServicosListaUsuario(tUsuario *u) {
    return u->qtdListaServicos;
}

tServico *getServicoListaPosicao(tUsuario *u, int pos) {
    if (!u || pos < 0 || pos >= u->qtdListaServicos) return NULL;
    return u->listaServicos[pos];
}

void adicionarServicoHistoricoUsuario(tUsuario *u, tServico *s) {
    if (!u || !s) return;
    
    if (u->qtdHistorico >= u->capacidadeHistorico) {
        u->capacidadeHistorico *= 2;
        u->historico = realloc(u->historico, 
                                sizeof(tServico*) * u->capacidadeHistorico);
    }
    u->historico[u->qtdHistorico++] = s;
}

int getQtdServicosHistoricoUsuario(tUsuario *u) {
    return u ? u->qtdHistorico : 0;
}

tServico *getServicoHistoricoPosicao(tUsuario *u, int pos) {
    if (!u || pos < 0 || pos >= u->qtdHistorico) return NULL;
    return u->historico[pos];
}

void incrementarCorridasRealizadas(tUsuario *u) {
    if (u) u->numServicosConsumidos++;
}

void incrementarAvaliacoesRealizadas(tUsuario *u) {
    if (u) u->numAvaliacoesRealizadas++;
}

void adicionarMinutosTotais(tUsuario *u, int minutos) {
    if (u) u->totalMinutos += minutos;
}

int getTotalMinutosUsuario(tUsuario *u) {
    return u ? u->totalMinutos : 0;
}

int getCorridasRealizadasUsuario(tUsuario *u) {
    return u ? u->numServicosConsumidos : 0;
}

int getAvaliacoesRealizadasUsuario(tUsuario *u) {
    return u ? u->numAvaliacoesRealizadas : 0;
}

void printaRelatorioUsuario(tUsuario *u) {
    if (!u) return;
    
    int horas = u->totalMinutos / 60;
    int minutos = u->totalMinutos % 60;
    
    printf("RELATORIO USUARIO DE CPF %s\n", u->cpf);
    printf("NOME: %s\n", u->nome);
    printf("TELEFONE: %s\n", u->telefone);
    printf("ENDERECO: %s\n", u->endereco);
    printf("NOME DE USUARIO: %s\n", u->nomeUsuario);
    
    printf("SENHA: ");
    for (int i = 0; i < (int)strlen(u->senha); i++) {
        printf("*");
    }
    printf("\n");
    
    printf("EMAIL: %s\n", u->email);
    printf("DATA NASCIMENTO: %s\n", u->dataNascimento);
    printf("NUM. CORRIDAS REALIZADAS: %d\n", u->numServicosConsumidos);
    printf("TOTAL HORAS PERCORRIDAS: %d:%02d\n", horas, minutos);
    printf("NUM. AVALIACOES REALIZADAS: %d\n", u->numAvaliacoesRealizadas);
    
    if (u->tipo == USUARIO_INFANTIL) {
        printf("USUARIO INFANTIL ");
        if (getAssinaturaUsuario(u) == PREMIUM) {
            printf("PREMIUM\n");
        } else {
            printf("PADRAO\n");
        }
        printf("CPF RESPONSAVEL: %s\n", u->cpfResponsavel);
    } else {
        if (u->tipo == USUARIO_PREMIUM) {
            printf("USUARIO 18+ PREMIUM\n");
        } else {
            printf("USUARIO 18+ PADRAO\n");
        }
        printf("CARTAO NUM.: %s\n", u->cartaoCredito);
    }
}

void printaListaCorridasUsuario(tUsuario *u) {
    if (!u) return;
    
    int totalMinutos = 0;
    
    for (int i = 0; i < u->qtdListaServicos; i++) {
        tServico *s = u->listaServicos[i];

        printf("%d - ", i + 1);
        printaServico(s);
        printf("\n");
        
        totalMinutos += getDuracaoServico(s);
    }
    
    int totalHoras = totalMinutos / 60;
    int totalMin = totalMinutos % 60;
    printf("(TOTAL %02d:%02d horas)\n", totalHoras, totalMin);
}