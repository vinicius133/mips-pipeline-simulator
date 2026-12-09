#ifndef RELATORIO_H
#define RELATORIO_H


typedef struct{        //struct de ciclos
    int ciclo;      //numero do ciclo atual q é tambem a linha da tabela
    char estgif[32];     //strings que guardam oq ta acontecendo em cada estágio
    char estgid[32];   // essas sao 32 pq os textos aq nao vao ser mt grande e 32 já dá muita folga
    char estgex[32];
    char estgmem[32];
    char estgwb[32];
} Ciclopipe;

typedef struct{     //struct do hazard
    char tipo[32];       //string pro nome do conflito
    char instorigem[64];           //texto maior pra caber a instrução q causou
    char instdest[64];          //msm coisa mas pra instrução que sofreu o problema
    char registrador[16];           //string menor pro registrador q causou
    int cicloespera;          //nmr de ciclos que a instrução ficou esperando
    int instdesc;      //nmr de instruções flushadas
} Hazard;


typedef struct{        //struct pros resultados
    char nome[128];             //string q guarda nome do .asm
    int totalinst;                //instruções válidas q tem no arquivo
    int concluinst;     //quantas não sofrem descarte antes de chegar no final
    int descinst;        // quantas foram flushadas
    int ciclototal;       //nmr total de ciclos da simulação
    int totalespera;          //nmr de stalls
    int totalbolha;           //nmr de bolhas no estagio ex
    float cpi;              //cpi médio

    Ciclopipe tabela[200];       //cria um vetor de struct q guarda as linhas da tabela usei 200 pra ter folga de segurança tbm na quantidade de ciclos
    int qtdciclo;                      //quantas linhas do vetor de cima foram preenchidas na real

    Hazard hazards[100];        //vetor de struct igual o de cima mas q guarda os hazards achados
    int qtdhazard;                        // quantos posições desse vetor foram preenchidas msm lógica de cima
} Resultadosimulacao;



void gerar_relatorio(const Resultadosimulacao *resultsim);    //usando const aq pra deixar claro q o ponteiro é só pra ler



#endif