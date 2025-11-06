#include <stdio.h>
#include <stdlib.h>
#define TamMaxHeap 1024

struct paciente{
    char nome[50];
    int prioridade;
};

struct Heap{
    struct paciente V[TamMaxHeap];
    int tamanho;
};

struct paciente GeraPaciente(int id){
    struct paciente p;
    sprintf(p.nome, "Paciente%d", id);
    p.prioridade = (rand() % 100) + 1;
    return p;
}

void gerarVetorAleatorio(struct Heap *h, int tamanho) {
    for (int i = 1; i <= tamanho; i++) {
        h->V[i] = GeraPaciente(i);
    }
    h->tamanho = tamanho;
}

void InicHeap(struct Heap *h){
    h->tamanho = 0;
}

void InsereHeap(struct Heap *h, struct paciente p){
    if (h->tamanho >= TamMaxHeap){
        printf("ERRO! Heap cheio!");
        return;
    }

    h->tamanho++;
    h->V[h->tamanho] = p;
    int i = h->tamanho;

    while (i > 1 && h->V[i/2].prioridade < h->V[i].prioridade){
        struct paciente aux = h->V[i/2];
        h->V[i/2] = h->V[i];
        h->V[i] = aux;
        i = i/2;
    }
}

void SobeHeap(struct Heap *h, int i) {
    while (i > 1 && h->V[i/2].prioridade < h->V[i].prioridade) {
        struct paciente aux = h->V[i/2];
        h->V[i/2] = h->V[i];
        h->V[i] = aux;
        i = i/2;
    }
}

void DesceHeap(struct Heap *h, int i, int *comparacoes, int *trocas){
    int maior = i;
    int esq = 2 * i;
    int dir = 2 * i + 1;

    if (esq <= h->tamanho) {
        (*comparacoes)++;
        if (h->V[esq].prioridade > h->V[maior].prioridade){
            maior = esq;
        }
    }

    if (dir <= h->tamanho) {
        (*comparacoes)++;
        if (h->V[dir].prioridade > h->V[maior].prioridade){
            maior = dir;
        }
    }

    if (maior != i){
        (*trocas)++;
        struct paciente aux = h->V[i];
        h->V[i] = h->V[maior];
        h->V[maior] = aux;
        DesceHeap(h, maior, comparacoes, trocas);
    }
}

void Heapfy(struct Heap *h, int *comparacoes, int *trocas){
    for (int i = h->tamanho/2; i >= 1; i--){
        DesceHeap(h, i, comparacoes, trocas);
    }
}

void DesceHeapSort(struct Heap *h, int i, int limite, int *comparacoes, int *trocas){
    int maior = i;
    int esq = 2 * i;
    int dir = 2 * i + 1;

    if (esq <= limite) {
        (*comparacoes)++;
        if (h->V[esq].prioridade > h->V[maior].prioridade){
            maior = esq;
        }
    }

    if (dir <= limite) {
        (*comparacoes)++;
        if (h->V[dir].prioridade > h->V[maior].prioridade){
            maior = dir;
        }
    }

    if (maior != i){
        (*trocas)++;
        struct paciente aux = h->V[i];
        h->V[i] = h->V[maior];
        h->V[maior] = aux;
        DesceHeapSort(h, maior, limite, comparacoes, trocas);
    }
}

int RemoveHeap(struct Heap *h, struct paciente *atendido){
   if (h->tamanho == 0){
    return 0;
   } else {
    *atendido = h->V[1];
    h->V[1] = h->V[h->tamanho];
    h->tamanho--;
    
    int comp = 0, troc = 0;
    DesceHeap(h, 1, &comp, &troc);
    return 1;
   }
}

int ChecaHeap(struct Heap *h){
    for (int i = h->tamanho/2; i >= 1; i--){
        int esq = 2 * i;
        int dir = 2 * i + 1;

        if (esq <= h->tamanho && h->V[esq].prioridade > h->V[i].prioridade){
            return 0;
        }

        if (dir <= h->tamanho && h->V[dir].prioridade > h->V[i].prioridade){
            return 0;
        }
    }
    return 1;
}

void ImprimeHeap(struct Heap *h){
    if (h->tamanho == 0){
        printf("Fila vazia!");
    } else{
        printf("======== FILA DO PRONTO SOCORRO ========\n");
        for (int i = 1; i <= h->tamanho; i++){
            printf("Paciente número %d:\n", i);
            printf("Nome: %s\n", h->V[i].nome);
            printf("Prioridade: %d\n\n", h->V[i].prioridade);
        }
    }
}

void AlteraHeap(struct Heap *h, int i, int nova_prioridade){
    int antiga = h->V[i].prioridade;
    h->V[i].prioridade = nova_prioridade;

    if (nova_prioridade > antiga){
        SobeHeap(h, i);
    } else if (nova_prioridade < antiga){
        int comp = 0, troc = 0;
        DesceHeap(h, i, &comp, &troc);
    }
}

void Heapsort(struct Heap *h, int *comparacoes, int *trocas){
    *comparacoes = 0;
    *trocas = 0;
    
    Heapfy(h, comparacoes, trocas);

    for (int i = h->tamanho; i > 1; i--){
        (*trocas)++;
        struct paciente aux = h->V[1];
        h->V[1] = h->V[i];
        h->V[i] = aux;
        DesceHeapSort(h, 1, i-1, comparacoes, trocas);
    }
}

void SelectSort(struct Heap *h, int *comparacoes, int *trocas){
    *comparacoes = 0;
    *trocas = 0;

    for (int i = 1; i <= h->tamanho - 1; i++) {
        int menor = i;
        for (int j = i+1; j <= h->tamanho; j++) {
            (*comparacoes)++;
            if (h->V[j].prioridade < h->V[menor].prioridade) {
                menor = j;
            }
        }
        if (menor != i) {
            (*trocas)++;
            struct paciente aux = h->V[i];
            h->V[i] = h->V[menor];
            h->V[menor] = aux;
        }
    }
}

int mediana(int a, int b, int c) {
    if ((a - b) * (c - a) >= 0) return a;
    else if ((b - a) * (c - b) >= 0) return b;
    else return c;
}

void QuickSortRecursivo(struct Heap *h, int inicio, int fim, int *comparacoes, int *trocas){
    if (inicio >= fim) return;

    int meio = (inicio + fim) / 2;
    int pivot = mediana(h->V[inicio].prioridade, h->V[meio].prioridade, h->V[fim].prioridade);
    
    int i = inicio, j = fim;
    while (i <= j) {
        while (i <= fim) {
            (*comparacoes)++;
            if (h->V[i].prioridade >= pivot) break;
            i++;
        }
        while (j >= inicio) {
            (*comparacoes)++;
            if (h->V[j].prioridade <= pivot) break;
            j--;
        }
        if (i <= j) {
            (*trocas)++;
            struct paciente aux = h->V[i];
            h->V[i] = h->V[j];
            h->V[j] = aux;
            i++;
            j--;
        }
    }
    
    QuickSortRecursivo(h, inicio, j, comparacoes, trocas);
    QuickSortRecursivo(h, i, fim, comparacoes, trocas);
}

void QuickSort(struct Heap *h, int *comparacoes, int *trocas){
    *comparacoes = 0;
    *trocas = 0;
    QuickSortRecursivo(h, 1, h->tamanho, comparacoes, trocas);
}

int main() {
    printf("==============================================================================================================================================================\n");
    printf("Início da execução: programa que implementa uma fila de prioridades para pacientes, junto de algoritmos de ordenação Quicksort e Selectsort além do Heapsort\n");
    printf("Feito por: Paulo H. P. Pacheco e Erica B. G. Sitko - Disciplina Algoritmos e Estruturas de Dados II\n");
    printf("==============================================================================================================================================================\n");

    struct Heap hospital;
    InicHeap(&hospital);
    int opcao;
    
    printf("=== SISTEMA PRONTO SOCORRO HEAP OR QUICK ===\n");
    
    do {
        printf("\n=== MENU ===\n");
        printf("1. Cadastrar paciente\n");
        printf("2. Chamar próximo paciente\n"); 
        printf("3. Ver fila de espera\n");
        printf("4. Alterar prioridade\n");
        printf("5. TESTE: Comparar algoritmos (512 elementos)\n");
        printf("6. TESTE: Comparar algoritmos (1024 elementos) (FAZER POR ÚLTIMO)\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        
        while (getchar() != '\n');

        switch(opcao) {
            case 1: {
                struct paciente p;
                printf("Nome: ");
                scanf("%s", p.nome);
                printf("Prioridade: ");
                scanf("%d", &p.prioridade);
                InsereHeap(&hospital, p);
                break;
            }
            case 2: {
                struct paciente atendido;
                if (RemoveHeap(&hospital, &atendido)) {
                    printf("Atendendo: %s (prioridade %d)\n", atendido.nome, atendido.prioridade);
                } else {
                    printf("Fila vazia!\n");
                }
                break;
            }
            case 3:
                ImprimeHeap(&hospital);
                break;
            case 4: {
                int pos, nova_pri;
                printf("Posição do paciente: ");
                scanf("%d", &pos);
                printf("Nova prioridade: ");
                scanf("%d", &nova_pri);
                AlteraHeap(&hospital, pos, nova_pri);
                break;
            }
            case 5:{
            printf("\n=== COMPARANDO ALGORITMOS COM 512 ELEMENTOS ===\n");
    
            struct Heap h1, h2, h3;
            int comp1, troc1, comp2, troc2, comp3, troc3;
    
            gerarVetorAleatorio(&h1, 512);
            Heapsort(&h1, &comp1, &troc1);
            printf("HeapSort: %d comparações, %d trocas\n", comp1, troc1);
    
            gerarVetorAleatorio(&h2, 512);
            QuickSort(&h2, &comp2, &troc2);
            printf("QuickSort: %d comparações, %d trocas\n", comp2, troc2);
    
            gerarVetorAleatorio(&h3, 512);
            SelectSort(&h3, &comp3, &troc3);
            printf("SelectSort: %d comparações, %d trocas\n", comp3, troc3);
    
            printf("Comparação concluída!\n");
            break;
        }

        case 6:
            printf("\n=== COMPARANDO ALGORITMOS COM 1024 ELEMENTOS ===\n");
    
            struct Heap h1, h2, h3;
            int comp1, troc1, comp2, troc2, comp3, troc3;
    
            gerarVetorAleatorio(&h1, 1024);
            Heapsort(&h1, &comp1, &troc1);
            printf("HeapSort: %d comparações, %d trocas\n", comp1, troc1);
    
            gerarVetorAleatorio(&h2, 1024);
            QuickSort(&h2, &comp2, &troc2);
            printf("QuickSort: %d comparações, %d trocas\n", comp2, troc2);
    
            gerarVetorAleatorio(&h3, 1024);
            SelectSort(&h3, &comp3, &troc3);
            printf("SelectSort: %d comparações, %d trocas\n", comp3, troc3);
    
            printf("Comparação concluída!\n");
            break;
        }
    
    } while(opcao != 0);
    
    return 0;
}
