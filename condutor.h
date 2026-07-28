#ifndef _CONDUTOR_H
#define _CONDUTOR_H

#include "util.h"
#include "veiculo.h"

typedef struct Condutor tCondutor;

tCondutor *criaCondutor(char *linha);
void liberaCondutor(tCondutor *c);
char *getCnpjCondutor(tCondutor *c);
char *getNomeCondutor(tCondutor *c);
char *getSenhaCondutor(tCondutor *c);
char *getNomeUsuarioCondutor(tCondutor *c);

// gerenciamento de veiculos
void adicionarVeiculoCondutor(tCondutor *c, tVeiculo *v);
tVeiculo *getVeiculoCondutor(tCondutor *c, char *placa);
int getQtdVeiculosCondutor(tCondutor *c);
tVeiculo *getVeiculoPosicaoCondutor(tCondutor *c, int pos);
int veiculoPertenceCondutor(tCondutor *c, char *placa);
void liberaCondutor(tCondutor *c);
void atualizarAssentosVanCondutor(tCondutor *c, char *placa, int novosAssentos);
#endif