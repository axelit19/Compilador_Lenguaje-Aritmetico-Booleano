#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabla_simbolos.h"

#define MAX_VARS 256
#define MAX_ETIQ 256

static VarSimbolo tabla_vars[MAX_VARS];
static int num_vars = 0;

static EtiquetaSimbolo tabla_etiq[MAX_ETIQ];
static int num_etiq = 0;

int errores_semanticos = 0;

static int buscar_var(const char *nombre) {
    for (int i = 0; i < num_vars; i++) {
        if (strcmp(tabla_vars[i].nombre, nombre) == 0) return i;
    }
    return -1;
}

int declarar_variable(const char *nombre, TipoDato tipo, int linea) {
    if (buscar_var(nombre) != -1) {
        fprintf(stderr, "Error semantico (linea %d): variable '%s' redeclarada.\n", linea, nombre);
        errores_semanticos++;
        return 0;
    }
    if (num_vars >= MAX_VARS) {
        fprintf(stderr, "Error semantico (linea %d): tabla de variables llena.\n", linea);
        errores_semanticos++;
        return 0;
    }
    tabla_vars[num_vars].nombre = strdup(nombre);
    tabla_vars[num_vars].tipo = tipo;
    tabla_vars[num_vars].linea = linea;
    num_vars++;
    return 1;
}

TipoDato obtener_tipo_variable(const char *nombre, int linea) {
    int var = buscar_var(nombre);
    if (var == -1) {
        fprintf(stderr, "Error semantico (linea %d): variable '%s' no declarada.\n", linea, nombre);
        errores_semanticos++;
        return TIPO_ERROR;
    }
    return tabla_vars[var].tipo;
}

static int buscar_etiqueta(const char *nombre) {
    for (int i = 0; i < num_etiq; i++) {
        if (strcmp(tabla_etiq[i].nombre, nombre) == 0) return i;
    }
    return -1;
}

void registrar_uso_etiqueta(const char *nombre, int linea) {
    int etiqueta = buscar_etiqueta(nombre);
    if (etiqueta != -1) return; 
    if (num_etiq >= MAX_ETIQ) {
        fprintf(stderr, "Error semantico (linea %d): tabla de etiquetas llena.\n", linea);
        errores_semanticos++;
        return;
    }
    tabla_etiq[num_etiq].nombre = strdup(nombre);
    tabla_etiq[num_etiq].definida = 0;
    tabla_etiq[num_etiq].linea_uso = linea;
    num_etiq++;
}

void definir_etiqueta(const char *nombre, int linea) {
    int etiqueta = buscar_etiqueta(nombre);
    if (etiqueta == -1) {
        if (num_etiq >= MAX_ETIQ) {
            fprintf(stderr, "Error semantico (linea %d): tabla de etiquetas llena.\n", linea);
            errores_semanticos++;
            return;
        }
        tabla_etiq[num_etiq].nombre = strdup(nombre);
        tabla_etiq[num_etiq].definida = 1;
        tabla_etiq[num_etiq].linea_uso = linea;
        num_etiq++;
    } else if (tabla_etiq[etiqueta].definida) {
        fprintf(stderr, "Error semantico (linea %d): etiqueta '%s' duplicada.\n", linea, nombre);
        errores_semanticos++;
    } else {
        tabla_etiq[etiqueta].definida = 1;
    }
}

void verificar_etiquetas_pendientes(void) {
    for (int i = 0; i < num_etiq; i++) {
        if (!tabla_etiq[i].definida) {
            fprintf(stderr, "Error semantico (linea %d): etiqueta '%s' usada pero nunca definida.\n",
                    tabla_etiq[i].linea_uso, tabla_etiq[i].nombre);
            errores_semanticos++;
        }
    }
}

void emitir_variables_asm(void) {
    for (int i = 0; i < num_vars; i++) {
        printf("%-12s RMB 1\n", tabla_vars[i].nombre);
    }
}