#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sistema.h"

#define MAX_LINHA 512

// verifica se a linha eh um comando valido
int eh_comando(char *linha) {
    char cmd[16];
    if (sscanf(linha, "%15s", cmd) != 1) return 0;

    // lista de todos os comandos que o sistema aceita
    return strcmp(cmd, "OUT") == 0 || strcmp(cmd, "CAT") == 0 ||
           strcmp(cmd, "CAV") == 0 || strcmp(cmd, "COC") == 0 ||
           strcmp(cmd, "COCP") == 0 || strcmp(cmd, "COM") == 0 ||
           strcmp(cmd, "COMP") == 0 || strcmp(cmd, "COV") == 0 ||
           strcmp(cmd, "COVP") == 0 || strcmp(cmd, "COCD") == 0 ||
           strcmp(cmd, "COCDP") == 0 || strcmp(cmd, "MLC") == 0 ||
           strcmp(cmd, "ATL") == 0 || strcmp(cmd, "RCL") == 0 ||
           strcmp(cmd, "CPCLT") == 0 || strcmp(cmd, "GRU") == 0 ||
           strcmp(cmd, "RGV") == 0 || strcmp(cmd, "GRAV") == 0;
}

// le uma linha inteira digitada, uma letra de cada vez, ate achar o
// fim da linha ou acabar o texto. guarda o resultado em destino, sem
// o caractere de fim de linha no final (ja vem "limpo")
// devolve 0 se nao tinha mais nada pra ler, e 1 se leu alguma coisa
int le_uma_linha(char *destino, int tamanho_maximo) {
    int i = 0;
    int letra;

    while (i < tamanho_maximo - 1) {
        letra = getchar();

        if (letra == EOF) {
            if (i == 0) return 0;  // acabou tudo sem ler nada
            break;
        }

        if (letra == '\n') break;  // achou o fim da linha, para de ler

        destino[i] = letra;
        i++;
    }

    destino[i] = '\0';
    return 1;
}

// funcao principal do programa
int main() {
    tSistema *sistema = criaSistema();  // cria o sistema vazio
    char linha[MAX_LINHA];              // linha atual
    char pendente[MAX_LINHA];           // linha guardada para depois
    int tem_pendente = 0;               // tem linha pendente?

    // loop principal - fica lendo comandos ate o OUT
    while (1) {
        // se tinha uma linha guardada de antes, usa ela primeiro
        if (tem_pendente) {
            strcpy(linha, pendente);
            tem_pendente = 0;
        } else {
            // senao, le uma nova linha
            if (!le_uma_linha(linha, MAX_LINHA)) break;
        }

        char comando[16];
        char *resto;

        // pega o comando (primeira palavra)
        if (sscanf(linha, "%15s", comando) != 1) continue;
        resto = linha + strlen(comando);
        while (*resto == ' ') resto++;  // pula os espacos ate o resto do argumento

        // OUT - sai do programa
        if (strcmp(comando, "OUT") == 0) {
            break;
        } 
        
        // CAT - cadastra usuario ou condutor
        else if (strcmp(comando, "CAT") == 0) {
            char tipo[64];
            strcpy(tipo, resto);  // tipo pode ser "CONDUTOR", "USUARIO PADRAO", etc

            // fica lendo linhas ate conseguir cadastrar ou encontrar outro comando
            while (1) {
                // se tinha uma linha guardada de antes, usa ela primeiro
                if (tem_pendente) {
                    strcpy(linha, pendente);
                    tem_pendente = 0;
                } else {
                    if (!le_uma_linha(linha, MAX_LINHA)) break;
                }

                int ok;

                // se for outro comando, guarda pra depois
                if (eh_comando(linha)) {
                    strcpy(pendente, linha);
                    tem_pendente = 1;
                    break;
                }

                // cadastra condutor ou usuario
                if (strcmp(tipo, "CONDUTOR") == 0) {
                    ok = cadastrarCondutor(sistema, linha);
                } else {
                    ok = cadastrarUsuario(sistema, linha, tipo);
                }

                if (ok != -1) break;  // se deu certo ou erro, para de ler
            }
        } 
        
        // CAV - cadastra veiculo
        else if (strcmp(comando, "CAV") == 0) {
            char cnpj[20];
            sscanf(resto, "%19s", cnpj);

            // se o condutor nao existe, cadastra com dados vazios (caso especial)
            if (buscarCondutorPorCnpj(sistema, cnpj) == NULL) {
                cadastrarVeiculo(sistema, cnpj, NULL);
            } else {
                // senao, fica lendo linhas ate cadastrar
                while (1) {
                    // se tinha uma linha guardada de antes, usa ela primeiro
                    if (tem_pendente) {
                        strcpy(linha, pendente);
                        tem_pendente = 0;
                    } else {
                        if (!le_uma_linha(linha, MAX_LINHA)) break;
                    }

                    int ok;

                    if (eh_comando(linha)) {
                        strcpy(pendente, linha);
                        tem_pendente = 1;
                        break;
                    }

                    ok = cadastrarVeiculo(sistema, cnpj, linha);
                    if (ok != -1) break;
                }
            }
        } 
        
        // COC, COCP, COM, COMP, COV, COVP, COCD, COCDP - buscas
        else if (strcmp(comando, "COC") == 0 || strcmp(comando, "COCP") == 0 ||
                   strcmp(comando, "COM") == 0 || strcmp(comando, "COMP") == 0 ||
                   strcmp(comando, "COV") == 0 || strcmp(comando, "COVP") == 0 ||
                   strcmp(comando, "COCD") == 0 || strcmp(comando, "COCDP") == 0) {
            char cpf[20], nome_busca[150];
            int assentos;

            // separa os argumentos do comando de busca
            // ex: "123.456.789-00 Joao 2" -> cpf="123...", nome="Joao", assentos=2
            char *p = resto;
            while (*p == ' ') p++;  // pula os espacos do inicio

            sscanf(p, "%19s", cpf);  // pega o cpf (primeiro campo)
            while (*p != ' ' && *p != '\0') p++;  // anda ate passar do cpf
            while (*p == ' ') p++;  // pula os espacos antes do nome

            // acha o ultimo espaco da string, pra separar o nome dos assentos.
            // vou percorrendo tudo e guardando a posicao toda vez que acho um
            // espaco, no final sobra so a posicao do ultimo mesmo
            char *ultimo_espaco = NULL;
            for (char *c = p; *c != '\0'; c++) {
                if (*c == ' ') ultimo_espaco = c;
            }
            if (ultimo_espaco && sscanf(ultimo_espaco + 1, "%d", &assentos) == 1) {
                *ultimo_espaco = '\0';  // corta a string ali
            } else {
                assentos = 0;
            }

            while (*p == ' ') p++;  // pula os espacos que sobraram antes de copiar
            strcpy(nome_busca, p);  // o que sobrou eh o nome

            // chama a busca certa de acordo com o comando
            if (strcmp(comando, "COC") == 0) {
                buscarCarros(sistema, cpf, nome_busca, assentos);
            } else if (strcmp(comando, "COCP") == 0) {
                buscarCarrosPremium(sistema, cpf, nome_busca, assentos);
            } else if (strcmp(comando, "COM") == 0) {
                buscarMotos(sistema, cpf, nome_busca, assentos);
            } else if (strcmp(comando, "COMP") == 0) {
                buscarMotosPremium(sistema, cpf, nome_busca, assentos);
            } else if (strcmp(comando, "COV") == 0) {
                buscarVans(sistema, cpf, nome_busca, assentos);
            } else if (strcmp(comando, "COVP") == 0) {
                buscarVansPremium(sistema, cpf, nome_busca, assentos);
            } else if (strcmp(comando, "COCD") == 0) {
                buscarCondutores(sistema, cpf, nome_busca, assentos);
            } else {
                buscarCondutoresPremium(sistema, cpf, nome_busca, assentos);
            }
        } 
        
        // MLC - mostra lista de corridas
        else if (strcmp(comando, "MLC") == 0) {
            char cpf[20];
            sscanf(resto, "%19s", cpf);
            mostrarListaCorridas(sistema, cpf);
        } 
        
        // ATL - adiciona transporte na lista
        else if (strcmp(comando, "ATL") == 0) {
            char cpf[20], cod_veiculo[20], origem[150], destino[150];
            int duracao, assentos;

            // le os dados da corrida (4 linhas)
            sscanf(resto, "%19s %19s", cpf, cod_veiculo);
            if (!le_uma_linha(origem, sizeof(origem))) break;
            if (!le_uma_linha(destino, sizeof(destino))) break;
            if (!le_uma_linha(linha, sizeof(linha))) break;
            sscanf(linha, "%d", &duracao);
            if (!le_uma_linha(linha, sizeof(linha))) break;
            sscanf(linha, "%d", &assentos);

            adicionarTransporteLista(sistema, cpf, cod_veiculo, origem, destino, duracao, assentos);
        } 
        
        // RCL - remove corrida da lista
        else if (strcmp(comando, "RCL") == 0) {
            char cpf[20], cod_veiculo[20];
            sscanf(resto, "%19s %19s", cpf, cod_veiculo);
            removerCorridaLista(sistema, cpf, cod_veiculo);
        } 
        
        // CPCLT - consome primeira corrida
        else if (strcmp(comando, "CPCLT") == 0) {
            char cpf[20];
            sscanf(resto, "%19s", cpf);
            consumirPrimeiraCorrida(sistema, cpf);
        } 
        
        // GRU - gera relatorio do usuario
        else if (strcmp(comando, "GRU") == 0) {
            char cpf[20], senha[20];
            int lidos = sscanf(resto, "%19s %19s", cpf, senha);
            
            // se o cpf existe e nao veio senha, le a senha na proxima linha
            if (lidos == 1 && buscarUsuarioPorCpf(sistema, cpf) != NULL) {
                if (!le_uma_linha(senha, sizeof(senha))) break;
            } else if (lidos < 2) {
                senha[0] = '\0';
            }
            gerarRelatorioUsuario(sistema, cpf, senha);
        } 
        
        // RGV - relatorio geral de veiculos
        else if (strcmp(comando, "RGV") == 0) {
            char cpf[20];
            sscanf(resto, "%19s", cpf);
            relatorioGeralVeiculos(sistema, cpf);
        } 
        
        // GRAV - relatorio de avaliacoes do veiculo
        else if (strcmp(comando, "GRAV") == 0) {
            char cpf[20], cod_veiculo[20];
            sscanf(resto, "%19s %19s", cpf, cod_veiculo);
            relatorioAvaliacoesVeiculo(sistema, cpf, cod_veiculo);
        }
    }

    // libera tudo antes de sair
    liberaSistema(sistema);
    return 0;
}