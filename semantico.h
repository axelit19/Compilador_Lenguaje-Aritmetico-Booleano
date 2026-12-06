#ifndef SEMANTICO_H
#define SEMANTICO_H

#include "tabla_simbolos.h"

typedef struct {
    TipoDato tipo;
    int es_literal;
    int valor;
    int es_temp;
    char dir[32];
} ExprInfo;

int en_rango_8bits(int valor, int linea);
TipoDato tipo_literal(int valor);
TipoDato tipo_bitwise(TipoDato izq, TipoDato der);
TipoDato tipo_aritmetica(TipoDato izq, TipoDato der, int linea);
TipoDato tipo_unario_menos(ExprInfo expr, int linea);
int validar_asignacion(TipoDato dest, TipoDato expr, int linea);
int validar_condicion(TipoDato izq, TipoDato der, int linea);

#endif