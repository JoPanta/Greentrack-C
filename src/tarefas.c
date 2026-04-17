#include <stdio.h>
#include <string.h>
#include "tarefas.h"
#include "ficheiros.h"

/* Variáveis globais encapsuladas (static) */
static Tarefa tarefas[MAX_TAREFAS];
static int num_tarefas = 0;
static int proximo_id = 1;

int criar_tarefa(const char *descricao, int data_prevista) {
    if (num_tarefas >= MAX_TAREFAS) {
        printf("Limite de tarefas atingido.\n");
        return 0;
    }

    /* Geração automática do ID e cópia segura da descrição */
    tarefas[num_tarefas].id_tarefa = proximo_id++;

    strncpy(tarefas[num_tarefas].descricao, descricao, 99);
    tarefas[num_tarefas].descricao[99] = '\0';

    tarefas[num_tarefas].data_prevista = data_prevista;
    tarefas[num_tarefas].concluida = 0;
    num_tarefas++;

     /* Persistência imediata dos dados, sem input necessário do user */
    guardar_tarefas();
    return 1;
}

void listar_tarefas(void) {
    if (num_tarefas == 0) {
        printf("Nenhuma tarefa registada.\n");
        return;
    }
    
    printf("=== TAREFAS ===\n");
    for (int i = 0; i < num_tarefas; i++) {
        
        char *estado;
        if (tarefas[i].concluida == 1) {
            estado = "Concluida";
        } else {
            estado = "Pendente";
        }

        printf("ID: %d | %s | Prevista: dia %d | Estado: %s\n",
               tarefas[i].id_tarefa, 
               tarefas[i].descricao,
               tarefas[i].data_prevista,
               estado);
    }
}

int concluir_tarefa(int id) {
    for (int i = 0; i < num_tarefas; i++) {

        if (tarefas[i].id_tarefa == id) {

            if (tarefas[i].concluida) {
                printf("Tarefa %d ja esta concluida.\n", id);
                return 0;
            }

            tarefas[i].concluida = 1;
            printf("Tarefa %d concluida.\n", id);
             /* Persistência imediata dos dados */
            guardar_tarefas();
            return 1;
        }
    }
    printf("Tarefa com ID %d nao encontrada.\n", id);
    return 0;
}

int total_tarefas(void) {
    return num_tarefas;
}

Tarefa *array_tarefas(void) {
    return tarefas;
}

void carregar_tarefas(const Tarefa *dados, int n) {
    memcpy(tarefas, dados, n * sizeof(Tarefa));
    num_tarefas = n;
    proximo_id = 1;

    /* Garante que o ID da próxima tarefa não é igual */
    for (int i = 0; i < n; i++) {
        if (tarefas[i].id_tarefa >= proximo_id)
            proximo_id = tarefas[i].id_tarefa + 1;
    }
}
