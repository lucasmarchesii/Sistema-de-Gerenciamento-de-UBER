#ifndef _CORRIDA_H
#define _CORRIDA_H

#include "util.h"
#include "avaliacao.h"

/// @brief Tipo opaco que representa uma corrida (transporte civil)
typedef struct Corrida tCorrida;

/// @brief Cria uma nova corrida
/// @param codVeiculo Código/placa do veículo
/// @param nomeVeiculo Nome do veículo
/// @param duracao Duração em minutos
/// @param origem Endereço de origem
/// @param destino Endereço de destino
/// @param data Data no formato DD/MM/AAAA
/// @param assentos Quantidade de assentos requisitados
/// @return Ponteiro para a corrida criada
tCorrida *criaCorrida(char *codVeiculo, char *nomeVeiculo, int duracao,
                       char *origem, char *destino, char *data, int assentos);

/// @brief Retorna o código do veículo da corrida
char *getCodVeiculoCorrida(tCorrida *c);

/// @brief Retorna o nome do veículo da corrida
char *getNomeVeiculoCorrida(tCorrida *c);

/// @brief Retorna a duração da corrida em minutos
int getDuracaoCorrida(tCorrida *c);

/// @brief Retorna a origem da corrida
char *getOrigemCorrida(tCorrida *c);

/// @brief Retorna o destino da corrida
char *getDestinoCorrida(tCorrida *c);

/// @brief Retorna a data da corrida
char *getDataCorrida(tCorrida *c);

/// @brief Retorna a quantidade de assentos requisitados
int getAssentosCorrida(tCorrida *c);

/// @brief Retorna a avaliação associada à corrida
tAvaliacao *getAvaliacaoCorrida(tCorrida *c);

/// @brief Associa uma avaliação à corrida
void setAvaliacaoCorrida(tCorrida *c, tAvaliacao *avaliacao);

/// @brief Imprime as informações da corrida
void printaCorrida(tCorrida *c);

/// @brief Libera a memória alocada para uma corrida
void liberaCorrida(tCorrida *c);

#endif // _CORRIDA_H