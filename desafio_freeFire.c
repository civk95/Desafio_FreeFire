#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// definição da struct Item
struct Item {
    char nome[30];      
    char tipo[20];      
    int quantidade;     
};

// variáveis globais
struct Item mochila[10]; // vetor para armazenar até 10 itens
int totalItens = 0;     // contador de itens atualmente na mochila

// protótipos das funções
void inserirItem();
void removerItem();
void listarItens();
void buscarItem();
void mostrarMenu();

int main() {
    int opcao;
    
    printf("=== SISTEMA DE INVENTARIO - MOCHILA DE LOOT ===\n");
    printf("Bem-vindo, jogador! Gerencie seus recursos estrategicamente.\n\n");
    
    do {
        mostrarMenu();
        printf("\nDigite sua opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                inserirItem();
                break;
            case 2:
                removerItem();
                break;
            case 3:
                listarItens();
                break;
            case 4:
                buscarItem();
                break;
            case 5:
                printf("Saindo do sistema... Boa sorte na missao!\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
        
        printf("\n");
    } while(opcao != 5);
    
    return 0;
}

// função para exibir o menu principal
void mostrarMenu() {
    printf("=== MENU PRINCIPAL ===\n");
    printf("1 - Inserir item na mochila\n");
    printf("2 - Remover item da mochila\n");
    printf("3 - Listar todos os itens\n");
    printf("4 - Buscar item por nome\n");
    printf("5 - Sair do sistema\n");
}

// função para inserir um novo item na mochila
void inserirItem() {
    // verifica se há espaço disponível na mochila
    if(totalItens >= 10) {
        printf("ERRO: Mochila cheia! Capacidade maxima de 10 itens atingida.\n");
        return;
    }
    
    printf("\n--- INSERIR NOVO ITEM ---\n");
    
    // entrada do nome do item
    printf("Digite o nome do item: ");
    scanf("%29s", mochila[totalItens].nome);
    
    // entrada do tipo do item
    printf("Digite o tipo do item (arma/municao/cura/ferramenta): ");
    scanf("%19s", mochila[totalItens].tipo);
    
    // entrada da quantidade
    printf("Digite a quantidade: ");
    scanf("%d", &mochila[totalItens].quantidade);
    
    // confirmação do cadastro
    printf("\nItem '%s' adicionado com sucesso!\n", mochila[totalItens].nome);
    printf("Tipo: %s | Quantidade: %d\n", mochila[totalItens].tipo, mochila[totalItens].quantidade);
    
    totalItens++; // incrementa o contador de itens
}

// função para remover um item da mochila
void removerItem() {
    if(totalItens == 0) {
        printf("ERRO: Mochila vazia! Nenhum item para remover.\n");
        return;
    }
    
    printf("\n--- REMOVER ITEM ---\n");
    
    char nomeBusca[30];
    printf("Digite o nome do item a ser removido: ");
    scanf("%29s", nomeBusca);
    
    // busca sequencial pelo item
    int indice = -1;
    for(int i = 0; i < totalItens; i++) {
        if(strcmp(mochila[i].nome, nomeBusca) == 0) {
            indice = i;
            break;
        }
    }
    
    if(indice == -1) {
        printf("Item '%s' nao encontrado na mochila.\n", nomeBusca);
        return;
    }
    
    // exibe informações do item que será removido
    printf("Item encontrado e removido:\n");
    printf("Nome: %s | Tipo: %s | Quantidade: %d\n", 
           mochila[indice].nome, mochila[indice].tipo, mochila[indice].quantidade);
    
    // remove o item deslocando os elementos subsequentes
    for(int i = indice; i < totalItens - 1; i++) {
        mochila[i] = mochila[i + 1];
    }
    
    totalItens--; // decrementa o contador de itens
    printf("Item removido com sucesso! Itens restantes na mochila: %d\n", totalItens);
}

// função para listar todos os itens da mochila
void listarItens() {
    printf("\n--- LISTA DE ITENS NA MOCHILA ---\n");
    
    if(totalItens == 0) {
        printf("Mochila vazia! Nenhum item cadastrado.\n");
        return;
    }
    
    printf("Total de itens: %d/10\n\n", totalItens);
    
    // cabeçalho da tabela
    printf("%-3s %-20s %-15s %-10s\n", "No.", "Nome", "Tipo", "Quantidade");
    printf("------------------------------------------------\n");
    
    // lista todos os itens formatados
    for(int i = 0; i < totalItens; i++) {
        printf("%-3d %-20s %-15s %-10d\n", 
               i + 1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
    
    // estatísticas resumidas
    printf("\n--- RESUMO ESTRATEGICO ---\n");
    int armas = 0, municoes = 0, curas = 0, ferramentas = 0;
    
    for(int i = 0; i < totalItens; i++) {
        if(strcmp(mochila[i].tipo, "arma") == 0) armas++;
        else if(strcmp(mochila[i].tipo, "municao") == 0) municoes++;
        else if(strcmp(mochila[i].tipo, "cura") == 0) curas++;
        else if(strcmp(mochila[i].tipo, "ferramenta") == 0) ferramentas++;
    }
    
    printf("Armas: %d | Municoes: %d | Kits de Cura: %d | Ferramentas: %d\n", 
           armas, municoes, curas, ferramentas);
}

// função de busca sequencial por nome do item
void buscarItem() {
    if(totalItens == 0) {
        printf("ERRO: Mochila vazia! Nenhum item para buscar.\n");
        return;
    }
    
    printf("\n--- BUSCAR ITEM ---\n");
    
    char nomeBusca[30];
    printf("Digite o nome do item a ser buscado: ");
    scanf("%29s", nomeBusca);
    
    // implementação da busca sequencial
    int encontrado = 0;
    printf("\nResultados da busca por '%s':\n", nomeBusca);
    printf("----------------------------------------\n");
    
    for(int i = 0; i < totalItens; i++) {
        if(strcmp(mochila[i].nome, nomeBusca) == 0) {
            printf("Item encontrado na posicao %d:\n", i + 1);
            printf("  Nome: %s\n", mochila[i].nome);
            printf("  Tipo: %s\n", mochila[i].tipo);
            printf("  Quantidade: %d\n", mochila[i].quantidade);
            encontrado = 1;
            break; // encontrou o primeiro item com esse nome
        }
    }
    
    if(!encontrado) {
        printf("Nenhum item com o nome '%s' foi encontrado na mochila.\n", nomeBusca);
    }
}