#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include "processamento.h"
int main()
{
    EntradaIndice *indice;
    indice=(EntradaIndice*) malloc(MAX_PALAVRAS*sizeof(EntradaIndice));
    int total_palavras=0,comando=0,i,j,continuar=1;
    char nome_arquivo[MAX_LETRAS],busca[MAX_LETRAS];
    printf("Nome do arquivo:");
    scanf("%s",nome_arquivo);
    inicializa_indice(indice);
    extraiTokens(nome_arquivo,indice,&total_palavras);
    while (continuar)
    {
        printf("\n Escolha o que fazer");
        printf("\n [1] escrever arquivo invertido");
        printf("\n [2] pesquisa sequencial");
        printf("\n [3] pesquisa binaria");
        printf("\n");
        scanf("%d",&comando);
        if(comando==1)
        {
            for(i=0;i<total_palavras;i++)
            {
                printf("\n%s",indice[i].palavra);
                printf("{%d}",indice[i].qtd_ocorrencias);
                for(j=0;j<indice[i].qtd_ocorrencias;j++)
                {
                    printf(" %ld",indice[i].pos_ocorrencias[j]);
                }
            }
        }
        else if (comando==2)
        {
            printf("\n Palavra a ser procurada:");
            scanf("%s",busca);
            pesquisa_sequencial(nome_arquivo,indice,busca,total_palavras);
        }
        else if(comando==3)
        {
            printf("\n Palavra a ser procurada:");
            scanf("%s",busca);
            pesquisa_binaria(nome_arquivo,indice,busca,total_palavras);
        }
        printf("\n[1]continuar\n[0]encerrar\n");
        scanf("%d",&continuar);
        system("cls");
    }
    free(indice);
    return 0;
}

