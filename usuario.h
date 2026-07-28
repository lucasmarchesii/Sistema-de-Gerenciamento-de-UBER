#ifndef _USUARIO_H
#define _USUARIO_H

#include "util.h"
#include "servico.h"

typedef struct Usuario tUsuario;

// tipos de usuario
typedef enum {
    USUARIO_PADRAO,
    USUARIO_PREMIUM,
    USUARIO_INFANTIL
} TipoUsuarioCadastro;

tUsuario *criaUsuario(char *linha, TipoUsuarioCadastro tipo);
void liberaUsuario(tUsuario *u);
char *getCpfUsuario(tUsuario *u);
char *getNomeUsuario(tUsuario *u);
char *getSenhaUsuario(tUsuario *u);
TipoAssinatura getAssinaturaUsuario(tUsuario *u);
int isInfantilUsuario(tUsuario *u);
char *getCpfResponsavelUsuario(tUsuario *u);

void adicionarServicoListaUsuario(tUsuario *u, tServico *s);
void removerServicoListaUsuario(tUsuario *u, char *codVeiculo);
tServico *getPrimeiroServicoListaUsuario(tUsuario *u);
void consumirServicoUsuario(tUsuario *u);
int getQtdServicosListaUsuario(tUsuario *u);
tServico *getServicoListaPosicao(tUsuario *u, int pos);

void adicionarServicoHistoricoUsuario(tUsuario *u, tServico *s);
int getQtdServicosHistoricoUsuario(tUsuario *u);
tServico *getServicoHistoricoPosicao(tUsuario *u, int pos);

void incrementarCorridasRealizadas(tUsuario *u);
void incrementarAvaliacoesRealizadas(tUsuario *u);
void adicionarMinutosTotais(tUsuario *u, int minutos);
int getTotalMinutosUsuario(tUsuario *u);
int getCorridasRealizadasUsuario(tUsuario *u);
void printaListaCorridasUsuario(tUsuario *u);

void printaRelatorioUsuario(tUsuario *u);
void liberaUsuario(tUsuario *u);
int getAvaliacoesRealizadasUsuario(tUsuario *u);

#endif