#include <stdio.h>
#include <string.h>
#include "../include/parser.h"
#include "../include/relatorio.h"

int main(int cont, char *vetorarg[]){   //recebe caminho pelo terminal

    char *nomeasm = "data/exemplo.asm";
    if (cont>1){    //se digitou algo alem do exec
         nomeasm = vetorarg[1];  //pega o nome do arquivo
    }

    
    Programa programa;
    if (ler_arquivo_asm(nomeasm, &programa)== 0){
        return 1;
    }       //encerra se deu erro na hora de ler ou instrucao tá invalida
    Resultadosimulacao resultado ={0};
    strcpy(resultado.nomearq, nomeasm);
    resultado.totalinst = programa.total_instrucao;
    
    //parte do jose


    gerar_relatorio(&resultado);








    return 0;
}