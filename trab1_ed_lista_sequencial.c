#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PESSOAS 110000000
#define TAM_MAX_NOME 50
#define TAM_MAX_RG 20

typedef struct {
    char nome[TAM_MAX_NOME];
    int rg;
} Pessoa;

void carregar_lista (Pessoa lista[], int *total, int tam_max, const char *arq) {
    FILE *p_arquivo = fopen(arq, "r");
    if (!p_arquivo) {
        perror("Erro ao abrir o arquivo");
        *total = 0;
    } else {
        char nome[TAM_MAX_NOME];
        long int rg;
        *total = 0;
        while (*total < tam_max && fscanf(p_arquivo, " %99[^,],%ld", nome, &rg) == 2) {
            strcpy(lista[*total].nome, nome);
            lista[*total].rg = rg;
            (*total)++;
        }
        fclose(p_arquivo);
    }
}

void inserir_inicio(Pessoa lista[], int *total, int tam_max, const char *nome, int rg) {
    clock_t inicio = clock();
    
    int comp = 0;
    int movim = 0;

    comp++;
    if (*total >= tam_max) {
        printf("Lista cheia\n");

    }
    else{
        for (int i = *total; i > 0; i--) {
            lista[i] = lista[i - 1];
            movim++;
        }
        strcpy(lista[0].nome, nome);
        lista[0].rg = rg;
        (*total)++;
        movim++;

        clock_t fim = clock();
        double temp_exec = ((double) (fim - inicio)) / CLOCKS_PER_SEC;
        
        printf("Inserido inicio: %s, %d\n", nome, rg);
        printf("C(n): %d | M(n): %d | Tempo: %.6f seg | Posicao: 0\n", comp, movim, temp_exec);
    }
}

void inserir_final(Pessoa lista[], int *total, int tam_max, const char *nome, int rg) {
    clock_t inicio = clock();

    int comp = 0;
    int movim = 0;

    comp++;
    if (*total >= tam_max) {
        printf("Lista cheia\n");
        return;
    }
    else{
        strcpy(lista[*total].nome, nome);
        lista[*total].rg = rg;
        (*total)++;
        movim++;

        clock_t fim = clock();
        double temp_exec = ((double)(fim - inicio   )) / CLOCKS_PER_SEC;

        printf("Inserido final: %s, %d\n", nome, rg);
        printf("C(n): %d | M(n): %d | Tempo: %.6f seg | Posicao: %d\n", comp, movim, temp_exec, *total - 1);        
    }
}

void inserir_posicao(Pessoa lista[], int *total, int tam_max, const char *nome, int rg, int pos) {
    clock_t inicio = clock();

    int comp = 0;
    int movim = 0;

    comp++;     
    if (*total >= tam_max) {
        printf("Lista cheia\n");
    }
    else if (pos < 0 || pos > *total) {
        printf("Posicao invalida\n");
    }
    else{
        for (int i = *total; i > pos; i--) {
            lista[i] = lista[i - 1];
            movim++;
        }
        strcpy(lista[pos].nome, nome);
        lista[pos].rg = rg;
        (*total)++;
        movim++;

        clock_t fim = clock();
        double temp_exec = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

        printf("Inserido posicao %d: %s, %d\n", pos, nome, rg);
        printf("C(n): %d | M(n): %d | Tempo: %.6f segundos | Posicao: %d\n", comp, movim, temp_exec, pos);
    }
}

void retirar_inicio(Pessoa lista[], int *total) {
    clock_t inicio = clock();

    int comp = 0;
    int movim = 0;

    comp++;
    if (*total == 0) {
        printf("Lista vazia\n");
    }
    else{
        printf("Removido inicio: %s, %d\n", lista[0].nome, lista[0].rg);
        for (int i = 0; i < *total-1; i++) {
            lista[i] = lista[i+1];
            movim++;
        }
        (*total)--;

        clock_t fim = clock();
        double temp_exec = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

        printf("C(n): %d | M(n): %d | Tempo: %.6f seg", comp, movim, temp_exec);
    }
}

void retirar_final(Pessoa lista[], int *total) {
    clock_t inicio = clock();

    int comp = 0;
    int movim = 0;

    comp++;
    if (*total == 0) {
        printf("Lista vazia\n");
    }
    else{
        printf("Removido final: %s, %d\n", lista[*total - 1].nome, lista[*total - 1].rg);
        (*total)--;

        clock_t fim = clock();
        double temp_exec = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

        printf("C(N): %d | M(n): %d | Tempo: %.6f seg", comp, movim, temp_exec);    
    }
}

void retirar_posicao(Pessoa lista[], int *total, int pos) {
    clock_t inicio = clock();

    int comp = 0;
    int movim = 0;

    comp++;
    if (*total == 0) {
        printf("Lista vazia\n");
    }
    else if (pos < 0 || pos >= *total) {
        printf("Posicao invalida\n");
    }
    else{
        printf("Removido posicao %d: %s, %d\n", pos, lista[pos].nome, lista[pos].rg);
        for (int i = pos; i < *total-1; i++) {
            lista[i] = lista[i + 1];
            movim++;
        }
        (*total)--;

        clock_t fim = clock();
        double temp_exec = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

        printf("C(n): %d | M(n): %d | Tempo: %.6f seg | Posicao: %d\n", comp, movim, temp_exec, pos);

    }
}

void encontra_rg(Pessoa lista[], int total, int rg) {
    clock_t inicio = clock();

    int comp = 0;
    int movim = 0;  

    for (int i = 0; i < total; i++) {
        comp++;
        if (lista[i].rg == rg) {
            
            printf("Encontrado: %s, %d\n", lista[i].nome, lista[i].rg);
            printf("C(n): %d | M(n): %d | Tempo: %.6f seg | Posicao: %d\n", comp, movim, ((double)(clock() - inicio)) / CLOCKS_PER_SEC, i);
            break;
        }

    }
    printf("RG nao encontrado\n");
}

void salva_lista(Pessoa lista[], int total, const char* arq) {
    clock_t inicio = clock();

    FILE *p_arquivo = fopen(arq, "w");
    if (!p_arquivo) {
        printf("Erro ao salvar");
    }
    else{
        for (int i = 0; i < total; i++) {
            fprintf(p_arquivo, "%s,%d\n", lista[i].nome, lista[i].rg);
        }
        fclose(p_arquivo);
        printf("Lista salva em %s\n", arq);
    }

    clock_t fim = clock();
    double temp_exec = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("Tempo de execucao: %.6f seg\n", temp_exec);

}

void ler_lista(Pessoa lista[], int *total, int tam_max, const char* arq) {
    clock_t inicio = clock();

    carregar_lista(lista, total, tam_max, arq);

    clock_t fim = clock();
    double temp_exec = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    printf("Tempo de execucao: %.6f seg\n", temp_exec);
}

void mostra_lista(Pessoa lista[], int total) {
    clock_t inicio = clock();
    int comp = 0;
    int movim = 0;

    comp++;
    if (total == 0) {
        printf("Sem pessoas cadastradas\n");
    }
    else{
        for (int i = 0; i < total; i++) {
            printf("nome: %s\n", lista[i].nome);
            printf("RG: %d\n", lista[i].rg);
        }
    }

    clock_t fim = clock();
    double temp_exec = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("C(n): %d | M(n): %d | Tempo: %.6f seg\n", comp, movim, temp_exec);
}

int main() {
    Pessoa *lista = malloc(MAX_PESSOAS * sizeof(Pessoa));
    int total = 0;
    char nome[TAM_MAX_NOME];
    long int rg;
    int posicao;
    char arquivo[100];

    int sistema = 1, opcao;

    while (sistema) {
        printf("\n-------MENU-------\n");
        printf("1- Insercao no inicio\n");
        printf("2- Insercao no final\n");
        printf("3- Insercao na posicao N\n");
        printf("4- Retirar do inicio\n");
        printf("5- Retirar do final\n");
        printf("6- Retirar na posicao N\n");
        printf("7- Procurar por RG\n");
        printf("8- Mostrar lista\n");
        printf("9- Salvar lista arquivo\n");
        printf("10- Ler lista arquivo\n");
        printf("0- Sair do sistema\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if(opcao == 1) {
            printf("Nome: ");
            scanf("%s", nome);
            printf("RG: ");
            scanf("%ld", &rg);
            inserir_inicio(lista, &total, MAX_PESSOAS, nome, rg);
        }
        else if(opcao == 2){
            printf("Nome: ");
            scanf("%s", nome);
            printf("RG: ");
            scanf("%ld", &rg);
            inserir_final(lista, &total, MAX_PESSOAS, nome, rg);
        }
        else if(opcao == 3){
            printf("Nome: ");
            scanf("%s", nome);
            printf("RG: ");
            scanf("%ld", &rg);
            printf("Posicao: ");
            scanf("%d", &posicao);
            inserir_posicao(lista, &total, MAX_PESSOAS, nome, rg, posicao);
        }
        else if(opcao == 4){
            retirar_inicio(lista, &total);
        }
        else if(opcao == 5){
            retirar_final(lista, &total);
        }
        else if(opcao == 6){
            printf("Posicao: ");
            scanf("%d", &posicao);
            retirar_posicao(lista, &total, posicao);
        }
        else if(opcao == 7){
            printf("RG: ");
            scanf("%ld", &rg);
            encontra_rg(lista, total, rg);
        }
        else if(opcao == 8){
            mostra_lista(lista, total);
        }
        else if(opcao == 9){
            printf("Nome arquivo: ");
            scanf("%s", arquivo);
            salva_lista(lista, total, arquivo);
        }
        else if(opcao == 10){
            printf("Nome arquivo: ");
            scanf("%s", arquivo);
            ler_lista(lista, &total, MAX_PESSOAS, arquivo);
        }
        else if (opcao == 0) {
            printf("Saindo");
            break;
        }
        else {
            printf("Opcao invalida");
            break;
        }
            
    }
    return 0;
}







