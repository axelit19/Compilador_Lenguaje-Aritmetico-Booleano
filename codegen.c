#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "codegen.h"
#include "tac.h"
#include "tabla_simbolos.h"

extern TAC lista_tac[];
extern int num_tac;
extern TempInfo lista_temp[];
extern int num_temp;

static void formatear_operando(const char *op, char *dest, size_t tam) {
    if (isdigit((unsigned char)op[0]) || op[0] == '-') {
        long val = (strncmp(op, "0x", 2) == 0 || strncmp(op, "0X", 2) == 0)
                   ? strtol(op, NULL, 16)
                   : strtol(op, NULL, 10);
        unsigned int byte8 = (unsigned int)(val & 0xFF);
        snprintf(dest, tam, "#$%02X", byte8);
    } else {
        snprintf(dest, tam, "%s", op);
    }
}

static const char* instruccion_salto(const char *op_rel, TipoDato tipo) {
    int es_signed = (tipo == TIPO_S);
    if (strcmp(op_rel, "==") == 0) return "BEQ";
    if (strcmp(op_rel, "!=") == 0) return "BNE";
    if (strcmp(op_rel, "<")  == 0) return es_signed ? "BLT" : "BLO";
    if (strcmp(op_rel, "<=") == 0) return es_signed ? "BLE" : "BLS";
    if (strcmp(op_rel, ">")  == 0) return es_signed ? "BGT" : "BHI";
    if (strcmp(op_rel, ">=") == 0) return es_signed ? "BGE" : "BHS";
    return "BRA";
}

void generar_asm(void) {
    char op1[32], op2[32];

    printf("\nEnsamblador Motorola:\n");
    printf("        ORG $0000\n");
    emitir_variables_asm();
    for (int i = 0; i < num_temp; i++) {
        printf("%-12s RMB 1\n", lista_temp[i].nombre);
    }

    printf("\n        ORG $C000\n");
    for (int i = 0; i < num_tac; i++) {
        TAC *in = &lista_tac[i];

        switch (in->op) {
            case TAC_ASIGNACION:
                if (strcmp(in->arg1, "0") == 0 || strcmp(in->arg1, "0x00") == 0) {
                    printf("        CLR %s\n", in->res);
                } else {
                    formatear_operando(in->arg1, op1, sizeof(op1));
                    printf("        LDAA %s\n", op1);
                    printf("        STAA %s\n", in->res);
                }
                break;

            case TAC_SUMA:
                formatear_operando(in->arg1, op1, sizeof(op1));
                formatear_operando(in->arg2, op2, sizeof(op2));
                printf("        LDAA %s\n", op1);
                printf("        ADDA %s\n", op2);
                printf("        STAA %s\n", in->res);
                break;

            case TAC_RESTA:
                formatear_operando(in->arg1, op1, sizeof(op1));
                formatear_operando(in->arg2, op2, sizeof(op2));
                printf("        LDAA %s\n", op1);
                printf("        SUBA %s\n", op2);
                printf("        STAA %s\n", in->res);
                break;

            case TAC_AND:
                formatear_operando(in->arg1, op1, sizeof(op1));
                formatear_operando(in->arg2, op2, sizeof(op2));
                printf("        LDAA %s\n", op1);
                printf("        ANDA %s\n", op2);
                printf("        STAA %s\n", in->res);
                break;

            case TAC_OR:
                formatear_operando(in->arg1, op1, sizeof(op1));
                formatear_operando(in->arg2, op2, sizeof(op2));
                printf("        LDAA %s\n", op1);
                printf("        ORAA %s\n", op2);
                printf("        STAA %s\n", in->res);
                break;

            case TAC_XOR:
                formatear_operando(in->arg1, op1, sizeof(op1));
                formatear_operando(in->arg2, op2, sizeof(op2));
                printf("        LDAA %s\n", op1);
                printf("        EORA %s\n", op2);
                printf("        STAA %s\n", in->res);
                break;

            case TAC_UMENOS:
                formatear_operando(in->arg1, op1, sizeof(op1));
                printf("        LDAA #$00\n");
                printf("        SUBA %s\n", op1);
                printf("        STAA %s\n", in->res);
                break;

            case TAC_ETIQUETA:
                printf("%s:\n", in->res);
                break;

            case TAC_GOTO:
                printf("        JMP %s\n", in->res);
                break;

            case TAC_IF_GOTO:
                formatear_operando(in->arg1, op1, sizeof(op1));
                formatear_operando(in->arg2, op2, sizeof(op2));
                printf("        LDAA %s\n", op1);
                printf("        CMPA %s\n", op2);
                printf("        %s %s\n", instruccion_salto(in->op_rel, in->tipo), in->res);
                break;
        }
    }
}