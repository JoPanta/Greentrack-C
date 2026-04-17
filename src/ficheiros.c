#include <stdio.h>
#include "ficheiros.h"
#include "plantas.h"
#include "regas.h"
#include "tarefas.h"

void carregar_dados(void) {
    FILE *f;
    int n;

    /* plantas */
    f = fopen("plantas.csv", "r");
    if (f != NULL) {
        Planta buf[MAX_PLANTAS];
        n = 0;
        /* Leitura segura: previne overflow e valida o formato da linha */
        while (n < MAX_PLANTAS &&
               fscanf(f, "%d,%49[^,],%49[^,],%10[^,],%d,%d\n",
                      &buf[n].id, buf[n].nome, buf[n].especie,
                      buf[n].data_plantio, &buf[n].intervalo_rega,
                      &buf[n].ultima_rega) == 6) {
            n++;
        }
        fclose(f);
        carregar_plantas(buf, n);
    }

    /* regas */
    f = fopen("regas.csv", "r");
    if (f != NULL) {
        Rega buf[MAX_REGAS];
        n = 0;
        while (n < MAX_REGAS &&
               fscanf(f, "%d,%d,%d,%d\n",
                      &buf[n].id_rega, &buf[n].id_planta,
                      &buf[n].data_rega, &buf[n].quantidade_agua) == 4) {
            n++;
        }
        fclose(f);
        carregar_regas(buf, n);
    }

    /* tarefas */
    f = fopen("tarefas.csv", "r");
    if (f != NULL) {
        Tarefa buf[MAX_TAREFAS];
        n = 0;
        while (n < MAX_TAREFAS &&
               fscanf(f, "%d,%99[^,],%d,%d\n",
                      &buf[n].id_tarefa, buf[n].descricao,
                      &buf[n].data_prevista, &buf[n].concluida) == 4) {
            n++;
        }
        fclose(f);
        carregar_tarefas(buf, n);
    }
}

void guardar_plantas(void) {
    FILE *f = fopen("plantas.csv", "w");
    if (f == NULL) { printf("Erro ao guardar plantas.csv\n"); return; }
    Planta *arr = array_plantas();
    
    /* Obtém os dados do módulo das plantas sem quebrar o encapsulamento */
    for (int i = 0; i < total_plantas(); i++) {
        fprintf(f, "%d,%s,%s,%s,%d,%d\n",
                arr[i].id, arr[i].nome, arr[i].especie,
                arr[i].data_plantio, arr[i].intervalo_rega, arr[i].ultima_rega);
    }
    fclose(f);
}

void guardar_regas(void) {
    FILE *f = fopen("regas.csv", "w");
    if (f == NULL) { printf("Erro ao guardar regas.csv\n"); return; }
    Rega *arr = array_regas();
    for (int i = 0; i < total_regas(); i++) {
        fprintf(f, "%d,%d,%d,%d\n",
                arr[i].id_rega, arr[i].id_planta,
                arr[i].data_rega, arr[i].quantidade_agua);
    }
    fclose(f);
}

void guardar_tarefas(void) {
    FILE *f = fopen("tarefas.csv", "w");
    if (f == NULL) { printf("Erro ao guardar tarefas.csv\n"); return; }
    Tarefa *arr = array_tarefas();
    for (int i = 0; i < total_tarefas(); i++) {
        fprintf(f, "%d,%s,%d,%d\n",
                arr[i].id_tarefa, arr[i].descricao,
                arr[i].data_prevista, arr[i].concluida);
    }
    fclose(f);
}
