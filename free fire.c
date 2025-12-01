#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITENS 10

typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Componente;

// ---------------- AVISO IMPORTANTE ----------------
// Este inventário funciona melhor quando os 10 itens possuem
// NOMES DIFERENTES entre si. Exemplo:
// "prego", "corda", "faca", "bateria", etc.
// Se repetir o nome do item, a ordenação e a busca binária
// podem apresentar comportamento inesperado.
// ---------------------------------------------------

void adicionarItens(Componente mochila[]) {
    for (int i = 0; i < MAX_ITENS; i++) {
        printf("\nPreencha o slot %d/%d:\n", i+1, MAX_ITENS);

        printf("Nome do componente: ");
        scanf(" %[^\n]s", mochila[i].nome);

        printf("Tipo do componente: ");
        scanf(" %[^\n]s", mochila[i].tipo);

        printf("Quantidade: ");
        scanf("%d", &mochila[i].quantidade);

        if (mochila[i].quantidade < 1)
            mochila[i].quantidade = 1;

        printf("Item registrado! Ocupando %d espaço(s) no inventário.\n", mochila[i].quantidade);
    }
}

void listarInventario(Componente mochila[]) {
    printf("\n--- INVENTÁRIO ATUAL ---\n");

    // Aviso importante
    printf("Lembre-se: o inventário funciona melhor quando os 10 itens têm nomes diferentes!\n\n");

    for (int i = 0; i < MAX_ITENS; i++) {
        printf("%d - Nome: %s | Tipo: %s | Quantidade: %d\n",
            i+1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}

void organizarMochila(Componente mochila[]) {
    printf("\nOrganizando mochila em ordem alfabética...\n");

    for (int i = 0; i < MAX_ITENS - 1; i++) {
        for (int j = i + 1; j < MAX_ITENS; j++) {
            if (strcmp(mochila[i].nome, mochila[j].nome) > 0) {
                Componente temp = mochila[i];
                mochila[i] = mochila[j];
                mochila[j] = temp;
            }
        }
    }

    printf("Mochila organizada com sucesso! Agora você pode usar a busca binária.\n");
}

int buscaBinaria(Componente mochila[], char chave[]) {
    int inicio = 0, fim = MAX_ITENS - 1, meio;

    printf("\nAVISO: Use esta função somente após organizar a mochila (opção 4)!\n");

    while (inicio <= fim) {
        meio = (inicio + fim) / 2;
        int comparacao = strcmp(mochila[meio].nome, chave);

        if (comparacao == 0) {
            return meio;
        } else if (comparacao < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }

    return -1;
}

// ---------------- MENU PRINCIPAL --------------------

int main() {
    Componente mochila[MAX_ITENS];
    int opcao;
    int inventario_preenchido = 0;
    int mochila_ordenada = 0;

    printf("===== BEM-VINDO AO DESAFIO FREE FIRE =====\n");

menu_principal:
    printf("\n1 - Começar\n");
    printf("2 - Regras do Free Fire\n");
    printf("0 - Sair\n");
    printf("Escolha: ");
    scanf("%d", &opcao);

    if (opcao == 2) {
        printf("\n--- REGRAS DO FREE FIRE ---\n");
        printf("• Você possui uma mochila com 10 espaços.\n");
        printf("• Cada item ocupa quantidade equivalente aos espaços que ele declara.\n");
        printf("• Preencha todos os 10 slots com ITENS DIFERENTES.\n");
        printf("• Você pode adicionar, descartar, listar, organizar e buscar itens.\n");
        printf("• Para usar a busca binária (opção 5), organize antes sua mochila (opção 4).\n");
        printf("Pressione qualquer tecla para voltar.\n");
        getchar(); getchar();
        goto menu_principal;
    }

    if (opcao == 0)
        return 0;

    // ---------------- MENU DA MOCHILA --------------------
    do {
        printf("\n======= MENU DA MOCHILA =======\n");
        printf("1 - Adicionar componentes\n");
        printf("2 - Descartar componente\n");
        printf("3 - Listar inventário\n");
        printf("4 - Organizar mochila (ordem alfabética)\n");
        printf("5 - Busca binária por componente-chave\n");
        printf("0 - Ativar torre de fuga (sair)\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            adicionarItens(mochila);
            inventario_preenchido = 1;
            break;

        case 2: {
            if (!inventario_preenchido) {
                printf("Primeiro você precisa adicionar itens.\n");
                break;
            }

            int pos;
            printf("Número do item para descartar (1-10): ");
            scanf("%d", &pos);

            if (pos < 1 || pos > MAX_ITENS) {
                printf("Posição inválida!\n");
                break;
            }

            strcpy(mochila[pos - 1].nome, "vazio");
            strcpy(mochila[pos - 1].tipo, "nenhum");
            mochila[pos - 1].quantidade = 0;

            printf("Item descartado!\n");
            break;
        }

        case 3:
            if (!inventario_preenchido) {
                printf("Adicione itens antes.\n");
                break;
            }
            listarInventario(mochila);
            break;

        case 4:
            if (!inventario_preenchido) {
                printf("Adicione itens antes.\n");
                break;
            }
            organizarMochila(mochila);
            mochila_ordenada = 1;
            break;

        case 5: {
            if (!inventario_preenchido) {
                printf("Adicione itens antes.\n");
                break;
            }
            if (!mochila_ordenada) {
                printf("Você precisa organizar a mochila antes!\n");
                break;
            }

            char chave[30];
            printf("Digite o nome do componente que deseja buscar: ");
            scanf(" %[^\n]s", chave);

            int pos = buscaBinaria(mochila, chave);

            if (pos >= 0)
                printf("Componente encontrado no slot %d!\n", pos + 1);
            else
                printf("Componente NÃO encontrado.\n");
            break;
        }

        }

    } while (opcao != 0);

    printf("\nTorre de fuga ativada! Boa sorte, sobrevivente!\n");
    return 0;
}
