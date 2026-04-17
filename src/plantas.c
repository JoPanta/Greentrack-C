#include <stdio.h>
#include <string.h>
#include "plantas.h"
#include "ficheiros.h"

/* Variáveis globais encapsuladas (static) */
static Planta plantas[MAX_PLANTAS];
static int num_plantas = 0;
static int proximo_id = 1;

int adicionar_planta(const char *nome, const char *especie,
                     const char *data_plantio, int intervalo, int data_atual) {

    /* Prevenção de Buffer Overflow */
    if (num_plantas >= MAX_PLANTAS) {
        printf("Limite de plantas atingido.\n");
        return 0;
    }
    
    plantas[num_plantas].id = proximo_id++;

    /* Uso de strncpy para segurança das strings */
    strncpy(plantas[num_plantas].nome, nome, 49);
    plantas[num_plantas].nome[49] = '\0';

    strncpy(plantas[num_plantas].especie, especie, 49);
    plantas[num_plantas].especie[49] = '\0';

    strncpy(plantas[num_plantas].data_plantio, data_plantio, 10);
    plantas[num_plantas].data_plantio[10] = '\0';

    plantas[num_plantas].intervalo_rega = intervalo;
    plantas[num_plantas].ultima_rega = data_atual;

    num_plantas++;

    /* Persistência imediata dos dados, sem input necessário do user */
    guardar_plantas();
    return 1;
}

void listar_plantas(void) {
    if (num_plantas == 0) {
        printf("Nenhuma planta registada.\n");
        return;
    }
    printf("=== PLANTAS ===\n");
    for (int i = 0; i < num_plantas; i++) {
        printf("ID: %d | Nome: %s | Especie: %s | Plantio: %s | Rega cada %d dias | Ultima rega: dia %d\n",
               plantas[i].id, plantas[i].nome, plantas[i].especie,
               plantas[i].data_plantio, plantas[i].intervalo_rega,
               plantas[i].ultima_rega);
    }
}

int verificar_rega(int data_atual) {
    int count = 0;
    printf("=== PLANTAS QUE PRECISAM DE REGA ===\n");
    for (int i = 0; i < num_plantas; i++) {
        int dias = data_atual - plantas[i].ultima_rega;
        if (dias >= plantas[i].intervalo_rega) {
            printf("Planta %s (ID: %d) precisa de rega! (ultima: %d dias atras)\n",
                   plantas[i].nome, plantas[i].id, dias);
            count++;
        }
    }
    if (count == 0)
        printf("Todas as plantas estao regadas.\n");
    return count;
}

int atualizar_ultima_rega(int id_planta, int data) {
    for (int i = 0; i < num_plantas; i++) {
        if (plantas[i].id == id_planta) {
            plantas[i].ultima_rega = data;
            return 1;
        }
    }
    return 0;
}


int total_plantas(void) {
    return num_plantas;
}

Planta *array_plantas(void) {
    return plantas;
}

void carregar_plantas(const Planta *dados, int n) {
    memcpy(plantas, dados, n * sizeof(Planta));
    num_plantas = n;
    proximo_id = 1;

    /* Garante que o proximo_id é superior ao maior ID lido do ficheiro, automaticamente como referido no enunciado */
    for (int i = 0; i < n; i++) {
        if (plantas[i].id >= proximo_id)
            proximo_id = plantas[i].id + 1;
    }
}
