%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantico.h"
#include "tac.h"

extern int yylex();
extern int yylineno;
extern int errores_lexicos;
void yyerror(const char *s);

int errores_sintacticos = 0;

static ExprInfo emitir_binaria(OpTAC op, TipoDato t, ExprInfo izq, ExprInfo der) {
    ExprInfo res = { t, 0, 0, 0, "" };
    if (t == TIPO_ERROR) return res;
    nuevo_temporal(t, res.dir);
    res.es_temp = 1;
    nuevo_tac(op, res.dir, izq.dir, der.dir, NULL, t);
    return res;
}

static void emitir_asignacion(const char *dest, TipoDato tipo_dest, ExprInfo expr) {
    if (tipo_dest == TIPO_ERROR || expr.tipo == TIPO_ERROR) return;
    TipoDato concreto = concretar_tipo(tipo_dest);

    if (expr.es_temp) {
        nuevo_tac(TAC_ASIGNACION, dest, expr.dir, NULL, NULL, concreto);
    } else {
        char temp[32];
        nuevo_temporal(concreto, temp);
        nuevo_tac(TAC_ASIGNACION, temp, expr.dir, NULL, NULL, concreto);
        nuevo_tac(TAC_ASIGNACION, dest, temp, NULL, NULL, concreto);
    }
}
%}

%union {
    int ival;
    char *sval;
    const char *op_str;
    TipoDato tipo;
    ExprInfo expr;
    CondInfo cond;
}

%token <ival> NUM_DEC NUM_HEX
%token <sval> ID

%token SIGNED UNSIGNED IF GOTO
%token ASIG PUNTO DOSPUNTOS PAR_IZQ PAR_DER
%token IG DES MIG MEG MENQ MAYQ

%type <tipo> tipo
%type <expr> expr
%type <cond> condicion
%type <op_str> op_rel

%left OR
%left XOR
%left AND
%left MAS MENOS
%right UMENOS

%%

programa:
      lista_elementos {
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
      tipo ID PUNTO {
        declarar_variable($2, $1, yylineno);
      }
    | tipo ID ASIG expr PUNTO {
        if (declarar_variable($2, $1, yylineno) && validar_asignacion($1, $4.tipo, yylineno)) {
            emitir_asignacion($2, $1, $4);
        }
      }
    ;

sentencia:
      ID ASIG expr PUNTO {
        TipoDato tipo_dest = obtener_tipo_variable($1, yylineno);
        if (validar_asignacion(tipo_dest, $3.tipo, yylineno)) {
            emitir_asignacion($1, tipo_dest, $3);
        }
      }
    | ID DOSPUNTOS {
        definir_etiqueta($1, yylineno);
        nuevo_tac(TAC_ETIQUETA, $1, NULL, NULL, NULL, TIPO_U);
      }
    | GOTO ID PUNTO {
        registrar_uso_etiqueta($2, yylineno);
        nuevo_tac(TAC_GOTO, $2, NULL, NULL, NULL, TIPO_U);
      }
    | IF condicion GOTO ID PUNTO {
        registrar_uso_etiqueta($4, yylineno);
        if ($2.valida) {
            nuevo_tac(TAC_IF_GOTO, $4, $2.arg1, $2.arg2, $2.op_rel, $2.tipo);
        }
      }
    ;

condicion:
      expr op_rel expr {
        $$.valida = validar_condicion($1.tipo, $3.tipo, yylineno);
        $$.tipo = tipo_comparacion($1.tipo, $3.tipo);
        strcpy($$.arg1, $1.dir);
        strcpy($$.arg2, $3.dir);
        strcpy($$.op_rel, $2);
      }
    ;

op_rel:
      IG   { $$ = "=="; }
    | DES  { $$ = "!="; }
    | MIG  { $$ = "<="; }
    | MEG  { $$ = ">="; }
    | MENQ { $$ = "<"; }
    | MAYQ { $$ = ">"; }
    ;

expr:
      expr MAS expr           { $$ = emitir_binaria(TAC_SUMA,  tipo_aritmetica($1.tipo, $3.tipo, yylineno), $1, $3); }
    | expr MENOS expr         { $$ = emitir_binaria(TAC_RESTA, tipo_aritmetica($1.tipo, $3.tipo, yylineno), $1, $3); }
    | expr AND expr           { $$ = emitir_binaria(TAC_AND,   tipo_bitwise($1.tipo, $3.tipo), $1, $3); }
    | expr XOR expr           { $$ = emitir_binaria(TAC_XOR,   tipo_bitwise($1.tipo, $3.tipo), $1, $3); }
    | expr OR expr            { $$ = emitir_binaria(TAC_OR,    tipo_bitwise($1.tipo, $3.tipo), $1, $3); }
    | MENOS expr %prec UMENOS {
          TipoDato t = tipo_unario_menos($2, yylineno);
          $$ = (ExprInfo){ t, $2.es_literal, -$2.valor, 0, "" };
          if (t != TIPO_ERROR) {
              if ($2.es_literal) {
                  snprintf($$.dir, sizeof($$.dir), "%d", -$2.valor);
              } else {
                  nuevo_temporal(t, $$.dir);
                  $$.es_temp = 1;
                  nuevo_tac(TAC_UMENOS, $$.dir, $2.dir, NULL, NULL, t);
              }
          }
      }
    | PAR_IZQ expr PAR_DER    { $$ = $2; }
    | ID {
          TipoDato t = obtener_tipo_variable($1, yylineno);
          $$ = (ExprInfo){ t, 0, 0, 0, "" };
          snprintf($$.dir, sizeof($$.dir), "%s", $1);
      }
    | NUM_DEC {
          TipoDato t = en_rango_8bits($1, yylineno) ? tipo_literal($1) : TIPO_ERROR;
          $$ = (ExprInfo){ t, 1, $1, 0, "" };
          snprintf($$.dir, sizeof($$.dir), "%d", $1);
      }
    | NUM_HEX {
          TipoDato t = en_rango_8bits($1, yylineno) ? tipo_literal($1) : TIPO_ERROR;
          $$ = (ExprInfo){ t, 1, $1, 0, "" };
          snprintf($$.dir, sizeof($$.dir), "0x%02X", $1);
      }
    ;

%%