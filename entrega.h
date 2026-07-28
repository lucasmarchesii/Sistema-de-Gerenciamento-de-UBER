#ifndef _ENTREGA_H
#define _ENTREGA_H

#include "util.h"
#include "avaliacao.h"

/// @brief Tipo opaco que representa uma entrega
typedef struct Entrega tEntrega;

/// @brief Cria uma nova entrega
/// @param codVeiculo Código/placa do veículo
/// @param nomeVeiculo Nome do veículo
/// @param duracao Duração em minutos
/// @param origem Endereço de origem
/// @param destino Endereço de destino
/// @param data Data no formato DD/MM/AAAA
/// @param assentos Quantidade de assentos requisitados
/// @param codigoRastreio Código de rastreio da entrega
/// @return Ponteiro para a entrega criada
tEntrega *criaEntrega(char *codVeiculo, char *nomeVeiculo, int duracao,
                       char *origem, char *destino, char *data, 
                       int assentos, char *codigoRastreio);

/// @brief Retorna o código do veículo da entrega
char *getCodVeiculoEntrega(tEntrega *e);

/// @brief Retorna o nome do veículo da entrega
char *getNomeVeiculoEntrega(tEntrega *e);

/// @brief Retorna a duração da entrega em minutos
int getDuracaoEntrega(tEntrega *e);

/// @brief Retorna a origem da entrega
char *getOrigemEntrega(tEntrega *e);

/// @brief Retorna o destino da entrega
char *getDestinoEntrega(tEntrega *e);

/// @brief Retorna a data da entrega
char *getDataEntrega(tEntrega *e);

/// @brief Retorna a quantidade de assentos requisitados
int getAssentosEntrega(tEntrega *e);

/// @brief Retorna o código de rastreio da entrega
char *getCodigoRastreioEntrega(tEntrega *e);

/// @brief Retorna a avaliação associada à entrega
tAvaliacao *getAvaliacaoEntrega(tEntrega *e);

/// @brief Associa uma avaliação à entrega
void setAvaliacaoEntrega(tEntrega *e, tAvaliacao *avaliacao);

/// @brief Imprime as informações da entrega
void printaEntrega(tEntrega *e);

/// @brief Libera a memória alocada para uma entrega
void liberaEntrega(tEntrega *e);
#endif // _ENTREGA_H