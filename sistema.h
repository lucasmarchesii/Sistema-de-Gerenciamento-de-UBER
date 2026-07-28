#ifndef _SISTEMA_H
#define _SISTEMA_H

#include "usuario.h"
#include "condutor.h"
#include "veiculo.h"
#include "carro.h"
#include "moto.h"
#include "van.h"
#include "corrida.h"
#include "entrega.h"
#include "servico.h"

#define MAX_USUARIOS 100
#define MAX_CONDUTORES 100
#define MAX_VEICULOS 100

typedef struct Sistema tSistema;

tSistema *criaSistema(void);
void liberaSistema(tSistema *s);

// Cadastros
int cadastrarUsuario(tSistema *s, char *linha, char *tipo);
int cadastrarCondutor(tSistema *s, char *linha);
int cadastrarVeiculo(tSistema *s, char *cnpj, char *linha);

// Buscas
void buscarCarros(tSistema *s, char *cpf, char *nomeBusca, int assentos);
void buscarCarrosPremium(tSistema *s, char *cpf, char *nomeBusca, int assentos);
void buscarMotos(tSistema *s, char *cpf, char *nomeBusca, int assentos);
void buscarMotosPremium(tSistema *s, char *cpf, char *nomeBusca, int assentos);
void buscarVans(tSistema *s, char *cpf, char *nomeBusca, int assentos);
void buscarVansPremium(tSistema *s, char *cpf, char *nomeBusca, int assentos);
void buscarCondutores(tSistema *s, char *cpf, char *nomeBusca, int assentos);
void buscarCondutoresPremium(tSistema *s, char *cpf, char *nomeBusca, int assentos);

// Relatórios
void mostrarListaCorridas(tSistema *s, char *cpf);
void adicionarTransporteLista(tSistema *s, char *cpf, char *codVeiculo, 
                               char *origem, char *destino, int duracao, int assentos);
void removerCorridaLista(tSistema *s, char *cpf, char *codVeiculo);
void consumirPrimeiraCorrida(tSistema *s, char *cpf);
void gerarRelatorioUsuario(tSistema *s, char *cpf, char *senha);
void relatorioGeralVeiculos(tSistema *s, char *cpf);
void relatorioAvaliacoesVeiculo(tSistema *s, char *cpf, char *codVeiculo);

// Utilitários
tUsuario *buscarUsuarioPorCpf(tSistema *s, char *cpf);
tCondutor *buscarCondutorPorCnpj(tSistema *s, char *cnpj);
tVeiculo *buscarVeiculoPorPlaca(tSistema *s, char *placa);
tCondutor *buscarCondutorPorVeiculo(tSistema *s, char *placa);
void atualizarNotaMediaVeiculo(tVeiculo *v);

#endif
