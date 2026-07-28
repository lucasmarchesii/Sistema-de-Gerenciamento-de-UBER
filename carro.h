#ifndef _CARRO_H
#define _CARRO_H

#include "util.h"
#include "veiculo.h"

typedef struct Carro tCarro;

tCarro *criaCarro(char *linha);
void liberaCarro(void *dado);
int getAnoCarro(void *dado);
char *getCodCarro(void *dado);
char *getNomeCarro(void *dado);
int getAssentosCarro(void *dado);
float getKmCarro(void *dado);
char *getMarcaCarro(void *dado);
float getNotaMediaCarro(void *dado);
int comparaPlacaCarro(void *dado, char *placa);
TipoAssinatura getRestricaoAssinaturaCarro(void *dado);
TipoUsuario getRestricaoIdadeCarro(void *dado);
char getLetraTipoCarro(void);
void printaCarro(void *dado);

#endif
