#include <stdio.h>
#include <string.h>
#include "tac.h"

#define MAX_TAC 1000
#define MAX_TEMP 512

TAC lista_tac[MAX_TAC];
int num_tac = 0;
TempInfo lista_temp[MAX_TEMP];
int num_temp = 0;

TipoDato concretar_tipo(TipoDato t) {
    if (t == TIPO_S) {
        return TIPO_S;
    } else {
        return TIPO_U;
    }
}

TipoDato tipo_comparacion(TipoDato t1, TipoDato t2) {
    if (t1 == TIPO_ERROR || t2 == TIPO_ERROR) {
        return TIPO_ERROR;
    } else if (t1 == TIPO_S || t2 == TIPO_S) {
        return TIPO_S;
    } else {
        return TIPO_U;
    }
}

void nuevo_temporal(TipoDato tipo, char *destino) {
    if (num_temp >= MAX_TEMP) {
        fprintf(stderr, "Error: se ha alcanzado el límite de temporales.\n");
        return;
    }
    TipoDato concreto = concretar_tipo(tipo);
    snprintf(destino, 32, "t%d", num_temp + 1);
    strcpy(lista_temp[num_temp].nombre, destino);
    lista_temp[num_temp].tipo = concreto;
    num_temp++;
}

void nuevo_tac(OpTAC op, const char *res, const char *arg1, const char *arg2,
               const char *op_rel, TipoDato tipo) {
    if (num_tac >= MAX_TAC) {
        fprintf(stderr, "Error: se ha alcanzado el límite de TAC.\n");
        return;
    }
    TAC *instruccion = &lista_tac[num_tac++];
    instruccion->op = op;
    instruccion->tipo = concretar_tipo(tipo);
    snprintf(instruccion->res,    sizeof(instruccion->res),    "%s", res    ? res    : "");
    snprintf(instruccion->arg1,   sizeof(instruccion->arg1),   "%s", arg1   ? arg1   : "");
    snprintf(instruccion->arg2,   sizeof(instruccion->arg2),   "%s", arg2   ? arg2   : "");
    snprintf(instruccion->op_rel, sizeof(instruccion->op_rel), "%s", op_rel ? op_rel : "");
}

static char letra_tipo(TipoDato tipo) {
    switch (tipo) {
        case TIPO_S: return 's';
        case TIPO_U: return 'u';
        default:     return 'u';
    }
}

void imprimir_tac(void) {
    printf("\nCódigo de Tres Direcciones (TAC):\n");
    for (int i = 0; i < num_tac; i++) {
        TAC *instruccion = &lista_tac[i];
        char t = letra_tipo(instruccion->tipo);

        switch (instruccion->op) {
            case TAC_ASIGNACION:
                if (instruccion->res[0] == 't' && instruccion->res[1] >= '0' && instruccion->res[1] <= '9')
                    printf("%s (%c) = %s\n", instruccion->res, t, instruccion->arg1);
                else
                    printf("%s = %s\n", instruccion->res, instruccion->arg1);
                break;
            case TAC_SUMA:
                printf("%s (%c) = %s + %s\n", instruccion->res, t, instruccion->arg1, instruccion->arg2);
                break;
            case TAC_RESTA:
                printf("%s (%c) = %s - %s\n", instruccion->res, t, instruccion->arg1, instruccion->arg2);
                break;
            case TAC_AND:
                printf("%s (%c) = %s AND %s\n", instruccion->res, t, instruccion->arg1, instruccion->arg2);
                break;
            case TAC_OR:
                printf("%s (%c) = %s OR %s\n", instruccion->res, t, instruccion->arg1, instruccion->arg2);
                break;
            case TAC_XOR:
                printf("%s (%c) = %s XOR %s\n", instruccion->res, t, instruccion->arg1, instruccion->arg2);
                break;
            case TAC_UMENOS:
                printf("%s (%c) = -%s\n", instruccion->res, t, instruccion->arg1);
                break;
            case TAC_ETIQUETA:
                printf("%s:\n", instruccion->res);
                break;
            case TAC_GOTO:
                printf("goto %s\n", instruccion->res);
                break;
            case TAC_IF_GOTO:
                printf("if %s %s %s (%c) goto %s\n",
                       instruccion->arg1, instruccion->op_rel, instruccion->arg2, t, instruccion->res);
                break;
        }
    }
}