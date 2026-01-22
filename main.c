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

// Vetor de struct para armazenar os itens (mochila)
Item mochila[MAX_ITEMS];
int totalItens = 0; // Variável para controlar a quantidade de itens na mochila

// Protótipos das funções
void inserirItem(Item *inventario, int qtdItens); // *inventario = mochila, indexItem = totalitens
void removerItem(Item *inventario, int qtdItens);
void listarItens(Item *inventario, int qtdItens);
void buscarItem(Item *inventario, int qtdItens);
void limparBufferEntrada();


// Função principal
int main() {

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
                inserirItem(mochila, totalItens);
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
                removerItem(mochila, totalItens);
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
                buscarItem(mochila, totalItens);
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

// Função para inserir um Item
void inserirItem(Item *inventario, int qtdItens) {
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
    totalItens++;

    listarItens(mochila, totalItens);
}

// FUnção para remover item
void removerItem(Item *inventario, int qtdItens) {
    char nomeRemover[30];
    int posicao = -1;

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
void buscarItem(Item *inventario, int qtdItens) {
    char nomeBusca[30];
    int encontrado = 0;

    // Lê o nome do item
    printf("\nDigite o nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

    // Percorre a mochila
    for(int i = 0; i < qtdItens; i++) {

        // Faz a comparação do nome do item digitado com o dos que estão na mochila, se achar um igual então mostra o item e atualiza a variável de controle.
        if(strcmp(nomeBusca, inventario[i].nome) == 0) {
            printf("---------------------------------------------\n");
            printf("%-15s | %-12s | %-10s\n", "NOME", "TIPO", "QUANTIDADE");
            printf("---------------------------------------------\n");
            printf("%-15s | %-12s | %-10d\n", inventario[i].nome, inventario[i].tipo, inventario[i].quantidade);

            encontrado = 1;
            break;
        }

    }

    if(encontrado == 0) {
        printf("\nItem nao encontrado!\n");
    }

    printf("\nPressione Enter para continuar...\n\n");
    getchar();
}

// Função para limpar buffer de entrada
void limparBufferEntrada() {
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}