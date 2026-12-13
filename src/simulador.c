#include <stdio.h>
#include <string.h>
#include "../include/simulador.h"

// retorna o nome da instrucao em texto pra colocar no relatorio de hazard
char *pega_nome_op(TipoDeInstrucoes op) {
    if (op == ADD) return "ADD";
    if (op == SUB) return "SUB";
    if (op == LW)  return "LW";
    if (op == SW)  return "SW";
    if (op == BEQ) return "BEQ";
    return "INVALIDO";
}

// procura em qual indice de instrucao ta o rotulo do beq
int acha_rotulo(Programa *prog, char *nome) {
    int i;
    for (i = 0; i < prog->total_rotulo; i++) {
        if (strcmp(prog->rotulos[i].nomearq, nome) == 0) {
            return prog->rotulos[i].indice_instrucao;
        }
    }
    return -1;
}

// checa se a instrucao da frente escreve num registrador que a de tras vai ler
int tem_conflito(Instrucao frente, Instrucao tras, char *reg) {
    // se nao escreve em nada ou escreve no $zero nao da conflito
    if (frente.reg_dst[0] == '\0' || strcmp(frente.reg_dst, "$zero") == 0 || strcmp(frente.reg_dst, "$0") == 0) {
        return 0;
    }

    if (tras.reg_src1[0] != '\0' && strcmp(frente.reg_dst, tras.reg_src1) == 0) {
        strcpy(reg, frente.reg_dst);
        return 1;
    }

    if (tras.reg_src2[0] != '\0' && strcmp(frente.reg_dst, tras.reg_src2) == 0) {
        strcpy(reg, frente.reg_dst);
        return 1;
    }

    return 0;
}

// salva o hazard de dados ou so soma +1 na espera se ja tiver registrado
void registra_hazard_dados(Resultadosimulacao *res, Instrucao prod, Instrucao cons, char *reg) {
    char tipo[32];
    char orig[64];
    char dest[64];
    int i;

    if (prod.opcode == LW) {
        strcpy(tipo, "Load-Use Hazard");
    } else {
        strcpy(tipo, "Data Hazard (RAW)");
    }

    sprintf(orig, "I%d (%s)", prod.id, pega_nome_op(prod.opcode));
    sprintf(dest, "I%d (%s)", cons.id, pega_nome_op(cons.opcode));

    // ve se ja tem esse mesmo conflito na lista pra nao repetir
    for (i = 0; i < res->qtdhazard; i++) {
        if (strcmp(res->hazards[i].tipo, tipo) == 0 &&
            strcmp(res->hazards[i].instorigem, orig) == 0 &&
            strcmp(res->hazards[i].instdest, dest) == 0 &&
            strcmp(res->hazards[i].reg, reg) == 0) {
            res->hazards[i].espera++;
            return;
        }
    }

    if (res->qtdhazard < 100) {
        int pos = res->qtdhazard;
        strcpy(res->hazards[pos].tipo, tipo);
        strcpy(res->hazards[pos].instorigem, orig);
        strcpy(res->hazards[pos].instdest, dest);
        strcpy(res->hazards[pos].reg, reg);
        res->hazards[pos].espera = 1;
        res->hazards[pos].instdesc = 0;
        res->qtdhazard++;
    }
}

void simular_pipeline(Programa *prog, Resultadosimulacao *res) {
    // -1 quer dizer estagio vazio e -2 quer dizer bolha
    int est_if = -1;
    int est_id = -1;
    int est_ex = -1;
    int est_mem = -1;
    int est_wb = -1;

    int pc = 0;
    int ciclo = 0;
    char ultimo_reg[16] = ""; // guarda o reg que destravou pra mostrar no ID

    while (ciclo < 200) {
        // puxa a proxima instrucao se IF estiver livre
        if (est_if == -1 && pc < prog->total_instrucao) {
            est_if = pc;
            pc++;
        }

        // se acabou tudo nos 5 estagios sai do loop
        if (est_if == -1 && est_id == -1 && est_ex == -1 && est_mem == -1 && est_wb == -1) {
            break;
        }

        ciclo++;

        // quem chegou em WB terminou
        if (est_wb >= 0) {
            res->instfeitas++;
        }

        // conta bolha no EX
        if (est_ex == -2) {
            res->totalbolha++;
        }

        // ve se tem BEQ no EX
        int pulou = 0;
        if (est_ex >= 0 && prog->instrucoes[est_ex].opcode == BEQ) {
            if (strcmp(prog->instrucoes[est_ex].reg_src1, prog->instrucoes[est_ex].reg_src2) == 0) {
                pulou = 1;
            }
        }

        // ve se deu conflito de dados no ID (so checa se o BEQ nao for jogar fora)
        int travou = 0;
        char reg_conflito[16] = "";
        if (pulou == 0 && est_id >= 0) {
            if (est_ex >= 0 && tem_conflito(prog->instrucoes[est_ex], prog->instrucoes[est_id], reg_conflito)) {
                travou = 1;
                registra_hazard_dados(res, prog->instrucoes[est_ex], prog->instrucoes[est_id], reg_conflito);
            } else if (est_mem >= 0 && tem_conflito(prog->instrucoes[est_mem], prog->instrucoes[est_id], reg_conflito)) {
                travou = 1;
                registra_hazard_dados(res, prog->instrucoes[est_mem], prog->instrucoes[est_id], reg_conflito);
            }

            if (travou == 1) {
                res->totalespera++;
            }
        }

        // preenche a linha desse ciclo na tabela do relatorio
        int lin = res->qtdlinha;
        res->tabela[lin].ciclo = ciclo;

        if (est_wb >= 0) {
            sprintf(res->tabela[lin].wb, "I%d", prog->instrucoes[est_wb].id);
        } else {
            strcpy(res->tabela[lin].wb, "-");
        }

        if (est_mem >= 0) {
            sprintf(res->tabela[lin].mem, "I%d", prog->instrucoes[est_mem].id);
        } else {
            strcpy(res->tabela[lin].mem, "-");
        }

        if (est_ex == -2) {
            strcpy(res->tabela[lin].exec, "BOLHA");
        } else if (est_ex >= 0) {
            sprintf(res->tabela[lin].exec, "I%d", prog->instrucoes[est_ex].id);
        } else {
            strcpy(res->tabela[lin].exec, "-");
        }

        if (est_id >= 0) {
            int num = prog->instrucoes[est_id].id;
            if (pulou == 1) {
                sprintf(res->tabela[lin].decod, "I%d (DESCARTADA)", num);
            } else if (travou == 1) {
                sprintf(res->tabela[lin].decod, "I%d (ESPERA)", num);
            } else if (ultimo_reg[0] != '\0') {
                sprintf(res->tabela[lin].decod, "I%d (LE %s)", num, ultimo_reg);
            } else {
                sprintf(res->tabela[lin].decod, "I%d", num);
            }
        } else {
            strcpy(res->tabela[lin].decod, "-");
        }

        if (est_if >= 0) {
            int num = prog->instrucoes[est_if].id;
            if (pulou == 1) {
                sprintf(res->tabela[lin].busca, "I%d (DESCARTADA)", num);
            } else if (travou == 1) {
                sprintf(res->tabela[lin].busca, "I%d (ESPERA)", num);
            } else {
                sprintf(res->tabela[lin].busca, "I%d", num);
            }
        } else {
            strcpy(res->tabela[lin].busca, "-");
        }

        res->qtdlinha++;

        // agora avanca o pipeline pro proximo ciclo (de tras pra frente)
        int ex_ant = est_ex;

        if (est_mem >= 0) {
            est_wb = est_mem;
        } else {
            est_wb = -1;
        }

        if (est_ex >= 0) {
            est_mem = est_ex;
        } else {
            est_mem = -1;
        }

        if (pulou == 1) {
            // descarta quem estava em ID e IF
            int desc = 0;
            if (est_id >= 0) desc++;
            if (est_if >= 0) desc++;

            res->instdesc += desc;

            // registra o control hazard no vetor
            if (res->qtdhazard < 100) {
                int pos = res->qtdhazard;
                strcpy(res->hazards[pos].tipo, "Control Hazard (BEQ)");
                sprintf(res->hazards[pos].instorigem, "I%d (BEQ)", prog->instrucoes[ex_ant].id);

                if (est_id >= 0 && est_if >= 0) {
                    sprintf(res->hazards[pos].instdest, "I%d, I%d", prog->instrucoes[est_id].id, prog->instrucoes[est_if].id);
                } else if (est_id >= 0) {
                    sprintf(res->hazards[pos].instdest, "I%d", prog->instrucoes[est_id].id);
                } else if (est_if >= 0) {
                    sprintf(res->hazards[pos].instdest, "I%d", prog->instrucoes[est_if].id);
                } else {
                    strcpy(res->hazards[pos].instdest, "Nenhuma");
                }

                strcpy(res->hazards[pos].reg, prog->instrucoes[ex_ant].reg_src1);
                res->hazards[pos].espera = 0;
                res->hazards[pos].instdesc = desc;
                res->qtdhazard++;
            }

            // limpa os estagios e pula o pc pro rotulo
            est_ex = -1;
            est_id = -1;
            est_if = -1;
            ultimo_reg[0] = '\0';

            int alvo = acha_rotulo(prog, prog->instrucoes[ex_ant].target_label);
            if (alvo >= 0) {
                pc = alvo;
            } else {
                pc = prog->total_instrucao;
            }
        } else if (travou == 1) {
            // segura IF e ID e joga bolha no EX
            est_ex = -2;
            strcpy(ultimo_reg, reg_conflito);
        } else {
            // segue normal
            est_ex = est_id;
            est_id = est_if;
            est_if = -1;
            ultimo_reg[0] = '\0';
        }
    }

    res->ciclototal = ciclo;
    if (res->instfeitas > 0) {
        res->cpi = (float)res->ciclototal / res->instfeitas;
    } else {
        res->cpi = 0;
    }
}