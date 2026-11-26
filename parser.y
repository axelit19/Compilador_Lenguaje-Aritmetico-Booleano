
%{
#include <stdio.h>
#include <stdlib.h>
#include "semantico.h"

extern int yylex();
extern int yylineno;
extern int errores_lexicos;
void yyerror(const char *s);

int errores_sintacticos = 0;
%}

%union {
    int ival;
    char *sval;
    TipoDato tipo;
    ExprInfo expr;
}


%token <ival> NUM_DEC NUM_HEX
%token <sval> ID


%token SIGNED UNSIGNED IF GOTO
%token ASIG PUNTO DOSPUNTOS PAR_IZQ PAR_DER
%token IG DES MIG MEG MENQ MAYQ

%type <tipo> tipo
%type <expr> expr


%left OR
%left XOR
%left AND
%left MAS MENOS
%right UMENOS

%%

programa:
      lista_elementos{
        verificar_etiquetas_pendientes();
      }
    ;


lista_elementos:
      lista_elementos elemento
    | elemento
    ;

elemento:
      declaracion
    | sentencia
    ;

tipo:
      SIGNED    { $$ = TIPO_S; }
    | UNSIGNED  { $$ = TIPO_U; }
    ;

declaracion:
      tipo ID PUNTO{
        declarar_variable($2, $1, yylineno);
      }
    | tipo ID ASIG expr PUNTO{
        declarar_variable($2, $1, yylineno);
        validar_asignacion($1, $4.tipo, yylineno);
    }
    ;

sentencia:
      ID ASIG expr PUNTO{
        TipoDato tipo_dest = obtener_tipo_variable($1, yylineno);
        validar_asignacion(tipo_dest, $3.tipo, yylineno);
      }
    | ID DOSPUNTOS{
        definir_etiqueta($1, yylineno);
    }
    | GOTO ID PUNTO{
        registrar_uso_etiqueta($2, yylineno);
    }
    | IF condicion GOTO ID PUNTO{
        registrar_uso_etiqueta($4, yylineno);
    }
    ;

condicion:
      expr op_rel expr{
        validar_condicion($1.tipo, $3.tipo, yylineno);
      }
    ;

op_rel:
      IG | DES | MIG | MEG | MENQ | MAYQ
    ;

expr:
      expr MAS expr           { $$ = (ExprInfo){ tipo_aritmetica($1.tipo, $3.tipo, yylineno), 0, 0 }; }
    | expr MENOS expr         { $$ = (ExprInfo){ tipo_aritmetica($1.tipo, $3.tipo, yylineno), 0, 0 }; }
    | expr AND expr           { $$ = (ExprInfo){ tipo_bitwise($1.tipo, $3.tipo), 0, 0 }; }
    | expr XOR expr           { $$ = (ExprInfo){ tipo_bitwise($1.tipo, $3.tipo), 0, 0 }; }
    | expr OR expr            { $$ = (ExprInfo){ tipo_bitwise($1.tipo, $3.tipo), 0, 0 }; }
    | MENOS expr %prec UMENOS { $$ = (ExprInfo){ tipo_unario_menos($2, yylineno), 0, 0 }; }
    | PAR_IZQ expr PAR_DER    { $$ = $2; }
    | ID                      { $$ = (ExprInfo){ obtener_tipo_variable($1, yylineno), 0, 0 }; }
    | NUM_DEC {
          TipoDato t = en_rango_8bits($1, yylineno) ? tipo_literal($1) : TIPO_ERROR;
          $$ = (ExprInfo){ t, 1, $1 };
      }
    | NUM_HEX {
          TipoDato t = en_rango_8bits($1, yylineno) ? tipo_literal($1) : TIPO_ERROR;
          $$ = (ExprInfo){ t, 1, $1 };
      }
    ;


%%
