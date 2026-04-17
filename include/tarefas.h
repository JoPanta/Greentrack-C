#ifndef TAREFAS_H
#define TAREFAS_H

#define MAX_TAREFAS 200

typedef struct {
    int id_tarefa;
    char descricao[100];
    int data_prevista; /* dias desde 01/01/2026 */
    int concluida;     /* 0 = pendente, 1 = concluida */
} Tarefa;

int criar_tarefa(const char *descricao, int data_prevista);
void listar_tarefas(void);
int concluir_tarefa(int id);
int total_tarefas(void);
Tarefa *array_tarefas(void);
void carregar_tarefas(const Tarefa *dados, int n);

#endif
