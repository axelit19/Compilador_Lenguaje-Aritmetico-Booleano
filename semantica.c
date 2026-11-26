#include <stdio.h>
#include "semantico.h"


int en_rango_8bits(int valor, int linea) {
    if (valor < -128 || valor > 255) {
        fprintf(stderr, "Error semantico (linea %d): literal %d fuera de rango de 8 bits [-128, 255].\n",
                linea, valor);
        errores_semanticos++;
        return 0;
    }
    return 1;
}

TipoDato tipo_literal(int valor) {
    if (valor < 0) return TIPO_S;
    if (valor >= 128) return TIPO_U;
    return TIPO_SNU;
}

TipoDato tipo_bitwise(TipoDato izq, TipoDato der) {
    if (izq == TIPO_ERROR || der == TIPO_ERROR) return TIPO_ERROR;
    if (izq == TIPO_S && der == TIPO_S) return TIPO_S;
    return TIPO_U;
}

TipoDato tipo_aritmetica(TipoDato izq, TipoDato der, int linea) {
    if (izq == TIPO_ERROR || der == TIPO_ERROR) return TIPO_ERROR;
    if (izq==TIPO_SNU) return der;
    if (der==TIPO_SNU) return izq;
    if (izq != der) {
        fprintf(stderr, "Error semantico (linea %d): incompatibilidad de tipos en operacion aritmetica.\n", linea);
        errores_semanticos++;
        return TIPO_ERROR;
    }
    return izq;
}

int validar_asignacion(TipoDato dest, TipoDato expr, int linea) {
    if (dest == TIPO_ERROR || expr == TIPO_ERROR) return 0;
    if (dest == TIPO_U && expr == TIPO_S) {
        fprintf(stderr, "Error semantico (linea %d): asignacion prohibida unsigned <- signed.\n", linea);
        errores_semanticos++;
        return 0;
    }
    return 1;
}

int validar_condicion(TipoDato izq, TipoDato der, int linea) {
    if (izq == TIPO_ERROR || der == TIPO_ERROR) return 0;
    if (izq == TIPO_SNU || der == TIPO_SNU) return 1;
    if (izq != der) {
        fprintf(stderr, "Error semantico (linea %d): incompatibilidad de tipos en condicion relacional.\n", linea);
        errores_semanticos++;
        return 0;
    }
    return 1;
}

TipoDato tipo_unario_menos(ExprInfo expr, int linea) {
    if (expr.tipo == TIPO_ERROR) return TIPO_ERROR;
    if (expr.es_literal) {
        int valor_negado = -expr.valor;
        if (!en_rango_8bits(valor_negado, linea)) return TIPO_ERROR;
        return tipo_literal(valor_negado);
    }
    if (expr.tipo == TIPO_U) {
        fprintf(stderr, "Error semantico (linea %d): operacion unaria '-' no permitida en unsigned.\n", linea);
        errores_semanticos++;
        return TIPO_ERROR;
    }
    return TIPO_S;
}
