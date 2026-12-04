#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "processamento.h"
/*void extraiTokens (char* nome_arquivo,EntradaIndice *indice,int *total_palavras)
{
    int i,pos=0,lidos=0;
    char palavra[MAX_LETRAS],linha[MAX_LETRAS*64];
    long  pos_arquivo=0;
    FILE* arquivo=fopen(nome_arquivo,"r");
    if(arquivo==NULL)
    {
        perror("erro ao abrir arquivo");
        return;
    }
    while(fgets(linha,sizeof(linha),arquivo)!=NULL)
    {
        remover_acentos_utf8(linha);
        for (i=0;linha[i]!='\0';i++)
        {
            unsigned char c=(unsigned char)linha[i];
            if(isalnum(c))
            {
                if(pos<MAX_LETRAS)
                    palavra[pos++]=tolower(c);
            }
            else
            {
                if (pos>0)
                {
                    palavra[pos]='\0';
                    pos_arquivo=ftell(arquivo);
                    guarda_ordenado(pos_arquivo,palavra,indice,&lidos);
                    pos=0;
                }
            }
        }
    }
    if (pos>0)
    {
        palavra[pos]='\0';
        pos_arquivo=ftell(arquivo);
        guarda_ordenado(pos_arquivo,palavra,indice,&lidos);
    }
    *total_palavras=lidos;
    fclose(arquivo);
}
void remover_acentos_utf8(char *str)
{
    static const MapaAcento mapa[] =
    {
        {"\xC3\xA1", 'a'}, {"\xC3\xA0", 'a'}, {"\xC3\xA2", 'a'}, {"\xC3\xA3", 'a'}, {"\xC3\xA4", 'a'},
        {"\xC3\xA9", 'e'}, {"\xC3\xA8", 'e'}, {"\xC3\xAA", 'e'}, {"\xC3\xAB", 'e'},
        {"\xC3\xAD", 'i'}, {"\xC3\xAC", 'i'}, {"\xC3\xAE", 'i'}, {"\xC3\xAF", 'i'},
        {"\xC3\xB3", 'o'}, {"\xC3\xB2", 'o'}, {"\xC3\xB4", 'o'}, {"\xC3\xB5", 'o'}, {"\xC3\xB6", 'o'},
        {"\xC3\xBA", 'u'}, {"\xC3\xB9", 'u'}, {"\xC3\xBB", 'u'}, {"\xC3\xBC", 'u'},
        {"\xC3\xA7", 'c'},
        {"\xC3\x81", 'A'}, {"\xC3\x80", 'A'}, {"\xC3\x82", 'A'}, {"\xC3\x83", 'A'}, {"\xC3\x84", 'A'},
        {"\xC3\x89", 'E'}, {"\xC3\x88", 'E'}, {"\xC3\x8A", 'E'}, {"\xC3\x8B", 'E'},
        {"\xC3\x8D", 'I'}, {"\xC3\x8C", 'I'}, {"\xC3\x8E", 'I'}, {"\xC3\x8F", 'I'},
        {"\xC3\x93", 'O'}, {"\xC3\x92", 'O'}, {"\xC3\x94", 'O'}, {"\xC3\x95", 'O'}, {"\xC3\x96", 'O'},
        {"\xC3\x9A", 'U'}, {"\xC3\x99", 'U'}, {"\xC3\x9B", 'U'}, {"\xC3\x9C", 'U'},
        {"\xC3\x87", 'C'}
    };
    const size_t n_mapa = sizeof(mapa) / sizeof(mapa[0]);

    size_t r = 0, w = 0;
    while (str[r] != '\0')
    {
        int substituido = 0;
        for (size_t i = 0; i < n_mapa && !substituido; i++)
        {
            size_t len = strlen(mapa[i].com_acento);
            if (strncmp(&str[r], mapa[i].com_acento, len) == 0)
            {
                str[w++] = mapa[i].sem_acento;
                r += len;
                substituido = 1;
            }
        }
        if (!substituido)
        {
            str[w++] = str[r++];
        }
    }
    str[w] = '\0';
}
void guarda_ordenado (long pos_arquivo,char* token,EntradaIndice *indice, int* lidos)
{
    int pos,flag;
    pos=busca_binaria(*lidos,token,indice,&flag);
    if (flag)
    {
        indice[pos].linhas[indice[pos].qtd_linhas]=pos_arquivo;
        indice[pos].qtd_linhas++;
    }
    else
    {
        for(int i=*lidos-1;i>=pos;i--)
        {
            indice[i+1]=indice[i];
        }
        strcpy(indice[pos].palavra,token);
        indice[pos].qtd_linhas=1;
        indice[pos].linhas[0]=pos_arquivo;
        *lidos+=1;
    }
}
int busca_binaria (int lidos, char* busca, EntradaIndice *indice,int *flag)
{
    int inicio=0,fim=lidos-1,n;
    n=(fim-inicio)/2;
    while(inicio<=fim)
    {
        if(strcmp(indice[n].palavra,busca)==0)
        {
            (*flag)=1;
            return n;
        }
        else if (strcmp(indice[n].palavra,busca)>0)
            fim=n-1;
        else
            inicio=n+1;
        n=inicio+(fim-inicio)/2;
    }
    (*flag)=0;
    return inicio;
}
void inicializa_indice (EntradaIndice *indice)
{
    for (int i=0;i<MAX_PALAVRAS;i++)
    {
        indice[i].qtd_linhas=0;
        for (int j=0;j<MAX_LINHAS;j++)
            indice[i].linhas[j]=0;
    }
}
void pesquisa_sequencial (char* nomeArquivo,EntradaIndice *indice,char* busca,int total_palavras)
{
    char linha[1024];
    FILE* arquivo=fopen(nomeArquivo,"r");
    for (int i=0;i<total_palavras;i++)
    {
        if (strcmp(indice[i].palavra,busca)==0)
        {
            fseek(arquivo,indice[i].linhas[0],SEEK_SET);
            fgets(linha,sizeof(linha),arquivo);
            remover_acentos_utf8(linha);
            printf("\n%s",linha);
        }
    }
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "processamento.h"
*/
void extraiTokens(char *nome_arquivo, EntradaIndice *indice, int *total_palavras)
{
    int i, pos = 0, lidos = 0;
    char palavra[MAX_LETRAS];
    char linha[MAX_LETRAS * 64];
    long pos_linha = 0;

    if (nome_arquivo == NULL || indice == NULL || total_palavras == NULL)
    {
        return;
    }

    FILE *arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL)
    {
        perror("erro ao abrir arquivo");
        *total_palavras = 0;
        return;
    }

    while (1)
    {
        pos_linha = ftell(arquivo);
        if (pos_linha < 0 || fgets(linha, sizeof(linha), arquivo) == NULL)
        {
            break;
        }

        remover_acentos_utf8(linha);

        for (i = 0; linha[i] != '\0'; i++)
        {
            unsigned char c = (unsigned char)linha[i];
            if (isalnum(c))
            {
                if (pos < MAX_LETRAS - 1)
                {
                    palavra[pos++] = (char)tolower(c);
                }
            }
            else
            {
                if (pos > 0)
                {
                    palavra[pos] = '\0';
                    guarda_ordenado(pos_linha, palavra, indice, &lidos);
                    pos = 0;
                }
            }
        }

        if (pos > 0)
        {
            palavra[pos] = '\0';
            guarda_ordenado(pos_linha, palavra, indice, &lidos);
            pos = 0;
        }
    }

    *total_palavras = lidos;
    fclose(arquivo);
}

void remover_acentos_utf8(char *str)
{
    static const MapaAcento mapa[] =
    {
        {"\xC3\xA1", 'a'}, {"\xC3\xA0", 'a'}, {"\xC3\xA2", 'a'}, {"\xC3\xA3", 'a'}, {"\xC3\xA4", 'a'},
        {"\xC3\xA9", 'e'}, {"\xC3\xA8", 'e'}, {"\xC3\xAA", 'e'}, {"\xC3\xAB", 'e'},
        {"\xC3\xAD", 'i'}, {"\xC3\xAC", 'i'}, {"\xC3\xAE", 'i'}, {"\xC3\xAF", 'i'},
        {"\xC3\xB3", 'o'}, {"\xC3\xB2", 'o'}, {"\xC3\xB4", 'o'}, {"\xC3\xB5", 'o'}, {"\xC3\xB6", 'o'},
        {"\xC3\xBA", 'u'}, {"\xC3\xB9", 'u'}, {"\xC3\xBB", 'u'}, {"\xC3\xBC", 'u'},
        {"\xC3\xA7", 'c'},
        {"\xC3\x81", 'A'}, {"\xC3\x80", 'A'}, {"\xC3\x82", 'A'}, {"\xC3\x83", 'A'}, {"\xC3\x84", 'A'},
        {"\xC3\x89", 'E'}, {"\xC3\x88", 'E'}, {"\xC3\x8A", 'E'}, {"\xC3\x8B", 'E'},
        {"\xC3\x8D", 'I'}, {"\xC3\x8C", 'I'}, {"\xC3\x8E", 'I'}, {"\xC3\x8F", 'I'},
        {"\xC3\x93", 'O'}, {"\xC3\x92", 'O'}, {"\xC3\x94", 'O'}, {"\xC3\x95", 'O'}, {"\xC3\x96", 'O'},
        {"\xC3\x9A", 'U'}, {"\xC3\x99", 'U'}, {"\xC3\x9B", 'U'}, {"\xC3\x9C", 'U'},
        {"\xC3\x87", 'C'}
    };
    const size_t n_mapa = sizeof(mapa) / sizeof(mapa[0]);

    if (str == NULL)
    {
        return;
    }

    size_t r = 0, w = 0;
    while (str[r] != '\0')
    {
        int substituido = 0;
        for (size_t i = 0; i < n_mapa && !substituido; i++)
        {
            size_t len = strlen(mapa[i].com_acento);
            if (strncmp(&str[r], mapa[i].com_acento, len) == 0)
            {
                str[w++] = mapa[i].sem_acento;
                r += len;
                substituido = 1;
            }
        }
        if (!substituido)
        {
            str[w++] = str[r++];
        }
    }
    str[w] = '\0';
}

void guarda_ordenado(long pos_arquivo, char *token, EntradaIndice *indice, int *lidos)
{
    int pos, flag;

    if (token == NULL || indice == NULL || lidos == NULL)
    {
        return;
    }

    pos = busca_binaria(*lidos, token, indice, &flag);

    if (flag)
    {
        if (indice[pos].qtd_linhas < MAX_LINHAS)
        {
            indice[pos].linhas[indice[pos].qtd_linhas++] = pos_arquivo;
        }
    }
    else
    {
        if (*lidos >= MAX_PALAVRAS)
        {
            return;
        }

        for (int i = *lidos - 1; i >= pos; i--)
        {
            indice[i + 1] = indice[i];
        }

        strncpy(indice[pos].palavra, token, MAX_LETRAS - 1);
        indice[pos].palavra[MAX_LETRAS - 1] = '\0';
        indice[pos].qtd_linhas = 1;
        indice[pos].linhas[0] = pos_arquivo;
        (*lidos)++;
    }
}

int busca_binaria(int lidos, char *busca, EntradaIndice *indice, int *flag)
{
    int inicio = 0, fim = lidos - 1, meio;

    if (flag != NULL)
    {
        *flag = 0;
    }

    while (inicio <= fim)
    {
        meio = inicio + (fim - inicio) / 2;
        int cmp = strcmp(indice[meio].palavra, busca);

        if (cmp == 0)
        {
            if (flag != NULL)
            {
                *flag = 1;
            }
            return meio;
        }
        else if (cmp > 0)
        {
            fim = meio - 1;
        }
        else
        {
            inicio = meio + 1;
        }
    }

    return inicio;
}

void inicializa_indice(EntradaIndice *indice)
{
    if (indice == NULL)
    {
        return;
    }

    for (int i = 0; i < MAX_PALAVRAS; i++)
    {
        indice[i].palavra[0] = '\0';
        indice[i].qtd_linhas = 0;
        for (int j = 0; j < MAX_LINHAS; j++)
        {
            indice[i].linhas[j] = 0;
        }
    }
}
#define JANELA_PALAVRAS 3
#define MAX_TOKENS_LINHA 2048

static int extrair_palavras_linha(const char *linha, char tokens[][MAX_LETRAS], int max_tokens)
{
    int qtd = 0;
    int pos = 0;
    char atual[MAX_LETRAS];

    for (int i = 0; linha[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)linha[i];
        if (isalnum(c))
        {
            if (pos < MAX_LETRAS - 1)
            {
                atual[pos++] = (char)tolower(c);
            }
        }
        else
        {
            if (pos > 0)
            {
                atual[pos] = '\0';
                if (qtd < max_tokens)
                {
                    strcpy(tokens[qtd++], atual);
                }
                pos = 0;
            }
        }
    }

    if (pos > 0 && qtd < max_tokens)
    {
        atual[pos] = '\0';
        strcpy(tokens[qtd++], atual);
    }

    return qtd;
}

void pesquisa_sequencial(char *nomeArquivo, EntradaIndice *indice, char *busca, int total_palavras)
{
    char linha[MAX_LETRAS * 64];
    char tokens[MAX_TOKENS_LINHA][MAX_LETRAS];
    char busca_norm[MAX_LETRAS];

    if (nomeArquivo == NULL || indice == NULL || busca == NULL)
    {
        return;
    }

    strncpy(busca_norm, busca, MAX_LETRAS - 1);
    busca_norm[MAX_LETRAS - 1] = '\0';
    remover_acentos_utf8(busca_norm);
    for (int i = 0; busca_norm[i] != '\0'; i++)
    {
        busca_norm[i] = (char)tolower((unsigned char)busca_norm[i]);
    }

    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL)
    {
        perror("erro ao abrir arquivo");
        return;
    }

    for (int i = 0; i < total_palavras; i++)
    {
        if (strcmp(indice[i].palavra, busca_norm) == 0)
        {
            for (int j = 0; j < indice[i].qtd_linhas; j++)
            {
                if (fseek(arquivo, indice[i].linhas[j], SEEK_SET) == 0 &&
                    fgets(linha, sizeof(linha), arquivo) != NULL)
                {
                    remover_acentos_utf8(linha);
                    int qtd_tokens = extrair_palavras_linha(linha, tokens, MAX_TOKENS_LINHA);

                    for (int k = 0; k < qtd_tokens; k++)
                    {
                        if (strcmp(tokens[k], busca_norm) == 0)
                        {
                            int inicio = k - JANELA_PALAVRAS;
                            if (inicio < 0) inicio = 0;

                            int fim = k + JANELA_PALAVRAS;
                            if (fim >= qtd_tokens) fim = qtd_tokens - 1;

                            printf("\nContexto para \"%s\":", busca_norm);

                            printf(" anteriores:");
                            for (int p = inicio; p < k; p++)
                            {
                                printf(" %s", tokens[p]);
                            }

                            printf(" | posteriores:");
                            for (int p = k + 1; p <= fim; p++)
                            {
                                printf(" %s", tokens[p]);
                            }
                        }
                    }
                }
            }
        }
    }

    printf("\n");
    fclose(arquivo);
}

void iniciar_busca(EstadoBusca *estado, const EntradaIndice *indice, int total_palavras, const char *busca)
{
    if (estado == NULL || indice == NULL || busca == NULL)
    {
        return;
    }

    estado->ativa = 0;
    estado->idx_palavra = -1;
    estado->prox_ocorrencia = 0;

    strncpy(estado->palavra, busca, MAX_LETRAS - 1);
    estado->palavra[MAX_LETRAS - 1] = '\0';
    remover_acentos_utf8(estado->palavra);
    for (int i = 0; estado->palavra[i] != '\0'; i++)
    {
        estado->palavra[i] = (char)tolower((unsigned char)estado->palavra[i]);
    }

    for (int i = 0; i < total_palavras; i++)
    {
        if (strcmp(indice[i].palavra, estado->palavra) == 0)
        {
            estado->idx_palavra = i;
            estado->prox_ocorrencia = 0;
            estado->ativa = (indice[i].qtd_linhas > 0) ? 1 : 0;
            break;
        }
    }
}

int mostrar_proxima_ocorrencia(const char *nome_arquivo, const EntradaIndice *indice, EstadoBusca *estado)
{
    char linha[MAX_LETRAS * 64];

    if (nome_arquivo == NULL || indice == NULL || estado == NULL)
    {
        return 0;
    }

    if (!estado->ativa || estado->idx_palavra < 0)
    {
        printf("\nNao ha mais ocorrencias para \"%s\".\n", estado->palavra);
        return 0;
    }

    const EntradaIndice *entrada = &indice[estado->idx_palavra];
    if (estado->prox_ocorrencia >= entrada->qtd_linhas)
    {
        estado->ativa = 0;
        printf("\nNao ha mais ocorrencias para \"%s\".\n", estado->palavra);
        return 0;
    }

    FILE *arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL)
    {
        perror("erro ao abrir arquivo");
        return 0;
    }

    long offset = entrada->linhas[estado->prox_ocorrencia];
    if (fseek(arquivo, offset, SEEK_SET) == 0 && fgets(linha, sizeof(linha), arquivo) != NULL)
    {
        remover_acentos_utf8(linha);
        printf("\nOcorrencia %d de %d para \"%s\":\n%s",
               estado->prox_ocorrencia + 1,
               entrada->qtd_linhas,
               estado->palavra,
               linha);
        estado->prox_ocorrencia++;
    }

    fclose(arquivo);

    if (estado->prox_ocorrencia >= entrada->qtd_linhas)
    {
        estado->ativa = 0;
    }

    return 1;
}
