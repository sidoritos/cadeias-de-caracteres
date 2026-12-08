#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define MAX_PALAVRAS 2000
#define MAX_LETRAS 50
#define MAX_OCORRENCIAS 100
#define JANELA_PALAVRAS 3
#define MAX_TOKENS_LINHA 64
#define MARGEM_BYTES 128
typedef struct {
    char palavra[MAX_LETRAS];
    long pos_ocorrencias[MAX_OCORRENCIAS];
    int qtd_ocorrencias;
} EntradaIndice;
typedef struct {
    const char *com_acento;
    char sem_acento;
} MapaAcento;
void remover_acentos_utf8(char *str);
void extraiTokens (char* nome_arquivo,EntradaIndice *indice,int* total_palavras);
void guarda_ordenado (long pos_arquivo,char* token,EntradaIndice *indice, int* lidos);
int busca_binaria (int lidos, char* busca, EntradaIndice *indice,int* flag);
void inicializa_indice (EntradaIndice *indice);
void pesquisa_sequencial (char* nomeArquivo,EntradaIndice *indice,char* busca,int total_palavras);
void pesquisa_binaria(char *nomeArquivo, EntradaIndice *indice, char *busca, int total_palavras);
void exibir_contexto_bytes(FILE *arquivo, long pos_exata, const char *busca_norm);
