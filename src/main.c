#include <stdio.h>
#include <string.h>
#include "../include/parser.h"
#include "../include/relatorio.h"
#include "../include/simulador.h"

int main(int cont, char *vetorarg[]){   //recebe caminho pelo terminal

    char caminho[128];
    char *nomeasm = caminho;

    if (cont>1){ //se tiver palavra passada no terminal
        nomeasm = vetorarg[1];
    } else{     //senão pede o caminho pro usuario
        printf("Digite o caminho do arquivo asm: ");
        scanf("%s", caminho);
    }

    
    Programa programa;
    if (ler_arquivo_asm(nomeasm, &programa)== 0){
        return 1;
    }       //encerra se deu erro na hora de ler ou instrucao tá invalida
    Resultadosimulacao resultado ={0};
    strcpy(resultado.nomearq, nomeasm);
    resultado.totalinst = programa.total_instrucao;
    
    simular_pipeline(&programa, &resultado);


    gerar_relatorio(&resultado);








    return 0;
}