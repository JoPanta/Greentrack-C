#ifndef REGAS_H
#define REGAS_H

#define MAX_REGAS 500

typedef struct {
    int id_rega;
    int id_planta;
    int data_rega;
    int quantidade_agua; /* em ml */
} Rega;

int registar_rega(int id_planta, int data, int quantidade);
void listar_regas(void);
int total_regas(void);
Rega *array_regas(void);
void carregar_regas(const Rega *dados, int n);

#endif
