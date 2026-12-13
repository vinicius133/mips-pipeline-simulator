#ifndef RELATORIO_H
#define RELATORIO_H



typedef struct{
    int ciclo;      //numero do ciclo atual q é tambem a linha da tabela
    char busca[32];     //strings que guardam oq ta acontecendo em cada estágio
    char decod[32];   // essas sao 32 pq os textos aq nao vao ser mt grande e 32 já dá muita folga
    char exec[32];
    char mem[32];
    char wb[32];
} Ciclopipe;

typedef struct{
    char tipo[32];       //string pro nomearq do conflito
    char instorigem[64];           //texto maior pra caber a instrução q causou
    char instdest[64];          //msm coisa mas pra instrução que sofreu o problema
    char reg[16];           //string menor pro wb q causou
    int espera;          //nmr de ciclos que a instrução ficou esperando
    int instdesc;      //nmr de instruções flushadas
} Hazard;


typedef struct{        //struct pros resultados
    char nomearq[128];             //string q guarda nomearq do .asm
    int totalinst;                //instruções válidas q tem no arquivo
    int instfeitas;     //quantas não sofrem descarte antes de chegar no final
    int instdesc;        // quantas foram flushadas
    int ciclototal;       //nmr total de ciclos da simulação
    int totalespera;          //nmr de stalls
    int totalbolha;           //nmr de bolhas no estagio ex
    float cpi;              //cpi médio

    Ciclopipe tabela[200];       //cria um vetor de struct q guarda as linhas da tabela usei 200 pra ter folga de segurança tbm na quantidade de ciclos
    int qtdlinha;                      //quantas linhas do vetor de cima foram preenchidas na real

    Hazard hazards[100];        //vetor de struct igual o de cima mas q guarda os hazards achados
    int qtdhazard;                        // quantos posições desse vetor foram preenchidas msm lógica de cima
} Resultadosimulacao;



void gerar_relatorio(Resultadosimulacao *resultsim);


#endif