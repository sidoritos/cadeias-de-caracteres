#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define MAX_PALAVRAS 2000
#define MAX_LETRAS 50
#define MAX_LINHAS 100
typedef struct {
    char palavra[MAX_LETRAS];
    long linhas[MAX_LINHAS];
    int qtd_linhas;
} EntradaIndice;
typedef struct {
    char palavra[MAX_LETRAS];
    int idx_palavra;
    int prox_ocorrencia;
    int ativa;
} EstadoBusca;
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
int mostrar_proxima_ocorrencia(const char *nome_arquivo, const EntradaIndice *indice, EstadoBusca *estado);
void iniciar_busca(EstadoBusca *estado, const EntradaIndice *indice, int total_palavras, const char *busca);
