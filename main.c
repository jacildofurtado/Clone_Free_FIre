#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Nível novato: Neste nível, o jogador precisa coletar rapidamente recursos essenciais (armas, munições, kits médicos e ferramentas) e organizar esses itens dentro da mochila virtual, garantindo eficiência nas primeiras decisões estratégicas do jogo. Para isso, você implementará, com o uso de estruturas de dados compostas (structs) e listas sequenciais, a representação dos itens do inventário.  
//Sua missão é construir um sistema de inventário que simule a mochila de loot inicial do jogador. Para isso, você criará uma struct chamada Item, que armazenará informações essenciais de cada objeto coletado. O sistema permitirá que o jogador cadastre, remova, liste e busque por itens dentro da mochila.

// CONSTANTES GLOBAIS
#define MAX_ITEMS 10

// Definição da Estrutura do item
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// Definição da Estrutura do No para lista encadeada.
typedef struct No{
    Item dado;
    struct No* proximo;
} No;

// Mochila - Vetor
Item mochila[MAX_ITEMS];
int totalItens = 0; // Variável para controlar a quantidade de itens na mochila

// Mochila - Lista Encadeada
typedef No* mochilaEncadeada; // Ponteiro para o primeiro nó
mochilaEncadeada lista; // Variável para armazenar a lista encadeada

// Protótipos das funções
void inicializarMochilaEncadeada(mochilaEncadeada *lista);
void inserirListaEncadeada(mochilaEncadeada *lista, Item novoItem);
void inserirItem(Item *inventario, mochilaEncadeada *lista, int qtdItens); // *inventario = mochila, *lista =  indexItem = totalitens
void removerItem(Item *inventario, mochilaEncadeada *lista, int qtdItens);
void removerListaEncadeada(mochilaEncadeada *lista, char nomeRemover[]);
void listarItens(Item *inventario, int qtdItens);
void buscarItem(Item *inventario, mochilaEncadeada *lista ,int qtdItens);
void buscaBinaria(Item *inventario, int qtdItens, char nomeBusca[]);
void ordenarVetor(Item *inventario, int qtdItens);
void buscarItemEncadeada(mochilaEncadeada *lista, char nomeBusca[]);
void limparBufferEntrada();


// Função principal
int main() {
    // Inicializa a lista encadeada.
    inicializarMochilaEncadeada(&lista);

    // Menu
    int opcao = -1;

    while (opcao != 0) {
        printf("=================================================\n");
        printf("    MOCHILA DE SOBREVIVENCIA - CODIGO DA ILHA    \n");
        printf("=================================================\n");

        printf("\nItens na Mochila: %d/%d\n\n", totalItens, MAX_ITEMS);

        printf("1. Adicionar Item (Loot)\n");
        printf("2. Remover Item\n");
        printf("3. Listar Itens na Mochila\n");
        printf("4. Buscar item\n");
        printf("0. Sair\n");
        printf("-------------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        limparBufferEntrada();

        switch (opcao)
        {
        case 1: // Adicionar item
            // Verifica se tem espaço na mochila(inventario)
            if (totalItens < MAX_ITEMS) {
                inserirItem(mochila, &lista, totalItens);
            } else {
                printf("\nMochila Cheia!\n");
            }
            break;

        case 2: // Remover item
            // Verifica se tem itens na mochila
            if(totalItens == 0) {
                printf("\nNao existem itens na sua mochila!\n");
                printf("\nPressione Enter para continuar...\n\n");
                getchar();
            } else {
                removerItem(mochila, &lista, totalItens);
            }
            break;

        case 3: // Listar itens
            // Verifica se tem itens na mochila.
            if(totalItens == 0) {
                printf("\nNao existem itens na sua mochila!\n");
                printf("\nPressione Enter para continuar...\n\n");
                getchar();
            } else {
                listarItens(mochila, totalItens);
            }
            break;

        case 4: // Buscar item
            // Verifica se tem itens na mochila.
            if(totalItens == 0) {
                printf("\nNao existem itens na sua mochila!\n");
                printf("\nPressione Enter para continuar...\n\n");
                getchar();
            } else {
                buscarItem(mochila, &lista, totalItens);
            }
            break;

        case 0:
            printf("\nSaindo...");
            break;
        
        default:
            printf("\nOpcao invalida!\n");
        }

    }

    return 0;
}

// --- FUNÇÕES DO VETOR ---

// Função para inserir um Item
void inserirItem(Item *inventario, mochilaEncadeada *lista, int qtdItens) {
    printf("\n--- Adicionar Novo Item ---\n");

    // Nome do item
    printf("Nome do item: ");
    fgets(inventario[qtdItens].nome, 30, stdin); //Captura a String inserida pelo usuário
    inventario[qtdItens].nome[strcspn(inventario[qtdItens].nome, "\n")] = '\0'; // Remove o '\n' da string

    // Tipo do item
    printf("Tipo do item: ");
    fgets(inventario[qtdItens].tipo, 20, stdin); //Captura a String inserida pelo usuário
    inventario[qtdItens].tipo[strcspn(inventario[qtdItens].tipo, "\n")] = '\0'; // Remove o '\n' da string

    // Quantidade do item
    printf("Quantidade: ");
    scanf("%d", &inventario[qtdItens].quantidade);
    limparBufferEntrada();

    printf("\nItem '%s' adicionado com sucesso!\n", inventario[qtdItens].nome);

    // Chamamos a função inserirListaEncadeada() que espera os parâmetros (mochlaEncantada *lista, Item novoItem) onde o primeiro é a variável lista que armazena a lista encadeada e o segundo parâmetro é o item que acabou de ser adicionado ao vetor
    inserirListaEncadeada(lista, inventario[qtdItens]);

    totalItens++;

    ordenarVetor(inventario, totalItens);

    listarItens(mochila, totalItens);
}

// Função para remover item
void removerItem(Item *inventario, mochilaEncadeada *lista, int qtdItens) {
    char nomeRemover[30];
    int posicao = -1; // Variável de controle de posição do item no vetor

    // Pergunta qual item será removido
    printf("Digite o nome do item a ser removido: ");
    fgets(nomeRemover, 30, stdin);
    nomeRemover[strcspn(nomeRemover, "\n")] = '\0';

    // Faz a comparação do nome do item digitado com o dos que estão na mochila, se achar um igual então atualiza posicao para o índice do item e para o loop.
    for(int i = 0; i < qtdItens; i++) {
        if(strcmp(nomeRemover, inventario[i].nome) == 0) {
            posicao = i;
            break;
        }
    }

    // Se o item não for encontrado
    if(posicao == -1) {
        printf("\nItem nao encontrado!\n");
        printf("\nPressione Enter para continuar...\n\n");
        getchar();
        return;
    }

    // Faz o deslocamento dos itens para cobrir o "vazio" deixado pelo item removido.
    for(int i = posicao; i < qtdItens - 1; i++) {
        inventario[i] = inventario[i + 1];
    }

    // Remoção do item na lista encadeada
    removerListaEncadeada(lista, nomeRemover);

    // Atualiza o total de itens
    totalItens--;

    printf("\nItem removido com sucesso!\n");

    listarItens(mochila, totalItens);

}

// Função para listar os itens
void listarItens(Item *inventario, int qtdItens) {
    printf("\n--- ITENS NA MOCHILA (%d/%d) ---\n", qtdItens, MAX_ITEMS);
    printf("---------------------------------------------\n");
    printf("%-15s | %-12s | %-10s\n", "NOME", "TIPO", "QUANTIDADE");
    printf("---------------------------------------------\n");

    for(int i = 0; i < qtdItens; i++) {
        printf("%-15s | %-12s | %-10d\n", inventario[i].nome, inventario[i].tipo, inventario[i].quantidade);
    }

    printf("---------------------------------------------\n");

    printf("\nPressione Enter para continuar...\n\n");
    getchar();
}

// Função para buscar item
void buscarItem(Item *inventario, mochilaEncadeada *lista, int qtdItens) {
    char nomeBusca[30];
    int encontrado = 0;
    int qtdInteracao = 0;

    // Lê o nome do item
    printf("\nDigite o nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

    // Percorre a mochila
    for(int i = 0; i < qtdItens; i++) {
        qtdInteracao++;
        // Faz a comparação do nome do item digitado com o dos que estão na mochila, se achar um igual então mostra o item e atualiza a variável de controle.
        if(strcmp(nomeBusca, inventario[i].nome) == 0) {
            printf("\nVETOR\n");
            printf("---------------------------------------------\n");
            printf("%-15s | %-12s | %-10s\n", "NOME", "TIPO", "QUANTIDADE");
            printf("---------------------------------------------\n");
            printf("%-15s | %-12s | %-10d\n", inventario[i].nome, inventario[i].tipo, inventario[i].quantidade);
            

            encontrado = 1;

            printf("Quantidade de interacoes no Vetor: %d\n", qtdInteracao);
            break;
        }

    }

    if(encontrado == 0) {
        printf("\nItem nao encontrado!\n");
        printf("Quantidade de interacoes no Vetor: %d\n", qtdInteracao);
    }

    buscaBinaria(inventario, qtdItens, nomeBusca);

    buscarItemEncadeada(lista, nomeBusca);

    printf("\nPressione Enter para continuar...\n\n");
    getchar();
}

// função para ordenar o vetor
void ordenarVetor(Item *inventario, int qtdItens) {
    int i, j;
    int houveTroca;
    Item temp;

    // Loop duplo para fazer o método bubble sort
    for (i = 0; i < qtdItens - 1; i++) {
        houveTroca = 0;

        for (j = 0; j < qtdItens - 1 - i; j++) {
            // Verifica se o proximo item é maior que o item atual, se for maior então a posição deles é trocada, caso contrário nada acontece.
            if (strcmp(inventario[j].nome, inventario[j + 1].nome) > 0) {
                temp = inventario[j];
                inventario[j] = inventario[j + 1];
                inventario[j + 1] = temp;
                houveTroca = 1;
            }
        }
        
        if (!houveTroca) {
            break;
        }
    }
}

// Função para busca binária no vetor
void buscaBinaria(Item *inventario, int qtdItens, char nomeBusca[]) {
    int inicio = 0;
    int fim = qtdItens - 1;
    int qtdInteracao = 0;

    // Algoritmo para busca binaria = loop que roda enquanto o incio <= fim. A cada interação vai ser calculado o meio do vetor, logo em seguida é feita a comparação do nome do item com o item do meio do vetor, se for igual, sucesso, caso contrário, realiza a busca novamente na metade da esquerda o da direita dependendo se o nome que se busca é maior ou menor do que o nome do meio. 
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        int comparacao = strcmp(nomeBusca, inventario[meio].nome);
        qtdInteracao++;

        if (comparacao == 0) {
            // Item encontrado
            printf("\nBUSCA BINARIA - VETOR\n");
            printf("---------------------------------------------\n");
            printf("%-15s | %-12s | %-10s\n", "NOME", "TIPO", "QUANTIDADE");
            printf("---------------------------------------------\n");
            printf("%-15s | %-12s | %-10d\n", inventario[meio].nome, inventario[meio].tipo, inventario[meio].quantidade);
            

            printf("Quantidade de interacoes para a busca binaria: %d\n", qtdInteracao);

            return;
        } else if (comparacao < 0) {
            inicio = meio + 1; // busca na metade direita
        } else {
            fim = meio - 1; // busca na metade esquerda
        }
    }
}

// --- FUNÇÕES DA LISTA ENCADEADA ---

// Função para inicializar a lista encadeada (mochila)
void inicializarMochilaEncadeada(mochilaEncadeada *lista) {
    *lista = NULL;
}

// Vai inserir o primeiro nó caso a lista esteja vazia ou colocar o novo item no final da lista caso ela não esteja vazia
void inserirListaEncadeada(mochilaEncadeada *lista, Item novoItem) {
    No *novo = (No *) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro de alocacao de memoria!\n");
        return;
    }

    // Preencher o nó
    novo->dado = novoItem;
    novo->proximo = NULL;

    // Verifica se a lista está vazia
    if (*lista == NULL) {
        // Lista vazia -> novo nó vira o primeiro
        *lista = novo; // agora a lista aponta para o primeiro nó
        return;
    }

    // Lista não está vazia -> percorrer até o último nó
    No *aux = *lista;

    while (aux->proximo != NULL)
    {
        aux = aux->proximo;
    }

    // Ligar o último nó ao novo
    aux->proximo = novo;
    
}

void removerListaEncadeada(mochilaEncadeada *lista, char nomeRemover[]) {
    // Caso a lista esteja vazia
    if (*lista == NULL) {
        printf("Lista encadeada vazia!\n");
        return;
    }

    No *atual = *lista;
    No *anterior = NULL;

    // Percorre a lista procurando o item
    while (atual != NULL && strcmp(atual->dado.nome, nomeRemover) != 0)
    {
        anterior = atual;
        atual = atual->proximo;
    }

    // Item não encontrado
    if (atual == NULL) {
        printf("Item nao encontrado na lista encadeada!\n");
        return;
    }

    // Item é o primeiro da lista
    if (anterior == NULL) {
        *lista = atual->proximo;
    }

    // Item está no meio ou no final
    else {
        anterior->proximo = atual->proximo;
    }

    // Libera mémoria
    free(atual);

    printf("\nItem removido da lista encadeada com sucesso\n");
    
}

void buscarItemEncadeada(mochilaEncadeada *lista, char nomeBusca[]) {
    No *atual = *lista; // Ponteiro auxiliar que aponta para o começo da lista
    int qtdInteracao = 0;

    while (atual != NULL && strcmp(atual->dado.nome, nomeBusca) != 0)
    {
        qtdInteracao++;
        atual = atual->proximo;
    }

    // Caso o loop temine e o item não tenha sido encontrado
    if (atual == NULL) {
        printf("Item nao encontrado na lista encadeada!\n");
        printf("Quantidade de interacoes na lista encadeada: %d\n", qtdInteracao);
        return;
    }

    printf("\nLista Encadeada\n");

    printf("---------------------------------------------\n");
    printf("%-15s | %-12s | %-10s\n", "NOME", "TIPO", "QUANTIDADE");
    printf("---------------------------------------------\n");
    printf("%-15s | %-12s | %-10d\n", atual->dado.nome, atual->dado.tipo, atual->dado.quantidade);
            
    qtdInteracao++;

    printf("Quantidade de interacoes na lista encadeada: %d\n", qtdInteracao);
    
}

// Função para limpar buffer de entrada
void limparBufferEntrada() {
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}