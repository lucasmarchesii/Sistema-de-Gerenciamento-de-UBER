#include "sistema.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================
// ESTRUTURA DO SISTEMA
// ============================================================

struct Sistema {
    tUsuario *usuarios[MAX_USUARIOS];      // vetor de usuarios
    int qtd_usuarios;                      // quantos tem

    tCondutor *condutores[MAX_CONDUTORES]; // vetor de condutores
    int qtd_condutores;                    // quantos tem

    tVeiculo *veiculos[MAX_VEICULOS];      // vetor de veiculos
    int qtd_veiculos;                      // quantos tem
};

// ============================================================
// FUNCOES AUXILIARES DO VEICULO DO SISTEMA
// ============================================================

// devolve o nome do tipo do veiculo em texto (usado pra imprimir na tela)
char *nome_tipo(tVeiculo *v) {
    char tipo = getTipoVeiculoLetra(v);
    if (tipo == 'C') return "CARRO";
    if (tipo == 'M') return "MOTO";
    return "VAN";
}

// essa funcao ficou meio redundante, mas deixei separada caso precise
// tratar a km da van diferente no futuro
float km_para_mostrar(tVeiculo *v) {
    if (getTipoVeiculoLetra(v) == 'V') return getKmVeiculo(v);
    return getKmVeiculo(v);
}

// coloca o vetor de veiculos em ordem de codigo (ignora o # que fica na frente)
// resolvi fazer por insertion sort mesmo, nao precisa de nada mais rebuscado
// pq a quantidade de veiculos que aparece numa busca nunca eh muito grande
void ordena_veiculos_por_codigo(tVeiculo *vet[], int qtd) {
    int i, j;
    tVeiculo *atual;
    char *codigo_atual, *codigo_vizinho;

    for (i = 1; i < qtd; i++) {
        atual = vet[i];

        codigo_atual = getCodVeiculo(atual);
        if (codigo_atual && codigo_atual[0] == '#') codigo_atual++; // tira o # antes de comparar

        j = i - 1;
        while (j >= 0) {
            codigo_vizinho = getCodVeiculo(vet[j]);
            if (codigo_vizinho && codigo_vizinho[0] == '#') codigo_vizinho++;

            char *str_a, *str_b;
            if (codigo_atual) str_a = codigo_atual; else str_a = "";
            if (codigo_vizinho) str_b = codigo_vizinho; else str_b = "";

            // se o de tras ja for menor ou igual, para de arrastar
            if (strcmp(str_b, str_a) <= 0) break;

            vet[j + 1] = vet[j];
            j--;
        }
        vet[j + 1] = atual;
    }
}

// so imprime a linha de cabecalho da tabela de veiculos, usei em varios lugares
void cabecalho_veiculos() {
    printf("# - TIPO; ID; NOME; ASSENTOS; QUILOMETRAGEM; ANO; FABRICANTE; CONDUTOR; AVALIACAO MEDIA\n");
}

// imprime uma linha da tabela com os dados de um veiculo especifico
void linha_veiculo(int indice, tSistema *s, tVeiculo *v) {
    tCondutor *cond = buscarCondutorPorVeiculo(s, getCodVeiculo(v));
    char *cod = getCodVeiculo(v);
    
    // se o codigo tiver # na frente, tira, so quero o codigo puro
    if (cod && cod[0] == '#') cod++;

    char *cod_impresso;
    if (cod) cod_impresso = cod; else cod_impresso = "";

    printf("%d - %s #%s; %s; %d; ", indice, nome_tipo(v), cod_impresso,
           getNomeVeiculo(v), getAssentosVeiculo(v));
    imprimeFloatBr2(km_para_mostrar(v));
    printf("; %d; %s; ", getAnoVeiculo(v), getMarcaVeiculo(v));

    if (cond) {
        printf("%s (%s); ", getCnpjCondutor(cond), getNomeCondutor(cond));
    } else {
        printf("DESCONHECIDO; ");
    }
    imprimeFloatBr2(getNotaMediaVeiculo(v));
    printf("\n");
}

// pega a assinatura "de verdade" do usuario. se for infantil, olha a
// assinatura do responsavel pra ver se libera o premium
TipoAssinatura assinatura_real(tSistema *s, tUsuario *u) {
    if (!u) return PADRAO;
    if (!isInfantilUsuario(u)) return getAssinaturaUsuario(u);

    tUsuario *responsavel = buscarUsuarioPorCpf(s, getCpfResponsavelUsuario(u));
    if (responsavel && getAssinaturaUsuario(responsavel) == PREMIUM) return PREMIUM;
    return PADRAO;
}

// retorna 1 se o usuario tem direito a acessar coisa premium
int pode_premium(tSistema *s, tUsuario *u) {
    return assinatura_real(s, u) == PREMIUM;
}

// checa se o usuario pode ver esse veiculo no resultado da busca,
// considerando restricao de assinatura e de idade
int pode_ver_veiculo(tSistema *s, tUsuario *u, tVeiculo *v, int premium) {
    TipoAssinatura restricao = getRestricaoAssinaturaVeiculo(v);
    if (premium && restricao != PREMIUM) return 0;
    if (!premium && restricao != PADRAO) return 0;
    if (isInfantilUsuario(u) && getRestricaoIdadeVeiculo(v) == ADULTO) return 0;
    (void)s;
    return 1;
}

// ============================================================
// BUSCA DE VEICULOS
// ============================================================

// funcao geral de busca de veiculo, usada pelas buscas de carro/moto/van
// filtra por tipo, nome, assentos e permissao, depois ordena e imprime
void busca_veiculos(tSistema *s, char *cpf, char *nome_busca, 
                           int assentos, char tipo, int premium) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);
    tVeiculo *resultados[MAX_VEICULOS];
    int qtd = 0;

    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    if (premium && !pode_premium(s, u)) {
        printf("A CONTA DE CPF %s NAO POSSUI PERMISSAO PARA EXECUTAR ESSE COMANDO!\n", cpf);
        return;
    }

    for (int i = 0; i < s->qtd_veiculos; i++) {
        tVeiculo *v = s->veiculos[i];
        if (tipo && getTipoVeiculoLetra(v) != tipo) continue;
        if (nome_busca && nome_busca[0] && !strstr(getNomeVeiculo(v), nome_busca)) continue;
        if (getAssentosVeiculo(v) < assentos) continue;
        if (!pode_ver_veiculo(s, u, v, premium)) continue;
        resultados[qtd++] = v;
    }

    ordena_veiculos_por_codigo(resultados, qtd);
    cabecalho_veiculos();

    for (int i = 0; i < qtd; i++) {
        linha_veiculo(i + 1, s, resultados[i]);
    }
    if (qtd == 0) printf("NENHUM VEICULO ENCONTRADO!\n");
}

// ============================================================
// CONTRATOS E SERVICOS
// ============================================================

// ve se o codigo do veiculo ja ta na lista de corridas do usuario
int veiculo_na_lista(tUsuario *u, char *cod_veiculo) {
    char *alvo = cod_veiculo;
    if (alvo && alvo[0] == '#') alvo++;

    for (int i = 0; i < getQtdServicosListaUsuario(u); i++) {
        char *atual = getCodVeiculoServico(getServicoListaPosicao(u, i));
        if (atual && atual[0] == '#') atual++;
        if (strcmp(alvo, atual) == 0) return 1;
    }
    return 0;
}

// imprime uma linha da lista/historico de corridas
void linha_servico(tSistema *s, int indice, tServico *serv) {
    char *cod = getCodVeiculoServico(serv);
    tVeiculo *v = buscarVeiculoPorPlaca(s, cod);

    if (cod && cod[0] == '#') cod++;

    char *tipo_impresso, *cod_impresso;
    if (v) tipo_impresso = nome_tipo(v); else tipo_impresso = "VEICULO";
    if (cod) cod_impresso = cod; else cod_impresso = "";

    printf("%d - %s #%s; %s; ", indice, tipo_impresso,
           cod_impresso, getNomeVeiculoServico(serv));
    imprimeDuracaoCorrida(getDuracaoServico(serv));
    printf("; %s; %s; %s; %d\n",
           getOrigemServico(serv),
           getDestinoServico(serv),
           getDataServico(serv),
           getAssentosServico(serv));
}

// imprime a lista de corridas do usuario, pode ser a lista atual ou o
// historico dependendo do parametro eh_historico
void imprime_lista(tSistema *s, tUsuario *u, int eh_historico) {
    int qtd;
    if (eh_historico) qtd = getQtdServicosHistoricoUsuario(u);
    else qtd = getQtdServicosListaUsuario(u);
    int total = 0;

    if (qtd == 0) {
        printf("LISTA DE CORRIDAS VAZIA!\n");
        printf("(TOTAL 00:00 horas)\n");
        return;
    }

    if (eh_historico) printf("LISTA DE CORRIDAS REALIZADAS:\n");
    else printf("LISTA DE CORRIDAS\n");

    for (int i = 0; i < qtd; i++) {
        tServico *serv;
        if (eh_historico) serv = getServicoHistoricoPosicao(u, i);
        else serv = getServicoListaPosicao(u, i);

        linha_servico(s, i + 1, serv);
        total += getDuracaoServico(serv);
    }
    printf("(TOTAL ");
    imprimeDuracaoCorrida(total);
    printf(" horas)\n");
}

// ============================================================
// CONSTRUTORES DO ESCOPO DO PROGRAMA
// ============================================================

// aloca o sistema e zera os contadores
tSistema *criaSistema(void) {
    tSistema *s = malloc(sizeof(tSistema));
    if (!s) return NULL;
    s->qtd_usuarios = 0;
    s->qtd_condutores = 0;
    s->qtd_veiculos = 0;
    return s;
}

// libera tudo que foi alocado dentro do sistema (usuarios, condutores e veiculos)
void liberaSistema(tSistema *s) {
    if (!s) return;
    for (int i = 0; i < s->qtd_usuarios; i++) liberaUsuario(s->usuarios[i]);
    for (int i = 0; i < s->qtd_condutores; i++) liberaCondutor(s->condutores[i]);
    for (int i = 0; i < s->qtd_veiculos; i++) liberaVeiculo(s->veiculos[i]);
    free(s);
}

// ============================================================
// SISTEMA DE BUSCA DE CHAVES
// ============================================================

// procura o usuario pelo cpf, retorna NULL se nao achar
tUsuario *buscarUsuarioPorCpf(tSistema *s, char *cpf) {
    if (!s || !cpf) return NULL;
    for (int i = 0; i < s->qtd_usuarios; i++) {
        if (strcmp(getCpfUsuario(s->usuarios[i]), cpf) == 0) return s->usuarios[i];
    }
    return NULL;
}

// procura o condutor pelo cnpj
tCondutor *buscarCondutorPorCnpj(tSistema *s, char *cnpj) {
    if (!s || !cnpj) return NULL;
    for (int i = 0; i < s->qtd_condutores; i++) {
        if (strcmp(getCnpjCondutor(s->condutores[i]), cnpj) == 0) return s->condutores[i];
    }
    return NULL;
}

// acha o veiculo a partir da placa/codigo (funciona com ou sem o # na frente)
tVeiculo *buscarVeiculoPorPlaca(tSistema *s, char *placa) {
    char *alvo = placa;
    if (!s || !placa) return NULL;
    if (alvo && alvo[0] == '#') alvo++;

    for (int i = 0; i < s->qtd_veiculos; i++) {
        char *atual = getCodVeiculo(s->veiculos[i]);
        if (atual && atual[0] == '#') atual++;
        if (strcmp(atual, alvo) == 0) return s->veiculos[i];
    }
    return NULL;
}

// dado o codigo do veiculo, acha o condutor dono dele (percorre todos os
// condutores e olha a lista de veiculos de cada um)
tCondutor *buscarCondutorPorVeiculo(tSistema *s, char *placa) {
    char *alvo = placa;
    if (!s || !placa) return NULL;
    if (alvo && alvo[0] == '#') alvo++;

    for (int i = 0; i < s->qtd_condutores; i++) {
        for (int j = 0; j < getQtdVeiculosCondutor(s->condutores[i]); j++) {
            char *atual = getCodVeiculo(getVeiculoPosicaoCondutor(s->condutores[i], j));
            if (atual && atual[0] == '#') atual++;
            if (strcmp(alvo, atual) == 0) return s->condutores[i];
        }
    }
    return NULL;
}

// ============================================================
// CADASTROS
// ============================================================

// cadastra um usuario novo a partir da linha lida do arquivo/entrada.
// trata os 3 tipos (padrao, premium e infantil) e confere se os
// campos obrigatorios estao todos preenchidos antes de criar
int cadastrarUsuario(tSistema *s, char *linha, char *tipo) {
    char cpf[32];
    tUsuario *u = NULL;

    if (!s || !linha || !tipo) return 0;

    // conta quantos ; tem na linha pra saber se faltou campo
    int qtd_ponto_virgula = 0;
    for (int i = 0; linha[i]; i++) if (linha[i] == ';') qtd_ponto_virgula++;

    if (qtd_ponto_virgula < 9) {
        printf("ATRIBUTO(S) FALTANTE(S)! FAVOR INICIAR O CADASTRO NOVAMENTE.\n");
        return -1;
    }

    // pega o cpf, que eh o 2º campo da linha (depois do primeiro ;)
    char *p = linha;
    while (*p != '\0' && *p != ';') p++;
    if (*p == '\0') p = NULL;

    if (p) {
        p++;
        while (*p == ' ') p++;
        int len = 0;
        while (p[len] != ';' && p[len] != '\0' && len < 31) {
            cpf[len] = p[len];
            len++;
        }
        cpf[len] = '\0';
        while (len > 0 && cpf[len-1] == ' ') {
            cpf[--len] = '\0';
        }
    }

    if (buscarUsuarioPorCpf(s, cpf)) {
        printf("CPF JA EXISTENTE! OPERACAO NAO PERMITIDA!\n");
        return 0;
    }

    if (strcmp(tipo, "USUARIO PADRAO") == 0) {
        u = criaUsuario(linha, USUARIO_PADRAO);
    } else if (strcmp(tipo, "USUARIO PREMIUM") == 0) {
        u = criaUsuario(linha, USUARIO_PREMIUM);
    } else if (strcmp(tipo, "USUARIO INFANTIL") == 0) {
        char cpf_responsavel[32];
        
        // pega o cpf do responsavel, que fica no 9º campo da linha
        char *ptr = linha;
        int contador_campo = 0;
        while (*ptr != '\0' && contador_campo < 8) {
            if (*ptr == ';') contador_campo++;
            ptr++;
        }
        if (contador_campo < 8) ptr = NULL;

        if (ptr) {
            while (*ptr == ' ') ptr++;
            int len = 0;
            while (ptr[len] != ';' && ptr[len] != '\0' && len < 31) {
                cpf_responsavel[len] = ptr[len];
                len++;
            }
            cpf_responsavel[len] = '\0';
            while (len > 0 && cpf_responsavel[len-1] == ' ') {
                cpf_responsavel[--len] = '\0';
            }
        }

        if (!buscarUsuarioPorCpf(s, cpf_responsavel)) {
            printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
            return 0;
        }
        u = criaUsuario(linha, USUARIO_INFANTIL);
    }

    if (!u) return -1;
    s->usuarios[s->qtd_usuarios++] = u;
    printf("USUARIO CADASTRADO COM SUCESSO!\n");
    return 1;
}

// cadastra um condutor novo, confere se o cnpj ja existe antes
int cadastrarCondutor(tSistema *s, char *linha) {
    char cnpj[32];
    tCondutor *c;

    if (!s || !linha) return 0;

    // conta quantos ; tem na linha pra saber se faltou campo
    int qtd_ponto_virgula = 0;
    for (int i = 0; linha[i]; i++) if (linha[i] == ';') qtd_ponto_virgula++;

    if (qtd_ponto_virgula < 6) {
        printf("ATRIBUTO(S) FALTANTE(S)! FAVOR INICIAR O CADASTRO NOVAMENTE.\n");
        return -1;
    }

    // pega o cnpj, que eh o 2º campo da linha
    char *p = linha;
    while (*p != '\0' && *p != ';') p++;
    if (*p == '\0') p = NULL;

    if (p) {
        p++;
        while (*p == ' ') p++;
        int len = 0;
        while (p[len] != ';' && p[len] != '\0' && len < 31) {
            cnpj[len] = p[len];
            len++;
        }
        cnpj[len] = '\0';
        while (len > 0 && cnpj[len-1] == ' ') {
            cnpj[--len] = '\0';
        }
    }

    if (buscarCondutorPorCnpj(s, cnpj)) {
        printf("CNPJ JA EXISTENTE! OPERACAO NAO PERMITIDA!\n");
        return 0;
    }

    c = criaCondutor(linha);
    if (!c) return -1;

    s->condutores[s->qtd_condutores++] = c;
    printf("CONDUTOR CADASTRADO COM SUCESSO!\n");
    return 1;
}

// cadastra veiculo novo pro condutor de determinado cnpj. tambem cobre
// o caso de atualizar a quantidade de assentos de uma van ja existente
int cadastrarVeiculo(tSistema *s, char *cnpj, char *linha) {
    char tipo_str[8], placa_campo[32];
    tCondutor *cond;
    tVeiculo *existente;
    void *dado = NULL;
    tVeiculo *v = NULL;
    char *dados_veiculo;

    if (!s || !cnpj) return 0;
    cond = buscarCondutorPorCnpj(s, cnpj);
    if (!cond) {
        printf("CONDUTOR SEM CADASTRO!\n");
        return 0;
    }
    if (!linha) return 0;

    // pega o tipo do veiculo, que eh o 1º campo da linha
    char *p = linha;
    while (*p == ' ') p++;
    int len = 0;
    while (p[len] != ';' && p[len] != '\0' && len < 7) {
        tipo_str[len] = p[len];
        len++;
    }
    tipo_str[len] = '\0';
    while (len > 0 && tipo_str[len-1] == ' ') tipo_str[--len] = '\0';

    // pega a placa, que eh o 2º campo da linha
    p = linha;
    while (*p != '\0' && *p != ';') p++;
    if (*p == '\0') p = NULL;

    if (p) {
        p++;
        while (*p == ' ') p++;
        len = 0;
        while (p[len] != ';' && p[len] != '\0' && len < 31) {
            placa_campo[len] = p[len];
            len++;
        }
        placa_campo[len] = '\0';
        while (len > 0 && placa_campo[len-1] == ' ') {
            placa_campo[--len] = '\0';
        }
    }
    
    char *placa_limpa;
    if (placa_campo[0] == '#') placa_limpa = placa_campo + 1;
    else placa_limpa = placa_campo;
    existente = buscarVeiculoPorPlaca(s, placa_limpa);

    if (existente) {
        if (tipo_str[0] == 'V' && getTipoVeiculoLetra(existente) == 'V') {
            if (buscarCondutorPorVeiculo(s, placa_campo) == cond) {
                char assentos_str[16];
                
                // pega a quantidade de assentos da van, que fica no 9º campo
                char *ptr = linha;
                int contador_campo = 0;
                while (*ptr != '\0' && contador_campo < 8) {
                    if (*ptr == ';') contador_campo++;
                    ptr++;
                }
                if (contador_campo < 8) ptr = NULL;

                if (ptr) {
                    while (*ptr == ' ') ptr++;
                    int l = 0;
                    while (ptr[l] != ';' && ptr[l] != '\0' && l < 15) {
                        assentos_str[l] = ptr[l];
                        l++;
                    }
                    assentos_str[l] = '\0';
                }
                
                setAssentosVan((tVan *)getDadoVeiculo(existente), atoi(assentos_str));
                printf("VAN ATUALIZADA COM SUCESSO!\n");
                return 1;
            }
            printf("CONDUTOR NAO PODE ALTERAR ESTE VEICULO!\n");
            return 0;
        }
        printf("VEICULO JA CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return 0;
    }

    dados_veiculo = linha;
    while (*dados_veiculo != '\0' && *dados_veiculo != ';') dados_veiculo++;
    if (*dados_veiculo == '\0') return 0;
    dados_veiculo++;
    while (*dados_veiculo == ' ') dados_veiculo++;

    if (tipo_str[0] == 'C') {
        dado = criaCarro(dados_veiculo);
    } else if (tipo_str[0] == 'M') {
        dado = criaMoto(dados_veiculo);
    } else if (tipo_str[0] == 'V') {
        dado = criaVan(dados_veiculo);
    }

    if (!dado) return -1;

    if (tipo_str[0] == 'C') {
        v = criaVeiculo(dado, getAnoCarro, getCodCarro, getNotaMediaCarro,
                        getNomeCarro, getAssentosCarro, getKmCarro, getMarcaCarro,
                        printaCarro, getRestricaoAssinaturaCarro, getLetraTipoCarro,
                        getRestricaoIdadeCarro, liberaCarro);
    } else if (tipo_str[0] == 'M') {
        v = criaVeiculo(dado, getAnoMoto, getCodMoto, getNotaMediaMoto,
                        getNomeMoto, getAssentosMoto, getKmMoto, getMarcaMoto,
                        printaMoto, getRestricaoAssinaturaMoto, getLetraTipoMoto,
                        getRestricaoIdadeMoto, liberaMoto);
    } else if (tipo_str[0] == 'V') {
        v = criaVeiculo(dado, getAnoVan, getCodVan, getNotaMediaVan,
                        getNomeVan, getAssentosVan, getKmVan, getMarcaVan,
                        printaVan, getRestricaoAssinaturaVan, getLetraTipoVan,
                        getRestricaoIdadeVan, liberaVan);
    }

    if (!v) return 0;
    s->veiculos[s->qtd_veiculos++] = v;
    adicionarVeiculoCondutor(cond, v);
    printf("VEICULO CADASTRADO COM SUCESSO!\n");
    return 1;
}

// ============================================================
// BUSCAS POR TIPO
// ============================================================

// essas daqui embaixo sao so "atalhos" pra busca_veiculos, cada uma chama
// com o tipo e o premium certo pra nao ficar repetindo logica

void buscarCarros(tSistema *s, char *cpf, char *nome_busca, int assentos) {
    busca_veiculos(s, cpf, nome_busca, assentos, 'C', 0);
}

void buscarCarrosPremium(tSistema *s, char *cpf, char *nome_busca, int assentos) {
    busca_veiculos(s, cpf, nome_busca, assentos, 'C', 1);
}

void buscarMotos(tSistema *s, char *cpf, char *nome_busca, int assentos) {
    busca_veiculos(s, cpf, nome_busca, assentos, 'M', 0);
}

void buscarMotosPremium(tSistema *s, char *cpf, char *nome_busca, int assentos) {
    busca_veiculos(s, cpf, nome_busca, assentos, 'M', 1);
}

void buscarVans(tSistema *s, char *cpf, char *nome_busca, int assentos) {
    busca_veiculos(s, cpf, nome_busca, assentos, 'V', 0);
}

void buscarVansPremium(tSistema *s, char *cpf, char *nome_busca, int assentos) {
    busca_veiculos(s, cpf, nome_busca, assentos, 'V', 1);
}

// ============================================================
// BUSCA POR CONDUTOR
// ============================================================

// busca os veiculos passando pelos condutores, filtrando pelo nome do
// condutor (nao do veiculo) e pela quantidade de assentos
void busca_por_condutor(tSistema *s, char *cpf, char *nome_busca, 
                               int assentos, int premium) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);
    tVeiculo *resultados[MAX_VEICULOS];
    int qtd = 0;

    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    if (premium && !pode_premium(s, u)) {
        printf("A CONTA DE CPF %s NAO POSSUI PERMISSAO PARA EXECUTAR ESSE COMANDO!\n", cpf);
        return;
    }

    for (int i = 0; i < s->qtd_condutores; i++) {
        if (nome_busca && nome_busca[0] && 
            !strstr(getNomeCondutor(s->condutores[i]), nome_busca)) continue;
            
        for (int j = 0; j < getQtdVeiculosCondutor(s->condutores[i]); j++) {
            tVeiculo *v = getVeiculoPosicaoCondutor(s->condutores[i], j);
            if (getAssentosVeiculo(v) < assentos) continue;
            if (!pode_ver_veiculo(s, u, v, premium)) continue;
            resultados[qtd++] = v;
        }
    }

    ordena_veiculos_por_codigo(resultados, qtd);
    cabecalho_veiculos();

    for (int i = 0; i < qtd; i++) {
        linha_veiculo(i + 1, s, resultados[i]);
    }
    if (qtd == 0) printf("NENHUM VEICULO ENCONTRADO!\n");
}

// atalhos pra busca_por_condutor (padrao e premium)
void buscarCondutores(tSistema *s, char *cpf, char *nome_busca, int assentos) {
    busca_por_condutor(s, cpf, nome_busca, assentos, 0);
}

void buscarCondutoresPremium(tSistema *s, char *cpf, char *nome_busca, int assentos) {
    busca_por_condutor(s, cpf, nome_busca, assentos, 1);
}

// ============================================================
// LISTA DE CORRIDAS
// ============================================================

// mostra a lista de corridas atual (nao o historico) de um usuario
void mostrarListaCorridas(tSistema *s, char *cpf) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);
    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }
    imprime_lista(s, u, 0);
}

// adiciona uma corrida na lista do usuario, com todas as validacoes
// (veiculo existe, assentos suficientes, premium, restricao de idade etc)
void adicionarTransporteLista(tSistema *s, char *cpf, char *cod_veiculo,
                               char *origem, char *destino, int duracao, int assentos) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);
    tVeiculo *v;
    tServico *serv;
    char data[] = "10/05/2026";
    char *cod_limpo = cod_veiculo;

    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    v = buscarVeiculoPorPlaca(s, cod_veiculo);
    if (!v) {
        printf("O VEICULO %s NAO ESTA CADASTRADO!\n", cod_veiculo);
        return;
    }

    if (veiculo_na_lista(u, cod_veiculo)) return;

    if (getAssentosVeiculo(v) < assentos) {
        printf("O VEICULO %s NAO ADMITE A QUANTIDADE DE ASSENTOS REQUISITADA!\n", cod_veiculo);
        return;
    }

    if (!pode_premium(s, u) && getRestricaoAssinaturaVeiculo(v) == PREMIUM) {
        printf("NAO EH POSSIVEL ADICIONAR O VEICULO PREMIUM %s A CONTA PADRAO DO CPF %s!\n", 
               cod_veiculo, cpf);
        return;
    }

    if (isInfantilUsuario(u) && getRestricaoIdadeVeiculo(v) == ADULTO) {
        printf("NAO EH POSSIVEL ADICIONAR O VEICULO %s A CONTA INFANTIL DO CPF %s!\n", 
               cod_veiculo, cpf);
        return;
    }

    if (cod_limpo && cod_limpo[0] == '#') cod_limpo++;
    
    char cod_formatado[32];
    snprintf(cod_formatado, sizeof(cod_formatado), "#%s", cod_limpo);

    serv = criaServicoCorrida(cod_formatado, getNomeVeiculo(v), duracao,origem, destino, data, assentos);
    if (serv) adicionarServicoListaUsuario(u, serv);
    mostrarListaCorridas(s, cpf);
}

// remove uma corrida da lista do usuario pelo codigo do veiculo
void removerCorridaLista(tSistema *s, char *cpf, char *cod_veiculo) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);

    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    if (!buscarVeiculoPorPlaca(s, cod_veiculo)) {
        printf("O VEICULO NAO ESTA CADASTRADO!\n");
        mostrarListaCorridas(s, cpf);
        return;
    }

    if (!veiculo_na_lista(u, cod_veiculo)) {
        printf("O VEICULO NAO ESTA PRESENTE NA LISTA DE CORRIDAS DO USUARIO %s!\n", cpf);
        mostrarListaCorridas(s, cpf);
        return;
    }

    removerServicoListaUsuario(u, cod_veiculo);
    printf("O VEICULO %s FOI REMOVIDO DA LISTA DE CORRIDAS DO USUARIO %s!\n", 
           cod_veiculo, cpf);
    mostrarListaCorridas(s, cpf);
}

// ============================================================
// CONSUMIR CORRIDA
// ============================================================

// tira a primeira corrida da lista, imprime os dados dela, pede nota
// (se o usuario nao for infantil) e joga ela pro historico
void consumirPrimeiraCorrida(tSistema *s, char *cpf) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);
    tServico *serv;
    tCondutor *cond;
    char *cod_veiculo;

    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    if (getQtdServicosListaUsuario(u) == 0) {
        printf("LISTA DO USUARIO %s ESTA VAZIA! OPERACAO NAO PERMITIDA!\n", cpf);
        return;
    }

    serv = getPrimeiroServicoListaUsuario(u);
    cod_veiculo = getCodVeiculoServico(serv);
    cond = buscarCondutorPorVeiculo(s, cod_veiculo);

    char *nome_cond_impresso;
    if (cond) nome_cond_impresso = getNomeCondutor(cond);
    else nome_cond_impresso = "DESCONHECIDO";

    printf("CORRIDA %s REALIZADA POR %s DE %s ATE %s FOI REALIZADA PELO USUARIO #%s!\n",
           cod_veiculo,
           nome_cond_impresso,
           getOrigemServico(serv),
           getDestinoServico(serv),
           cpf);

    if (!isInfantilUsuario(u)) {
        int nota;
        printf("DIGITE UMA NOTA ENTRE 1 E 5:\n");
        if (scanf("%d", &nota) == 1) {
            if (nota >= 1 && nota <= 5) {
                tAvaliacao *avaliacao = criaAvaliacao(cpf, nota);
                tVeiculo *v = buscarVeiculoPorPlaca(s, cod_veiculo);
                setAvaliacaoServico(serv, avaliacao);
                if (v) inserirAvaliacaoVeiculo(v, avaliacao);
                incrementarAvaliacoesRealizadas(u);
                printf("CORRIDA %s AVALIADO COM NOTA %d!\n", cod_veiculo, nota);
            }
        }
    }
    consumirServicoUsuario(u);
}

// ============================================================
// RELATORIOS
// ============================================================

// confere a senha e imprime o relatorio completo do usuario
// (dados dele + lista atual + historico)
void gerarRelatorioUsuario(tSistema *s, char *cpf, char *senha) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);
    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    if (strcmp(getSenhaUsuario(u), senha) != 0) {
        printf("SENHA INCORRETA! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    printaRelatorioUsuario(u);
    imprime_lista(s, u, 0);
    imprime_lista(s, u, 1);
}

// lista todos os veiculos que o usuario tem permissao de ver, sem
// filtro nenhum de busca (so as restricoes de premium/idade mesmo)
void relatorioGeralVeiculos(tSistema *s, char *cpf) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);
    int encontrou = 0;

    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    printf("RELATORIO GERAL DE VEICULOS\n");
    for (int i = 0; i < s->qtd_veiculos; i++) {
        tVeiculo *v = s->veiculos[i];
        int premium = getRestricaoAssinaturaVeiculo(v) == PREMIUM;
        
        if (premium && !pode_premium(s, u)) continue;
        if (isInfantilUsuario(u) && getRestricaoIdadeVeiculo(v) == ADULTO) continue;

        if (!encontrou) cabecalho_veiculos();
        linha_veiculo(++encontrou, s, v);
    }
    if (!encontrou) printf("NENHUM VEICULO ENCONTRADO!\n");
}

// mostra a nota media e a lista de avaliacoes de um veiculo especifico
void relatorioAvaliacoesVeiculo(tSistema *s, char *cpf, char *cod_veiculo) {
    tUsuario *u = buscarUsuarioPorCpf(s, cpf);
    tVeiculo *v;
    tCondutor *cond;
    char *cod = cod_veiculo;

    if (!u) {
        printf("CPF NAO CADASTRADO! OPERACAO NAO PERMITIDA!\n");
        return;
    }

    v = buscarVeiculoPorPlaca(s, cod_veiculo);
    if (!v) {
        printf("NENHUM VEICULO ENCONTRADO!\n");
        return;
    }

    if (getRestricaoAssinaturaVeiculo(v) == PREMIUM && !pode_premium(s, u)) {
        printf("USUARIO DE CPF %s NAO TEM ACESSO AO VEICULO %s! OPERACAO NAO PERMITIDA!\n", 
               cpf, cod_veiculo);
        return;
    }

    cond = buscarCondutorPorVeiculo(s, cod_veiculo);
    if (cod && cod[0] == '#') cod++;

    char *cod_impresso, *cnpj_impresso, *nome_cond_impresso;
    if (cod) cod_impresso = cod; else cod_impresso = "";
    if (cond) cnpj_impresso = getCnpjCondutor(cond); else cnpj_impresso = "000.000.000/0000-00";
    if (cond) nome_cond_impresso = getNomeCondutor(cond); else nome_cond_impresso = "DESCONHECIDO";

    printf("LISTA DE AVALIACOES DO VEICULO #%s - %s - CONDUTOR %s (%s): %.1f\n",
           cod_impresso,
           getNomeVeiculo(v),
           cnpj_impresso,
           nome_cond_impresso,
           getNotaMediaVeiculo(v));

    for (int i = 0; i < getQtdAvaliacoesVeiculo(v); i++) {
        tAvaliacao *a = getAvaliacaoPosicaoVeiculo(v, i);
        tUsuario *avaliador = buscarUsuarioPorCpf(s, getCpfAvaliacao(a));

        char *nome_avaliador;
        if (avaliador) nome_avaliador = getNomeUsuario(avaliador);
        else nome_avaliador = "DESCONHECIDO";

        printf("%d - %s - %d\n", i + 1, nome_avaliador, getNotaAvaliacao(a));
    }
}