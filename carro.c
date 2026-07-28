#include "carro.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "servico.h"
#include "util.h"


struct Carro
{
    int restricao_assinatura, restricao_idade, ano_fabricacao, qtd_assentos, 
    pet_friendly, transportes_intermunicipais, ar_condicionado, disponibilidade_4_passageiros, step;
    char *nome, *marca, *condicao_pneu, *placa;
    float nota, quilometragem;
};

tCarro *criaCarro(char *linha)
{
    tCarro *c = malloc(sizeof(tCarro));
    if (c == NULL)
        return NULL;
    
    c->placa = malloc(sizeof(char) * (MAX_COD_VEICULO + 1));
    c->marca = malloc(sizeof(char) * (MAX_MARCA + 1));
    c->nome = malloc(sizeof(char) * (MAX_NOME + 1));
    c->condicao_pneu = malloc(sizeof(char) * (MAX_CONDICAO_PNEUS + 1));
    
    
    c->nota = 0.0;
    char kmStr[32];
    //C; #CAR000001; SAVEIRO OUTRO CONDUTOR; VOLKSWAGEN; 0; 0; 2002; 170000,00; 5; 0; 0; 0; 1; 07/2024; 1
    sscanf(linha,
           " #%[^;]; %[^;]; %[^;]; %d; %d; %d; %[^;]; %d; %d; %d; %d; %d; %[^;]; %d",
           c->placa,
           c->nome,
           c->marca,
           &c->restricao_assinatura,
           &c->restricao_idade,
           &c->ano_fabricacao,
           kmStr,
           &c->qtd_assentos,
           &c->pet_friendly,
           &c->transportes_intermunicipais,
           &c->ar_condicionado,
           &c->disponibilidade_4_passageiros,
           c->condicao_pneu,
           &c->step);   

    int campos =  sscanf(linha,
           " #%[^;]; %[^;]; %[^;]; %d; %d; %d; %[^;]; %d; %d; %d; %d; %d; %[^;]; %d",
           c->placa,
           c->nome,
           c->marca,
           &c->restricao_assinatura,
           &c->restricao_idade,
           &c->ano_fabricacao,
           kmStr,
           &c->qtd_assentos,
           &c->pet_friendly,
           &c->transportes_intermunicipais,
           &c->ar_condicionado,
           &c->disponibilidade_4_passageiros,
           c->condicao_pneu,
           &c->step);       
    
        if(campos != 14)
        {
            printf("ATRIBUTO(S) FALTANTE(S)! FAVOR INICIAR O CADASTRO NOVAMENTE.\n");
            free(c->condicao_pneu);
            free(c->nome);
            free(c->marca);
            free(c->placa);
            free(c);
            return NULL;
        }

    c->quilometragem = parseNumeroBr(kmStr);
    return c;
}

void liberaCarro(void *dado)
{
    tCarro *c = (tCarro*) dado;
    free(c->condicao_pneu);
    free(c->nome);
    free(c->marca);
    free(c->placa);
    free(c);
}

float getNotaMediaCarro(void *dado)
{
    if(!dado) return 0.00;
    tCarro *c = (tCarro*) dado;
    return c->nota;
}

int comparaPlacaCarro(void *dado, char *placa)
{
    tCarro *c = (tCarro*) dado;
    return strcmp(c->placa, placa) == 0;
}

/// @brief Retorna a restrição de assinatura de um carro.
/// @param dado Ponteiro genérico que deve ser convertido para tCarro*.
/// @return O tipo de assinatura exigido pelo carro.
TipoAssinatura getRestricaoAssinaturaCarro(void *dado)
{
    if (!dado) return PADRAO;
    tCarro *c = (tCarro*) dado;
    return c->restricao_assinatura;
}

/// @brief Retorna a restrição de idade de um carro.
/// @param dado Ponteiro genérico que deve ser convertido para tCarro*.
/// @return O tipo de idade exigido pelo carro.
TipoUsuario getRestricaoIdadeCarro(void *dado)
{
    if (!dado) return ADULTO;
    tCarro *c = (tCarro*) dado;
    return c->restricao_idade;
}
/// @brief Retorna a letra que representa um carro.
/// @return O caractere 'C'.
char getLetraTipoCarro(void)
{
    return 'C';
}



char* getCodCarro(void *dado)
{
    tCarro *c = (tCarro*) dado;
    return c->placa;
}

char* getMarcaCarro(void *dado)
{
    tCarro *c = (tCarro*) dado;
    return c->marca;
}

float getKmCarro(void *dado)
{
    tCarro *c = (tCarro*) dado;
    return c->quilometragem;
}

int getAssentosCarro(void *dado)
{
    tCarro *c = (tCarro*) dado;
    return c->qtd_assentos;
}

char* getNomeCarro(void *dado)
{
    tCarro *c = (tCarro*) dado;
    return c->nome;
}

int getAnoCarro(void *dado)
{
    tCarro *c = (tCarro*) dado;
    return c->ano_fabricacao;
}

/// @brief Imprime as informações de um carro conforme especificação do trabalho.
/// @param dado Ponteiro genérico que deve ser convertido para tCarro*.
void printaCarro(void *dado)
{
    tCarro *c = (tCarro*) dado;

    printf("C; %s; %s; %d; %.2f; %d; %s\n",c->placa,c->nome,c->qtd_assentos,c->quilometragem,c->ano_fabricacao,c->marca);
}
