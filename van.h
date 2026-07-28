#ifndef _VAN_H
#define _VAN_H
#include "util.h"
#include "veiculo.h"

typedef struct Van tVan;

tVan *criaVan(char *linha);
void liberaVan(void *dado);
int getAnoVan(void *dado);
char *getCodVan(void *dado);
char *getNomeVan(void *dado);
int getAssentosVan(void *dado);
float getKmVan(void *dado);
char *getMarcaVan(void *dado);
float getNotaMediaVan(void *dado);
void setNotaMediaVan(tVan *v, float nota);
int ComparaVan(char *placa, tVan *v);
TipoAssinatura getRestricaoAssinaturaVan(void *dado);
TipoUsuario getRestricaoIdadeVan(void *dado);
char getLetraTipoVan(void);
int getViagensFretadasVan(void *dado);
void setAssentosVan(tVan *v, int assentos);
void printaVan(void *dado);

#endif