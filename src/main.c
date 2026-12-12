#include <stdio.h>
#include <string.h>
#include "../include/parser.h"
#include "../include/relatorio.h"

int main(int cont, char *vetorarg[]){   //recebe o caminho como parametro da propria main

    char *nomeasm = "data/exemplo2.asm";
    if (cont>1){    //se digitou algo alem do exec
         nomeasm = vetorarg[1];  //pega o nome do arquivo
    }

    
    Programa programa;
    if (ler_arquivo_asm(nomeasm, &programa)== 0) {
        return 1;
    }
    Resultadosimulacao resultado = {0};
    strcpy(resultado.nome, nomeasm);
    resultado.totalinst = programa.total_instrucao;


    gerar_relatorio(&resultado);








    return 0;
}