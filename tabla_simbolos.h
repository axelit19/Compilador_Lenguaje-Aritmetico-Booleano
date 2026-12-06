#ifndef TABLA_SIMBOLOS_H
#define TABLA_SIMBOLOS_H

typedef enum {
    TIPO_ERROR = -1,
    TIPO_S = 0, // int8 (signed)
    TIPO_U = 1,  // uint8 (unsigned)
    TIPO_SNU = 2 // signed y unsigned 
} TipoDato;

typedef struct {
    char *nombre;
    TipoDato tipo;
    int linea;
} VarSimbolo;

typedef struct {
    char *nombre;
    int definida;   
    int linea_uso;
} EtiquetaSimbolo;

extern int errores_semanticos;

int declarar_variable(const char *nombre, TipoDato tipo, int linea);
TipoDato obtener_tipo_variable(const char *nombre, int linea);

void registrar_uso_etiqueta(const char *nombre, int linea);
void definir_etiqueta(const char *nombre, int linea);
void verificar_etiquetas_pendientes(void);
void emitir_variables_asm(void);

#endif