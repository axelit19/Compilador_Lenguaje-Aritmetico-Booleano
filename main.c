#include <stdio.h>
#include <stdlib.h>

/* Declaraciones externas provistas por Flex y Bison */
extern FILE *yyin;
extern int yylineno;
extern int errores_lexicos;
extern int errores_sintacticos;
extern int errores_semanticos;
extern int yyparse(void);


void yyerror(const char *s) {
    fprintf(stderr, "Error sintactico (linea %d): %s\n", yylineno, s);
    errores_sintacticos++;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <archivo_fuente>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror("No se pudo abrir el archivo fuente");
        return 1;
    }

    printf("Compilando %s...\n", argv[1]);

    /* Fase 1 y 2: Análisis léxico y sintáctico */
    yyparse();
    fclose(yyin);

    int total_errores = errores_lexicos + errores_sintacticos+ errores_semanticos;

    /* Fase 3: Análisis semántico */
    /* Si ya tienes errores_semanticos, súmalo aquí:
       total_errores += errores_semanticos;
    */

    if (total_errores > 0) {
        fprintf(stderr, "\nCompilacion detenida: %d error(es) encontrado(s) "
                        "(Lexicos: %d, Sintacticos: %d, Semanticos: %d).\n",
                total_errores, errores_lexicos, errores_sintacticos, errores_semanticos);
        return 1;
    }

    printf("Analisis lexico y sintactico exitoso (0 errores).\n");
    /* Siguientes fases:
       1. Imprimir / guardar Código de Tres Direcciones (TAC)
       2. Generar ensamblador Motorola 68HC11 (ORG $0000 / ORG $C000)
    */

    return 0;
}