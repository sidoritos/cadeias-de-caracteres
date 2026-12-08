#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "processamento.h"
void extraiTokens(char *nome_arquivo, EntradaIndice *indice, int *total_palavras)
{
    int i, pos = 0, lidos = 0;
    char palavra[MAX_LETRAS];
    char linha[MAX_LETRAS * 64];
    char linha_sem_acento[MAX_LETRAS * 64];
    long pos_linha = 0;
    long pos_palavra = -1;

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

        strcpy(linha_sem_acento, linha);
        remover_acentos_utf8(linha_sem_acento);

        pos = 0;
        pos_palavra = -1;

        for (i = 0; linha_sem_acento[i] != '\0'; i++)
        {
            unsigned char c = (unsigned char)linha_sem_acento[i];
            if (isalnum(c))
            {
                if (pos == 0)
                {
                    pos_palavra = pos_linha + i;
                }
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
                    guarda_ordenado(pos_palavra, palavra, indice, &lidos);
                    pos = 0;
                    pos_palavra = -1;
                }
            }
        }

        if (pos > 0)
        {
            palavra[pos] = '\0';
            guarda_ordenado(pos_palavra, palavra, indice, &lidos);
            pos = 0;
            pos_palavra = -1;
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
        if (indice[pos].qtd_ocorrencias < MAX_OCORRENCIAS)
        {
            indice[pos].pos_ocorrencias[indice[pos].qtd_ocorrencias++] = pos_arquivo;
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
        indice[pos].qtd_ocorrencias = 1;
        indice[pos].pos_ocorrencias[0] = pos_arquivo;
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
        indice[i].qtd_ocorrencias = 0;
        for (int j = 0; j < MAX_OCORRENCIAS; j++)
        {
            indice[i].pos_ocorrencias[j] = 0;
        }
    }
}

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
    char busca_norm[MAX_LETRAS];
    int continuar=1,achou_alguma=0,comp=0;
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
        comp++;
        if (strcmp(indice[i].palavra, busca_norm) == 0)
        {
            for (int j = 0; j < indice[i].qtd_ocorrencias && continuar; j++)
            {
                exibir_contexto_bytes(arquivo,indice[i].pos_ocorrencias[j],busca_norm);
                if (!achou_alguma)
                {
                    printf("\nNumero de comparacoes:%d",comp);
                    printf("\nTotal de ocorrencias:%d",indice[i].qtd_ocorrencias);
                }
                achou_alguma=1;
                if(j+1<indice[i].qtd_ocorrencias)
                {
                    printf("\nLer mais ocorrencias?\n[0]Nao\n[1]Sim\n");
                    scanf("%d",&continuar);
                }
                else
                {
                    printf("\nLista chegou ao fim");
                }
            }
            break;
        }
    }
    if (!achou_alguma)
    {
        printf("\nPalavra nao encontrada");
    }

    printf("\n");
    fclose(arquivo);
}
void pesquisa_binaria(char *nomeArquivo, EntradaIndice *indice, char *busca, int total_palavras)
{
    char busca_norm[MAX_LETRAS];
    int continuar=1,achou_alguma=0,comp=0,inicio_bb=0,fim_bb=total_palavras-1,meio_bb,indicador;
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

    while(inicio_bb <= fim_bb)
    {
        meio_bb= inicio_bb+(fim_bb-inicio_bb)/2;
        indicador=strcmp(indice[meio_bb].palavra,busca_norm);
        comp++;;
        if (indicador == 0)
        {
            for (int j = 0; j < indice[meio_bb].qtd_ocorrencias && continuar; j++)
            {
                exibir_contexto_bytes(arquivo,indice[meio_bb].pos_ocorrencias[j],busca_norm);
                if (!achou_alguma)
                {
                    printf("\nNumero de comparacoes:%d",comp);
                    printf("\nTotal de ocorrencias:%d",indice[meio_bb].qtd_ocorrencias);
                }
                achou_alguma=1;
                if(j+1<indice[meio_bb].qtd_ocorrencias)
                {
                    printf("\nLer mais ocorrencias?\n[0]Nao\n[1]Sim\n");
                    scanf("%d",&continuar);
                }
                else
                    printf("\nLista chegou ao fim");
            }
            break;
        }
        else if(indicador > 0)
        {
            fim_bb=meio_bb-1;
        }
        else
        {
            inicio_bb=meio_bb+1;
        }
    }
    if (!achou_alguma)
    {
        printf("\nPalavra nao encontrada");
    }

    printf("\n");
    fclose(arquivo);
}

void exibir_contexto_bytes(FILE *arquivo, long pos_exata, const char *busca_norm)
{
    char buffer[MARGEM_BYTES * 2 + MAX_LETRAS + 1];
    char tokens[MAX_TOKENS_LINHA * 2][MAX_LETRAS];
    long inicio_leitura = pos_exata - MARGEM_BYTES;
    int divisor;
    if (inicio_leitura < 0)
    {
        inicio_leitura = 0;
    }

    if (fseek(arquivo, inicio_leitura, SEEK_SET) != 0)
    {
        return;
    }

    size_t lidos = fread(buffer, 1, sizeof(buffer) - 1, arquivo);
    if (lidos == 0)
    {
        return;
    }
    buffer[lidos] = '\0';

    remover_acentos_utf8(buffer);
    int qtd_tokens = extrair_palavras_linha(buffer, tokens, MAX_TOKENS_LINHA * 2);

    long deslocamento_alvo = pos_exata - inicio_leitura;
    int alvo_idx = -1;

    for (int k = 0; k < qtd_tokens; k++)
    {
        if (strcmp(tokens[k], busca_norm) == 0)
        {
            divisor = qtd_tokens;
            if (divisor <= 0)
            {
                divisor = 1;
            }
            long estimativa = (long)(((double)k / (double)divisor) * (double)lidos);
            if (alvo_idx == -1 || labs(estimativa - deslocamento_alvo) < MARGEM_BYTES)
            {
                alvo_idx = k;
                if (estimativa >= deslocamento_alvo)
                {
                    break;
                }
            }
        }
    }

    if (alvo_idx == -1)
    {
        return;
    }

    int inicio = alvo_idx - JANELA_PALAVRAS;
    if (inicio < 0)
    {
        inicio = 0;
    }

    int fim = alvo_idx + JANELA_PALAVRAS;
    if (fim >= qtd_tokens)
    {
        fim = qtd_tokens - 1;
    }

    printf("\nContexto para \"%s\" (pos %ld):", busca_norm, pos_exata);
    printf(" anteriores:");
    for (int p = inicio; p < alvo_idx; p++)
    {
        printf(" %s", tokens[p]);
    }
    printf(" | posteriores:");
    for (int p = alvo_idx + 1; p <= fim; p++)
    {
        printf(" %s", tokens[p]);
    }
}
