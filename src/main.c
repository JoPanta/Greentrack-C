#include <stdio.h>
#include <string.h>
#include "plantas.h"
#include "regas.h"
#include "tarefas.h"
#include "ficheiros.h"

/* data atual: dias desde 01/01/2026 (100 = aprox. 10 abril 2026) */
#define DATA_ATUAL 100

int main(void) {
    /* Carrega toda a informação dos ficheiros CSV para a memória no arranque */
    carregar_dados();

    int opcao;

    /* Ciclo principal do menu que garante pelo menos uma execução */
    do {
        printf("\n=== GreenTrack ===\n");
        printf("1. Listar plantas\n");
        printf("2. Adicionar planta\n");
        printf("3. Verificar plantas que precisam de rega\n");
        printf("4. Registar rega\n");
        printf("5. Listar tarefas\n");
        printf("6. Criar tarefa\n");
        printf("7. Concluir tarefa\n");
        printf("8. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            listar_plantas();
            break;

        case 2: {
            char nome[50], especie[50], data_plantio[11];
            int intervalo;

            /* Leitura com formatação segura para aceitar espaços e evitar overflow */
            printf("Nome: ");
            scanf(" %49[^\n]", nome);
            printf("Especie: ");
            scanf(" %49[^\n]", especie);
            printf("Data de plantio (DD/MM/AAAA): ");
            scanf(" %10[^\n]", data_plantio);
            printf("Intervalo de rega (dias): ");
            scanf("%d", &intervalo);
            if (adicionar_planta(nome, especie, data_plantio, intervalo, DATA_ATUAL))
                printf("Planta adicionada.\n");
            break;
        }

        case 3:
            verificar_rega(DATA_ATUAL);
            break;

        case 4: {
            int id, quantidade;

            printf("ID da planta: ");
            scanf("%d", &id);
            printf("Quantidade de agua (ml): ");
            scanf("%d", &quantidade);
            registar_rega(id, DATA_ATUAL, quantidade);
            break;
        }

        case 5:
            listar_tarefas();
            break;

        case 6:
        {
            char descricao[100];
            int data_prevista;

            printf("Descricao: ");

            /* Limpa o buffer do teclado (lixo deixado pelos scanf anteriores) */
            int c;
            while ((c = getchar()) != '\n' && c != EOF);

            /* leitura segura de strings longas com fgets */
            fgets(descricao, sizeof(descricao), stdin);

            /* remove \n final de enter */
            int len = strlen(descricao);

            if (len > 0 && descricao[len - 1] == '\n')
                descricao[len - 1] = '\0';

            printf("Data prevista (dias desde 01/01/2026): ");
            scanf("%d", &data_prevista);
            
            if (criar_tarefa(descricao, data_prevista))
                printf("Tarefa criada.\n");
            break;
        }

        case 7: {
            int id;
            printf("ID da tarefa: ");
            scanf("%d", &id);
            concluir_tarefa(id);
            break;
        }

        case 8:
            printf("A sair...\n");
            break;

        default:
            printf("Opcao invalida.\n");
        }

    } while (opcao != 8);

    return 0;
}
