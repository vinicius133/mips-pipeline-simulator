#include <stdio.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "parser1.h"

// função para limpar espaço em branco no inicio e fim
static char *limpar_espaco(char *string){
    // avança até encontrar espaço não vazio
    while (isspace((unsigned char)*string)){
        string++;
    }

    if (*string =='\0') {
        return string;
    }
    // encontrada o ultimo caractere
    char *fim = string + strlen(string) - 1;
    // remover espaço do final
    while (fim > string && isspace((unsigned char)*fim)) {
        fim--;
    }
    fim[1] = '\0';

    return string;
}

// Converte a string para maiúsculas
static void converter_maisculo(char *string) {
    for (int i = 0; string[i] != '\0'; i++) {
        string[i] = (char)toupper((unsigned char)string[i]);
    }
}

// Registra um rótulo na estrutura programa
static int adicionar_rotulo(Programa *programa, const char *nome, int indice_instrucao) {
    // verifica se tem espaço na tabela
    if(programa->total_rotulo >= MAX_ROTULO){
        return 0;
    }
    // copia nome do rotulo
    if(strlen(nome) >= MAX_ROTULO){
        return 0;
    }
    strcpy(programa->rotulos[programa->total_rotulo].nome, nome);
    // amazerna indice da instrução
    programa->rotulos[programa->total_rotulo].indice_instrucao = indice_instrucao;
    programa->total_rotulo++;
    return 1;
}

// identificar a instrução 
static TipoDeInstrucoes identifica_Opcode(const char *mnemonico){
    if(strcmp(mnemonico, "ADD") == 0){
        return ADD;
    }
    if (strcmp(mnemonico, "SUB") == 0){
        return SUB;
    }
    if (strcmp(mnemonico, "LW") == 0){
        return LW;
    }
    if (strcmp(mnemonico, "SW") == 0){
        return SW;
    }
    if (strcmp(mnemonico, "BEQ") == 0){
        return BEQ;
    }
    return INVALIDO;
}

// pegar o registador de LW e SW
static int extrair_registradores(const char *operando, char *destino){
    char *inicio = strchr(operando, '(');
    char *fim = strchr(operando, ')');

    // verificar se encontrou os dois parenteses
    if(inicio == NULL || fim == NULL || fim < inicio){
        return 0;
    }
    // avança
    inicio++;
    // calcular o tamanho do resgistrado
    int tamanho = fim - inicio;
    // verifica se existe espaço suficiente 
    if(tamanho <= 0 || tamanho >= MAX_REGISTRADOR){
        return 0;
    }
    // copia 
    strncpy(destino, inicio, tamanho);
    // finalizar a string
    destino[tamanho] = '\0';
    // verfica se começa com $
    if(destino[0] != '$'){
        return 0;
    }
    return 1;
}

int ler_arquivo_asm(const char *nomeArquivo, Programa *programa) {
    FILE *arq = fopen(nomeArquivo, "r");
    char linha_buffer[MAX_LINHA];
    int numero_linha = 0;
    int erro = 0;

    // verificar os paramentros
    if(nomeArquivo == NULL || programa == NULL){
        return 0;
    }
    // iniciar a estrutura
    memset(programa,0,sizeof(Programa));

    if (arq == NULL) {
        printf("Erro ao abrir o arquivo: %s\n", nomeArquivo);
        return 0;
    }

    // leitura das lingas
    while (fgets(linha_buffer, MAX_LINHA, arq) != NULL) {
        numero_linha++;

        // 1. Remover comentários iniciados por '#'
        char *comentario = strchr(linha_buffer, '#');
        if (comentario !=  NULL) {
            *comentario = '\0';
        }
        // remover espaços 
        char *linha = limpar_espaco(linha_buffer);

        // 2. Ignorar linhas vazias e diretivas de montagem (iniciadas por '.')
        if (*linha == '\0' || *linha == '.') {
            continue;
        }

        // 3. Processar Rótulos (ex: "ALVO:" isolado ou "I1: ADD $t0, $t1, $t2")
        char *pos_dois_pontos = strchr(linha, ':');
        if (pos_dois_pontos != NULL) {
            *pos_dois_pontos = '\0';
            char *nome_rotulo = limpar_espaco(linha);
            if( !adicionar_rotulo(programa, nome_rotulo, programa->total_instrucao) ){
                printf("Erro ao adicionar rotulo na linha %d.\n", numero_linha);
                erro = 1;
                break;
            }
            // Continua a leitra depois do rotulo
            linha = limpar_espaco(pos_dois_pontos + 1);
            if (*linha == '\0' || *linha == '.') {
                continue; // Se é rótulo isolado em sua própria linha
            }
        }

        // 4. Tokenização e Identificação da Instrução
        // Faz a copia da linha para variavel temporaria
        char temp_linha[MAX_LINHA];
        strcpy(temp_linha, linha);

        // separa o primeiro elemento
        char *token = strtok(temp_linha, " ,\t\r\n");
        if (token == NULL) {
            continue;
        }
        // padronizar
        converter_maisculo(token);
        // criar uma nova instrução
        Instrucao instrucao = {0};
        instrucao.id = programa->total_instrucao + 1;
        instrucao.linha_original = numero_linha;

        // identificar o tipo de operação
        instrucao.opcode = identifica_Opcode(token);

        if(instrucao.opcode == INVALIDO){
            printf("Instrucao '%s' nao suportada na linha %d.\n", token, numero_linha);
            erro = 1;
            break;
        }

        // 5. Validação das 5 Instruções Permitidas e Mapeamento de Operandos
        if (instrucao.opcode == ADD || instrucao.opcode == SUB) {
            // Formato: OP $dst, $src1, $src2
            char *destino = strtok(NULL, " ,\t");
            char *origem1 = strtok(NULL, " ,\t");
            char *origem2 = strtok(NULL, " ,\t");

            if (destino == NULL || origem1 == NULL || origem2 == NULL) {
                printf("Erro sintatico na linha %d.\n", numero_linha);
                erro = 1;
                break;
            }

            strcpy(instrucao.reg_dst, destino);
            strcpy(instrucao.reg_src1, origem1);
            strcpy(instrucao.reg_src2, origem2);
        } 
        else if (instrucao.opcode == LW) {
            // Formato: LW $dst, offset($src1)
            char *destino = strtok(NULL, " ,\t");
            char *memoria = strtok(NULL, " ,\t");

            if (destino == NULL || memoria == NULL || !extrair_registradores(memoria, instrucao.reg_src1)){
                printf("Erro sintatico na linha %d: sintaxe incorreta para LW.\n", numero_linha);
                erro = 1;
                break;
            }

            strcpy(instrucao.reg_dst, destino); 
        } 
        else if (instrucao.opcode == SW) {
            // Formato: SW $src1, offset($src2) -- Sem registrador de destino
            char *origem1 = strtok(NULL, " ,\t");
            char *memoria = strtok(NULL, " ,\t");

            if (origem1 == NULL || memoria == NULL || !extrair_registradores(memoria, instrucao.reg_src2)) {
                printf("Erro sintatico na linha %d: sintaxe incorreta para SW.\n", numero_linha);
                erro = 1;
                break;
            }

            strcpy(instrucao.reg_src1, origem1);          
        } 
        else if (instrucao.opcode == BEQ) {
            // Formato: BEQ $src1, $src2, TARGET_LABEL -- Sem registrador de destino
            char *origem1= strtok(NULL, " ,\t");
            char *origem2= strtok(NULL, " ,\t");
            char *rotulo = strtok(NULL, " ,\t");

            if (origem1 == NULL || origem2 == NULL || rotulo == NULL ||
                origem1[0] != '$' || origem2[0] != '$') {
                printf("Erro sintatico na linha %d: operandos insuficientes para BEQ.\n", numero_linha);
                erro = 1;
                break;
            }

            strcpy(instrucao.reg_src1, origem1);
            strcpy(instrucao.reg_src2, origem2);
            strcpy(instrucao.target_label,rotulo);
            strcpy(instrucao.reg_dst, "");// BEQ não possui destino
        } 
        else {
            // Exibir instrução não suportada, linha e encerrar programa
            printf("Erro: Instrução não suportada encontrada na linha %d!\n", numero_linha);
            erro = 1;
            break;// Interrompe a execução
        }

        // Armazena a instrução válida
        if(programa->total_instrucao >= MAX_INSTRUCAO){
            printf("Limite de instrucoes execido.\n");
            erro = 1;
            break;
        }
        programa->instrucoes[programa->total_instrucao] = instrucao;
        programa->total_instrucao++;
    }

    // verificar erro
    if(ferror(arq)){
        printf("Erro durante a leitura do arquivo!\n");
        erro = 1;
    }

    fclose(arq);
    return !erro;
}
