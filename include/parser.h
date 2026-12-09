#ifndef PARSER_H
#define PARSER_H

// Limites de estrutura
#define MAX_LINHA 256
#define MAX_INSTRUCAO 200
#define MAX_ROTULO 64
#define MAX_NOME_ROTULO 64
#define MAX_REGISTRADOR 8
#define MAX_ERRO 256

// Tipos de instruções aceitas pelo projeto - Registrada por constantes 
typedef enum {
    ADD,     // 0
    SUB,     // 1
    LW,      // 2
    SW,      // 3
    BEQ,     // 4
    INVALIDO // 5
} TipoDeInstrucoes;

// Estrutura para mapeamento de Rótulos (Labels)
typedef struct Rotulo{
    char nome[MAX_ROTULO];
    int indice_instrucao; // Índice da instrução de destino
} Rotulo;

// Estrutura principal para armazenar cada instrução decodificada
typedef struct Instrucao {
    int id;                      // Identificador sequencial (Ex: 1 para I1, 2 para I2)
    int linha_original;          // Número da linha no arquivo .asm
    TipoDeInstrucoes opcode;     // Tipo de operação
    char mnemonico[5];           // String do mnemônico (add, sub, lw, sw, beq)
    char reg_dst[MAX_REGISTRADOR];             // Registrador de destino (ex: "$t0"), se houver
    char reg_src1[MAX_REGISTRADOR];            // Registrador de origem 1 / base (ex: "$t1" ou "$s0")
    char reg_src2[MAX_REGISTRADOR];            // Registrador de origem 2 (ex: "$t2"), se houver
    char target_label[MAX_NOME_ROTULO];// Rótulo de destino para instruções BEQ
} Instrucao;

// estrutura de agrupamento das informações produzido pelo parser
typedef struct {
    Instrucao instrucoes[MAX_INSTRUCAO];
    int total_instrucao;

    Rotulo rotulos[MAX_ROTULO];
    int total_rotulo;
}Programa;

// função de leitura do arquivo . asm
int ler_arquivo_asm(const char *nomeArquivo, Programa *programa);

#endif
