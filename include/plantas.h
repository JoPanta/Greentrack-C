#ifndef PLANTAS_H
#define PLANTAS_H

#define MAX_PLANTAS 100

typedef struct {
    int id;
    char nome[50];
    char especie[50];
    char data_plantio[11]; /* DD/MM/AAAA */
    int intervalo_rega;    /* em dias */
    int ultima_rega;       /* dias desde 01/01/2026 */
} Planta;

int adicionar_planta(const char *nome, const char *especie,
                     const char *data_plantio, int intervalo, int data_atual);
void listar_plantas(void);
int verificar_rega(int data_atual);
int atualizar_ultima_rega(int id_planta, int data);
int total_plantas(void);
Planta *array_plantas(void);
void carregar_plantas(const Planta *dados, int n);

#endif
