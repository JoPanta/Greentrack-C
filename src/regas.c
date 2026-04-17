#include <stdio.h>
#include <string.h>
#include "regas.h"
#include "plantas.h"
#include "ficheiros.h"

/* Variáveis globais encapuladas (static) */
static Rega regas[MAX_REGAS];
static int num_regas = 0;

int registar_rega(int id_planta, int data, int quantidade) {
    if (num_regas >= MAX_REGAS) {
        printf("Limite de regas atingido.\n");
        return 0;
    }

    /* verificar que a planta existe */
    int encontrou = 0;
    Planta *arr = array_plantas();
    for (int i = 0; i < total_plantas(); i++) {
        if (arr[i].id == id_planta) {
            encontrou = 1;
            break;
        }
    }
    if (!encontrou) {
        printf("Planta com ID %d nao existe.\n", id_planta);
        return 0;
    }

    /* Registo da nova rega */
    regas[num_regas].id_rega = num_regas + 1;
    regas[num_regas].id_planta = id_planta;
    regas[num_regas].data_rega = data;
    regas[num_regas].quantidade_agua = quantidade;
    num_regas++;

    /* atualiza também o estado da planta.csv não só da rega.csv */
    atualizar_ultima_rega(id_planta, data);
    guardar_regas();
    guardar_plantas();
    return 1;
}

void listar_regas(void) {
    if (num_regas == 0) {
        printf("Nenhuma rega registada.\n");
        return;
    }
    printf("=== REGAS ===\n");
    for (int i = 0; i < num_regas; i++) {
        printf("ID: %d | Planta ID: %d | Dia: %d | Quantidade: %d ml\n",
               regas[i].id_rega, regas[i].id_planta,
               regas[i].data_rega, regas[i].quantidade_agua);
    }
}

int total_regas(void) {
    return num_regas;
}

Rega *array_regas(void) {
    return regas;
}

void carregar_regas(const Rega *dados, int n) {
    memcpy(regas, dados, n * sizeof(Rega));
    num_regas = n;
}
