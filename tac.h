#ifndef TAC_H
#define TAC_H

#include "tabla_simbolos.h"

typedef enum{
    TAC_ASIGNACION,
    TAC_SUMA,
    TAC_RESTA,
    TAC_AND,
    TAC_OR,
    TAC_XOR,
    TAC_UMENOS,
    TAC_ETIQUETA,
    TAC_GOTO,
    TAC_IF_GOTO
} OpTAC;

typedef struct{
    OpTAC op;
    char res[32];
    char arg1[32];
    char arg2[32];
    char op_rel[8];
    TipoDato tipo;
} TAC;

typedef struct {
    char nombre[32];
    TipoDato tipo;
} TempInfo;

typedef struct {
    char arg1[32];
    char arg2[32];
    char op_rel[8];
    TipoDato tipo;
    int valida;
} CondInfo;

TipoDato concretar_tipo(TipoDato t);
TipoDato tipo_comparacion(TipoDato t1, TipoDato t2);
void nuevo_temporal (TipoDato tipo, char *destino);
void nuevo_tac(OpTAC op, const char *res, const char *arg1, const char *arg2,const char *op_rel, TipoDato tipo);
void imprimir_tac(void);

#endif