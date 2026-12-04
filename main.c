#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include "processamento.h"
int main()
{
    EntradaIndice *indice;
    EstadoBusca estado;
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
        printf("\n");
        scanf("%d",&comando);
        if(comando==1)
        {
            for(i=0;i<total_palavras;i++)
            {
                printf("\n%s",indice[i].palavra);
                printf("{%d}",indice[i].qtd_linhas);
                for(j=0;j<indice[i].qtd_linhas;j++)
                {
                    printf(" %ld",indice[i].linhas[j]);
                }
            }
        }
        else if (comando==2)
        {
            printf("\n Palavra a ser procurada:");
            scanf("%s",busca);
            iniciar_busca(&estado,indice,total_palavras,busca);
            mostrar_proxima_ocorrencia(nome_arquivo,indice,&estado);
            printf("\nmostrar proximas ocorrencias?\n[1]sim\n[0]nao");
            scanf("%d",&continuar);
            while(continuar)
            {
                mostrar_proxima_ocorrencia(nome_arquivo,indice,&estado);
                printf("\nmostrar proximas ocorrencias?\n[1]sim\n[0]nao");
                scanf("%d",&continuar);
            }
        }
        printf("\n[1]continuar\n[0]encerrar");
        scanf("%d",&continuar);
    }
    return 0;
}

