#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h> // ADICIONADO: medição de tempo

// ================= CONSTANTES =================
#define MAX_ITEMS 20

// ================= STRUCTS =================
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
    int prioridade; // UTILIZADO NO NÍVEL FINAL
} Componente;

typedef struct No {
    Componente dado;
    struct No* proximo;
} No;

// ================= VARIÁVEIS GLOBAIS =================
Componente mochila[MAX_ITEMS];
int totalItens = 0;

typedef No* mochilaEncadeada;
mochilaEncadeada lista;

// CONTROLA SE O VETOR ESTÁ ORDENADO POR NOME (EXIGÊNCIA DA BUSCA BINÁRIA)
int ordenadoPorNome = 0;

// ================= PROTÓTIPOS =================
void inicializarMochilaEncadeada(mochilaEncadeada *lista);
void inserirListaEncadeada(mochilaEncadeada *lista, Componente novoItem);
void removerListaEncadeada(mochilaEncadeada *lista, char nomeRemover[]);
void buscarItemEncadeada(mochilaEncadeada *lista, char nomeBusca[]);

void inserirItem(Componente *inventario);
void removerItem(Componente *inventario);
void listarItens(Componente *inventario);
void buscarItem(Componente *inventario);

void bubbleSortNome(Componente *inventario);
void insertionSortTipo(Componente *inventario);
void selectionSortPrioridade(Componente *inventario);

int buscaBinariaPorNome(Componente *inventario, char nomeBusca[]);

void limparBufferEntrada();

// ================= MAIN =================
int main() {
    inicializarMochilaEncadeada(&lista);

    int opcao;

    do {
        printf("\n==============================================\n");
        printf("  TORRE DE FUGA - SAFE ZONE FINAL (NÍVEL MESTRE)\n");
        printf("==============================================\n");
        printf("Itens na Mochila: %d/%d\n", totalItens, MAX_ITEMS);
        printf("Ordenado por nome: %s\n\n", ordenadoPorNome ? "SIM" : "NAO");

        printf("1 - Adicionar Componente\n");
        printf("2 - Remover Componente\n");
        printf("3 - Listar Componentes\n");
        printf("4 - Ordenar Componentes (Escolher Estratégia)\n");
        printf("5 - Buscar Componente-Chave\n");
        printf("0 - Ativar Torre de Fuga (Sair)\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limparBufferEntrada();

        switch (opcao) {
            case 1:
                if (totalItens < MAX_ITEMS)
                    inserirItem(mochila);
                else
                    printf("\nMochila cheia!\n");
                break;

            case 2:
                removerItem(mochila);
                break;

            case 3:
                listarItens(mochila);
                break;

            case 4: {
                int escolha;
                printf("\n1 - Ordenar por NOME (Bubble Sort)\n");
                printf("2 - Ordenar por TIPO (Insertion Sort)\n");
                printf("3 - Ordenar por PRIORIDADE (Selection Sort)\n");
                printf("Escolha: ");
                scanf("%d", &escolha);
                limparBufferEntrada();

                if (escolha == 1) bubbleSortNome(mochila);
                else if (escolha == 2) insertionSortTipo(mochila);
                else if (escolha == 3) selectionSortPrioridade(mochila);
                else printf("Opcao invalida!\n");
                break;
            }

            case 5:
                buscarItem(mochila);
                break;

            case 0:
                printf("\nTorre ativada! Fuga bem-sucedida!\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}

// ================= FUNÇÕES =================

// LIMPA BUFFER
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// INSERÇÃO
void inserirItem(Componente *inventario) {
    Componente novo;

    printf("Nome: ");
    fgets(novo.nome, 30, stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    printf("Tipo: ");
    fgets(novo.tipo, 20, stdin);
    novo.tipo[strcspn(novo.tipo, "\n")] = '\0';

    printf("Quantidade: ");
    scanf("%d", &novo.quantidade);

    printf("Prioridade (1-10): ");
    scanf("%d", &novo.prioridade);
    limparBufferEntrada();

    inventario[totalItens] = novo;
    inserirListaEncadeada(&lista, novo);

    totalItens++;
    ordenadoPorNome = 0; // NOVO ITEM DESORGANIZA A ORDEM
}

void removerItem(Componente *inventario) {
    char nomeRemover[30];
    int encontrado = -1;

    if (totalItens == 0) {
        printf("\nMochila vazia!\n");
        return;
    }

    printf("Nome do componente a remover: ");
    fgets(nomeRemover, 30, stdin);
    nomeRemover[strcspn(nomeRemover, "\n")] = '\0';

    // Busca linear no vetor
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(inventario[i].nome, nomeRemover) == 0) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("Componente nao encontrado no vetor.\n");
        return;
    }

    // Desloca os elementos para fechar o "buraco"
    for (int i = encontrado; i < totalItens - 1; i++) {
        inventario[i] = inventario[i + 1];
    }

    totalItens--;
    ordenadoPorNome = 0; // remoção pode quebrar ordenação

    // Remove também da lista encadeada
    removerListaEncadeada(&lista, nomeRemover);

    printf("Componente removido com sucesso!\n");
}



// LISTAGEM
void listarItens(Componente *inventario) {
    printf("\n---------------------------------------------\n");
    printf("%-15s | %-12s | %-5s | %-10s\n",
           "NOME", "TIPO", "QTD", "PRIORIDADE");
    printf("---------------------------------------------\n");

    for (int i = 0; i < totalItens; i++) {
        printf("%-15s | %-12s | %-5d | %-10d\n",
               inventario[i].nome,
               inventario[i].tipo,
               inventario[i].quantidade,
               inventario[i].prioridade);
    }
}

// BUSCA
void buscarItem(Componente *inventario) {
    char nome[30];
    printf("Nome do componente-chave: ");
    fgets(nome, 30, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    if (ordenadoPorNome) {
        int pos = buscaBinariaPorNome(inventario, nome);
        if (pos != -1)
            printf(">>> COMPONENTE ENCONTRADO! Torre liberada.\n");
        else
            printf("Componente nao encontrado.\n");
    } else {
        printf("Busca binaria indisponivel. Ordene por nome primeiro.\n");
    }

    buscarItemEncadeada(&lista, nome);
}

// ================= ORDENAÇÕES =================

// BUBBLE SORT - NOME
void bubbleSortNome(Componente *inventario) {
    long comparacoes = 0;
    clock_t inicio = clock();

    for (int i = 0; i < totalItens - 1; i++) {
        for (int j = 0; j < totalItens - i - 1; j++) {
            comparacoes++;
            if (strcmp(inventario[j].nome, inventario[j + 1].nome) > 0) {
                Componente temp = inventario[j];
                inventario[j] = inventario[j + 1];
                inventario[j + 1] = temp;
            }
        }
    }

    clock_t fim = clock();
    ordenadoPorNome = 1;

    printf("\n[BUBBLE SORT - NOME]\n");
    printf("Comparacoes: %ld | Tempo: %.6f s\n",
           comparacoes, (double)(fim - inicio) / CLOCKS_PER_SEC);
}

// INSERTION SORT - TIPO
void insertionSortTipo(Componente *inventario) {
    long comparacoes = 0;
    clock_t inicio = clock();

    for (int i = 1; i < totalItens; i++) {
        Componente key = inventario[i];
        int j = i - 1;

        while (j >= 0 && strcmp(inventario[j].tipo, key.tipo) > 0) {
            comparacoes++;
            inventario[j + 1] = inventario[j];
            j--;
        }
        comparacoes++;
        inventario[j + 1] = key;
    }

    clock_t fim = clock();
    ordenadoPorNome = 0;

    printf("\n[INSERTION SORT - TIPO]\n");
    printf("Comparacoes: %ld | Tempo: %.6f s\n",
           comparacoes, (double)(fim - inicio) / CLOCKS_PER_SEC);
}

// SELECTION SORT - PRIORIDADE
void selectionSortPrioridade(Componente *inventario) {
    long comparacoes = 0;
    clock_t inicio = clock();

    for (int i = 0; i < totalItens - 1; i++) {
        int min = i;
        for (int j = i + 1; j < totalItens; j++) {
            comparacoes++;
            if (inventario[j].prioridade < inventario[min].prioridade)
                min = j;
        }
        Componente temp = inventario[i];
        inventario[i] = inventario[min];
        inventario[min] = temp;
    }

    clock_t fim = clock();
    ordenadoPorNome = 0;

    printf("\n[SELECTION SORT - PRIORIDADE]\n");
    printf("Comparacoes: %ld | Tempo: %.6f s\n",
           comparacoes, (double)(fim - inicio) / CLOCKS_PER_SEC);
}

// ================= BUSCA BINÁRIA =================
int buscaBinariaPorNome(Componente *inventario, char nomeBusca[]) {
    int inicio = 0, fim = totalItens - 1;
    long comparacoes = 0;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        comparacoes++;
        int cmp = strcmp(nomeBusca, inventario[meio].nome);

        if (cmp == 0) {
            printf("Comparacoes na busca binaria: %ld\n", comparacoes);
            return meio;
        }
        else if (cmp > 0)
            inicio = meio + 1;
        else
            fim = meio - 1;
    }

    printf("Comparacoes na busca binaria: %ld\n", comparacoes);
    return -1;
}

// ================= LISTA ENCADEADA =================
void inicializarMochilaEncadeada(mochilaEncadeada *lista) {
    *lista = NULL;
}

void inserirListaEncadeada(mochilaEncadeada *lista, Componente novoItem) {
    No *novo = malloc(sizeof(No));
    novo->dado = novoItem;
    novo->proximo = NULL;

    if (*lista == NULL) {
        *lista = novo;
        return;
    }

    No *aux = *lista;
    while (aux->proximo != NULL)
        aux = aux->proximo;

    aux->proximo = novo;
}

void removerListaEncadeada(mochilaEncadeada *lista, char nomeRemover[]) {
    No *atual = *lista;
    No *anterior = NULL;

    while (atual != NULL && strcmp(atual->dado.nome, nomeRemover) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Componente nao encontrado na lista encadeada.\n");
        return;
    }

    // Caso seja o primeiro nó
    if (anterior == NULL) {
        *lista = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
}


void buscarItemEncadeada(mochilaEncadeada *lista, char nomeBusca[]) {
    No *atual = *lista;
    int interacoes = 0;

    while (atual != NULL && strcmp(atual->dado.nome, nomeBusca) != 0) {
        interacoes++;
        atual = atual->proximo;
    }

    if (atual) {
        printf("Encontrado na lista encadeada | Interacoes: %d\n", interacoes + 1);
    } else {
        printf("Nao encontrado na lista encadeada | Interacoes: %d\n", interacoes);
    }
}
