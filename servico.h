#ifndef _SERVICO_H
#define _SERVICO_H

#include "util.h"
#include "avaliacao.h"

/// @brief Tipo opaco que representa um serviço de transporte (corrida ou entrega)
typedef struct Servico tServico;

/// @brief Tipo de função que retorna o código do veículo do serviço
typedef char *(*func_ptr_codVeiculoServico)(void *dado);

/// @brief Tipo de função que retorna o nome do veículo do serviço
typedef char *(*func_ptr_nomeVeiculoServico)(void *dado);

/// @brief Tipo de função que retorna a duração do serviço
typedef int (*func_ptr_duracaoServico)(void *dado);

/// @brief Tipo de função que retorna a origem do serviço
typedef char *(*func_ptr_origemServico)(void *dado);

/// @brief Tipo de função que retorna o destino do serviço
typedef char *(*func_ptr_destinoServico)(void *dado);

/// @brief Tipo de função que retorna a data do serviço
typedef char *(*func_ptr_dataServico)(void *dado);

/// @brief Tipo de função que retorna a quantidade de assentos requisitados
typedef int (*func_ptr_assentosServico)(void *dado);

/// @brief Tipo de função que retorna a avaliação do serviço
typedef tAvaliacao *(*func_ptr_avaliacaoServico)(void *dado);

/// @brief Tipo de função que associa uma avaliação ao serviço
typedef void (*func_ptr_setAvaliacaoServico)(void *dado, tAvaliacao *avaliacao);

/// @brief Tipo de função que imprime um serviço específico
typedef void (*func_ptr_printaServico)(void *dado);

/// @brief Tipo de função que libera um serviço específico
typedef void (*func_ptr_liberaServico)(void *dado);

/// @brief Cria um serviço de transporte civil (corrida)
tServico *criaServicoCorrida(char *codVeiculo, char *nomeVeiculo, int duracao,
                              char *origem, char *destino, char *data, int assentos);

/// @brief Cria um serviço de entrega
tServico *criaServicoEntrega(char *codVeiculo, char *nomeVeiculo, int duracao,
                              char *origem, char *destino, char *data, 
                              int assentos, char *codigoRastreio);

/// @brief Retorna o código do veículo do serviço
char *getCodVeiculoServico(tServico *s);

/// @brief Retorna o nome do veículo do serviço
char *getNomeVeiculoServico(tServico *s);

/// @brief Retorna a duração do serviço em minutos
int getDuracaoServico(tServico *s);

/// @brief Retorna a origem do serviço
char *getOrigemServico(tServico *s);

/// @brief Retorna o destino do serviço
char *getDestinoServico(tServico *s);

/// @brief Retorna a data do serviço
char *getDataServico(tServico *s);

/// @brief Retorna a quantidade de assentos requisitados
int getAssentosServico(tServico *s);

/// @brief Retorna a avaliação associada ao serviço
tAvaliacao *getAvaliacaoServico(tServico *s);

/// @brief Associa uma avaliação ao serviço
void setAvaliacaoServico(tServico *s, tAvaliacao *avaliacao);

/// @brief Verifica se o serviço é do tipo corrida
int isCorridaServico(tServico *s);

/// @brief Verifica se o serviço é do tipo entrega
int isEntregaServico(tServico *s);

/// @brief Imprime as informações do serviço conforme especificação
void printaServico(tServico *s);

/// @brief Libera a memória alocada para um serviço
void liberaServico(tServico *s);

#endif