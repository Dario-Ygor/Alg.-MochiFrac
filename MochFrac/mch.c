#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int peso;
    int valor;
    double razao; 
} Item;


int comparar(const void *a, const void *b) {
    Item *itemA = (Item *)a;
    Item *itemB = (Item *)b;

    if (itemB->razao > itemA->razao) return 1;
    if (itemB->razao < itemA->razao) return -1;
    return 0;
}

double mochilaFracionada(Item itens[], int n, int capacidade) {
 
    qsort(itens, n, sizeof(Item), comparar);

    double valorTotal = 0.0;
    int pesoAtual = 0;

    for (int i = 0; i < n; i++) {
        if (pesoAtual + itens[i].peso <= capacidade) {
            pesoAtual += itens[i].peso;
            valorTotal += itens[i].valor;
        } else {
            int pesoRestante = capacidade - pesoAtual;
            valorTotal += itens[i].razao * pesoRestante;
            break; 
        }
    }

    return valorTotal;
}

int main() {
    int n, capacidade;

    printf("Digite o numero de itens: ");
    scanf("%d", &n);

    Item *itens = (Item *) malloc(n * sizeof(Item));
    if (itens == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Item %d - peso e valor: ", i + 1);
        scanf("%d %d", &itens[i].peso, &itens[i].valor);
        itens[i].razao = (double) itens[i].valor / itens[i].peso;
    }

    printf("Digite a capacidade da mochila: ");
    scanf("%d", &capacidade);

    double maxValor = mochilaFracionada(itens, n, capacidade);

    printf("\nValor maximo que pode ser colocado na mochila = %.2lf\n", maxValor);

    free(itens);
    return 0;
}
