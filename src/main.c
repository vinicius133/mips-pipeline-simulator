#include <stdio.h>

#include "parser1.h"

int main() {
    Programa programa;
    const char *nomeArquivo = "data/exemplo.asm";

    printf("Main: Lendo arquivo Assembly: %s\n\n", nomeArquivo);

    if (!ler_arquivo_asm(nomeArquivo, &programa)) {
        printf("Main: Falha ao ler o arquivo '%s'.\n", nomeArquivo);
        return 1;
    }
    
    printf("======= RESUMO DA LEITURA =======\n");
    printf("Arquivo: '%s'\n", nomeArquivo);
    printf("Total de instrucoes: %d\n", programa.total_instrucao);
    printf("Total de rotulos: %d\n", programa.total_rotulo);

    printf("========== INSTRUCOES ===========\n");
    for(int i = 0; i < programa.total_instrucao; i++){
        printf("ID: %d\t| OPERACAO: %d  \t| DESTINO: %s\t| ORIGEM1: %s   \t| ORIGEM2: %s  \t| ROTULO: %s  |\n",
        programa.instrucoes[i].id,
        programa.instrucoes[i].opcode,
        programa.instrucoes[i].reg_dst,
        programa.instrucoes[i].reg_src1,
        programa.instrucoes[i].reg_src2,
        programa.instrucoes[i].target_label);
    }


    printf("========= ROTULOS %d =========\n", programa.total_rotulo);
    for(int i = 0; i < programa.total_rotulo; i++){
        printf("Rotulo %s -> Instrucao %d\n", programa.rotulos[i].nome, programa.rotulos[i].indice_instrucao + 1);
    }

    return 0;
}
