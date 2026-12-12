#include <stdio.h>
#include "../include/relatorio.h"

void escrever_conteudo(FILE *saida, const Resultadosimulacao *resultado){ //função q faz o relatório no arquivo ou no terminal msm
    fprintf(saida, "RELATORIO DE SIMULACAO\n");
    fprintf(saida, "Arquivo analisado: %s\n", resultado->nome);        //escreve o nome do arquivo puxando o conteudo do ponteiro da struct por isso ->
    fprintf(saida, "Instrucoes totais: %d\n", resultado->totalinst);        //escreve o campo de total de instruções e os debaixo fazem parecido
    fprintf(saida, "Instrucoes concluidas:%d\n", resultado->concluinst);
    fprintf(saida, "Instrucoes descartadas: %d\n", resultado->descinst);
    fprintf(saida, "Total de ciclos: %d\n\n", resultado->ciclototal);

    fprintf(saida, "CICLO | IF | ID | EX | MEM | WB\n");        //imprime o titulo das sessoes

    for(int i = 0; i<resultado->qtdciclo; i++){   //loop pra passar por todos os ciclos
            fprintf(saida, "%d | %s | %s | %s | %s | %s\n", resultado->tabela[i].ciclo, resultado->tabela[i].estgif, resultado->tabela[i].estgid, resultado->tabela[i].estgex, resultado->tabela[i].estgmem, resultado->tabela[i].estgwb);
        //no começo printa cada valor separando por barra tbm dps cito qual é cada valor ali puxando de do resultado do relatorio
    }
    fprintf(saida, "\n");   //printa uma linha vazia no final só pra nao grudar no proximo



//////////////////////////////////
    fprintf(saida, "Detalhes de hazard\n");

    if(resultado->qtdhazard == 0){      //checa se nenhum hazard aconteceu
         fprintf(saida, "Nenhum hazard aconteceu.\n");
    }else{
        for(int i = 0; i<resultado->qtdhazard; i++){  //passa em todos hazards
            fprintf(saida, "%d.Tipo: %s\n", i + 1, resultado->hazards[i].tipo);    //escreve qual o numero do hazard e o tipo
            fprintf(saida, "Instrucao origem: %s\n", resultado->hazards[i].instorigem); //escreve a instrução q causou o problema, os debaixo fazem a msm coisa
            fprintf(saida, "Instrucao destino: %s\n", resultado->hazards[i].instdest);       
            fprintf(saida, "Registrador: %s\n", resultado->hazards[i].registrador);
            fprintf(saida, "Ciclos de espera: %d\n", resultado->hazards[i].cicloespera);
            fprintf(saida, "Instrucoes descartadas: %d\n\n", resultado->hazards[i].instdesc);
        }
    }

    //parte de estatistica
    fprintf(saida, "Instrucoes concluidas: %d\n", resultado->concluinst);
    fprintf(saida, "Ciclos totais simulados: %d\n", resultado->ciclototal);
    fprintf(saida, "Total de stalls: %d\n", resultado->totalespera);
    fprintf(saida, "Quantidade de bubble no EX: %d\n", resultado->totalbolha);
    fprintf(saida, "Instrucoes descartadas: %d\n", resultado->descinst);

    //cpi
    if (resultado->concluinst > 0){
        double cpi = (float)resultado->ciclototal / resultado->concluinst;  //calc do cpi usei o (float) pq senao o c corta as casas decimais
        fprintf(saida, "CPI: %.2lf\n", cpi);
    } else if (resultado->concluinst == 0){
        fprintf(saida, "CPI: 0.00\n");
    }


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