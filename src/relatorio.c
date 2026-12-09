#include <stdio.h>
#include "relatorio.h"

void escrever_conteudo(FILE *saida, const Resultadosimulacao *resultado){ //função q faz o relatório no arquivo ou no terminal msm
    fprintf(saida, "======================================\n");
    fprintf(saida, "RELATÓRIO DE SIMULAÇÃO - MPS\n");
    fprintf(saida, "======================================\n");
    fprintf(saida, "Arquivo analisado: %s\n", resultado->nome);        //escreve o nome do arquivo puxando o conteudo do ponteiro da struct por isso ->
    fprintf(saida, "Instruções totais: %d\n", resultado->totalinst);        //escreve o campo de total de instruções e os debaixo fazem parecido
    fprintf(saida, "Instruções concluídas: %d\n", resultado->concluinst);
    fprintf(saida, "Instruções descartadas: %d\n", resultado->descinst);
    fprintf(saida, "Total de ciclos: %d\n\n", resultado->ciclototal);

    fprintf(saida, "CICLO | IF | ID | EX | MEM | WB\n");        //imprime o titulo das sessoes

    for(int i = 0; i<resultado->qtdciclo; i++){   //loop pra passar por todos os ciclos
        fprintf(saida, "%d | %s | %s | %s | %s | %s\n", resultado->tabela[i].ciclo, resultado->tabela[i].estgif, resultado->tabela[i].estgid, resultado->tabela[i].estgex, resultado->tabela[i].estgmem, resultado->tabela[i].estgwb);
        //no começo printa cada valor separando por barra tbm dps cito qual é cada valor ali puxando de do resultado do relatorio
    }
    fprintf(saida, "\n");   //printa uma linha vazia no final só pra nao grudar no proximo



//////////////////////////////////
    fprintf(saida, "--- DETALHAMENTO DOS HAZARDS ---\n");

    if(resultado->qtdhazard == 0){      //checa se nenhum hazard aconteceu
        fprintf(saida, "Nenhum hazard aconteceu.\n");
    }else{        //se tiver hazard
        for(int i = 0; i<resultado->qtdhazard; i++){  //passa em todos hazards
            fprintf(saida, "%d. Tipo: %s\n", i + 1, resultado->hazards[i].tipo);    //escreve qual o numero do hazard e o tipo
            fprintf(saida, "Instrução origem: %s\n", resultado->hazards[i].instorigem); //escreve a instrução q causou o problema, os debaixo fazem a msm coisa
            fprintf(saida, "Instrução destino: %s\n", resultado->hazards[i].instdest);       
            fprintf(saida, "Registrador: %s\n", resultado->hazards[i].registrador);
            fprintf(saida, "Ciclos de espera: %d\n", resultado->hazards[i].cicloespera);
            fprintf(saida, "Instruções descartadas: %d\n\n", resultado->hazards[i].instdesc);
        }
    }

    // 4. Estatísticas de Desempenho e CPI (Complete aqui)
}

void gerar_relatorio(const Resultadosimulacao *resultado){
    escrever_conteudo(stdout, resultado);


    FILE *arquivo = fopen("relatorio_simulacao.txt", "w");
    if(arquivo == NULL){
        printf("Erro ao criar o arquivo relatorio_simulacao.txt\n");
        return;
    }

    escrever_conteudo(arquivo, resultado);
    fclose(arquivo);
}