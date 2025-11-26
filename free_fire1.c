// Código da Ilha – Edição Free Fire
// Nível: Mestre
// Este programa simula o gerenciamento avançado de uma mochila com componentes coletados durante a fuga de uma ilha.
// Ele introduz ordenação com critérios e busca binária para otimizar a gestão dos recursos.
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITENS 10
#define BUF_SIZE 128


// Struct Item:
// Representa um componente com nome, tipo, quantidade e prioridade (1 a 5).
// A prioridade indica a importância do item na montagem do plano de fuga.
typedef struct {
    char nome[30];
    char tipo[30];
    int quantidade;
    int prioridade;
} Item;

// Enum CriterioOrdenacao:
// Define os critérios possíveis para a ordenação dos itens (nome, tipo ou prioridade).
typedef enum {
    ORDENAR_POR_NOME = 1,
    ORDENAR_POR_TIPO,
    ORDENAR_POR_PRIORIDADE
} CriterioOrdenacao;

// Vetor mochila:
// Armazena até 10 itens coletados.
// Variáveis de controle: numItens (quantidade atual), comparacoes (análise de desempenho), ordenadaPorNome (para controle da busca binária).
Item mochila[MAX_ITENS];
int numItens = 0;
int comparacoes = 0;
int ordenadaPorNome = 0;

// limparTela():
// Simula a limpeza da tela imprimindo várias linhas em branco.
void limparTela() {
    for (int i = 0; i < 30; i++) printf("\n");
}

// exibirMenu():
// Apresenta o menu principal ao jogador, com destaque para status da ordenação.
void exibirMenu() {
    printf("===== CODIGO DA ILHA – MOCHILA =====\n");
    printf("Itens ordenados por nome? %s\n", ordenadaPorNome ? "SIM" : "NÃO");
    printf("------------------------------------\n");
    printf("1. Adicionar um item\n");
    printf("2. Remover um item\n");
    printf("3. Listar todos os itens\n");
    printf("4. Ordenar os itens por critério\n");
    printf("5. Realizar busca binária por nome\n");
    printf("0. Sair\n");
    printf("Escolha: ");
}

// inserirItem():
// Adiciona um novo componente à mochila se houver espaço.
// Solicita nome, tipo, quantidade e prioridade.
// Após inserir, marca a mochila como "não ordenada por nome".
void inserirItem() {
    if (numItens >= MAX_ITENS) {
        printf("Mochila cheia!\n");
        return;
    }

    Item novo;

    printf("Nome do item: ");
    scanf(" %29[^\n]", novo.nome);
    printf("Tipo do item: ");
    scanf(" %29[^\n]", novo.tipo);
    printf("Quantidade: ");
    scanf("%d", &novo.quantidade);
    printf("Prioridade (1 a 5): ");
    scanf("%d", &novo.prioridade);

    mochila[numItens] = novo;
    numItens++;

    ordenadaPorNome = 0;
    printf("Item inserido com sucesso!\n");
}

// removerItem():
// Permite remover um componente da mochila pelo nome.
// Se encontrado, reorganiza o vetor para preencher a lacuna.
void removerItem() {
    if (numItens == 0) {
        printf("A mochila está vazia!\n");
        return;
    }

    char nomeBuscado[30];
    printf("Nome do item para remover: ");
    scanf(" %29[^\n]", nomeBuscado);

    for (int i = 0; i < numItens; i++) {
        if (strcmp(mochila[i].nome, nomeBuscado) == 0) {
            for (int j = i; j < numItens - 1; j++)
                mochila[j] = mochila[j + 1];

            numItens--;
            printf("Item removido!\n");
            return;
        }
    }

    printf("Item não encontrado!\n");
}

// listarItens():
// Exibe uma tabela formatada com todos os componentes presentes na mochila.
void listarItens() {
    if (numItens == 0) {
        printf("A mochila está vazia.\n");
        return;
    }

    printf("\n===== LISTA DE ITENS =====\n");
    for (int i = 0; i < numItens; i++) {
        printf("%d) Nome: %s | Tipo: %s | Qtd: %d | Pri: %d\n",
            i + 1,
            mochila[i].nome,
            mochila[i].tipo,
            mochila[i].quantidade,
            mochila[i].prioridade);
    }
    printf("===========================\n\n");
}

// insertionSort():
// Implementação do algoritmo de ordenação por inserção.
// Funciona com diferentes critérios de ordenação:
// - Por nome (ordem alfabética)
// - Por tipo (ordem alfabética)
// - Por prioridade (da mais alta para a mais baixa)
void insertionSort(CriterioOrdenacao criterio) {
    comparacoes = 0;

    for (int i = 1; i < numItens; i++) {
        Item chave = mochila[i];
        int j = i - 1;

        while (j >= 0) {
            comparacoes++;

            int cond = 0;

            if (criterio == ORDENAR_POR_NOME)
                cond = strcmp(chave.nome, mochila[j].nome) < 0;
            else if (criterio == ORDENAR_POR_TIPO)
                cond = strcmp(chave.tipo, mochila[j].tipo) < 0;
            else if (criterio == ORDENAR_POR_PRIORIDADE)
                cond = chave.prioridade > mochila[j].prioridade;

            if (!cond) break;

            mochila[j + 1] = mochila[j];
            j--;
        }

        mochila[j + 1] = chave;
    }

    if (criterio == ORDENAR_POR_NOME)
        ordenadaPorNome = 1;
    else
        ordenadaPorNome = 0;
}

// menuDeOrdenacao():
// Permite ao jogador escolher como deseja ordenar os itens.
// Utiliza a função insertionSort() com o critério selecionado.
// Exibe a quantidade de comparações feitas (análise de desempenho).
void menuDeOrdenacao() {
    int op;

    printf("1. Ordenar por nome\n");
    printf("2. Ordenar por tipo\n");
    printf("3. Ordenar por prioridade\n");
    printf("Escolha: ");
    scanf("%d", &op);

    if (op < 1 || op > 3) {
        printf("Opção inválida!\n");
        return;
    }

    insertionSort(op);
    printf("Itens ordenados! Comparações realizadas: %d\n", comparacoes);
}

// buscaBinariaPorNome():
// Realiza busca binária por nome, desde que a mochila esteja ordenada por nome.
// Se encontrar, exibe os dados do item buscado.
// Caso contrário, informa que não encontrou o item.
void buscaBinariaPorNome() {
    if (!ordenadaPorNome) {
        printf("A busca binária exige que os itens estejam ordenados por nome!\n");
        return;
    }

    char nomeBuscado[30];
    printf("Nome para buscar: ");
    scanf(" %29[^\n]", nomeBuscado);

    int ini = 0, fim = numItens - 1;

    while (ini <= fim) {
        int meio = (ini + fim) / 2;

        int cmp = strcmp(nomeBuscado, mochila[meio].nome);
        if (cmp == 0) {
            printf("\nItem encontrado:\n");
            printf("Nome: %s | Tipo: %s | Qtd: %d | Pri: %d\n",
                mochila[meio].nome,
                mochila[meio].tipo,
                mochila[meio].quantidade,
                mochila[meio].prioridade);
            return;
        }
        if (cmp > 0) ini = meio + 1;
        else fim = meio - 1;
    }

    printf("Item não encontrado!\n");
}

int main() {
    // Menu principal com opções:
    // 1. Adicionar um item
    // 2. Remover um item
    // 3. Listar todos os itens
    // 4. Ordenar os itens por critério (nome, tipo, prioridade)
    // 5. Realizar busca binária por nome
    // 0. Sair

    // A estrutura switch trata cada opção chamando a função correspondente.
    // A ordenação e busca binária exigem que os dados estejam bem organizados.

    int opcao;

    do {
        exibirMenu();
        scanf("%d", &opcao);

        switch (opcao) {
        case 1: inserirItem(); break;
        case 2: removerItem(); break;
        case 3: listarItens(); break;
        case 4: menuDeOrdenacao(); break;
        case 5: buscaBinariaPorNome(); break;
        case 0: printf("Saindo...\n"); break;
        default: printf("Opção inválida!\n");
        }

        printf("\n");
    } while (opcao != 0);

    return 0;
}
