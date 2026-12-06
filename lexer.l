%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantico.h"
#include "tac.h"
#include "parser.tab.h"

int errores_lexicos = 0;
%}

%option noyywrap
%option yylineno
%option nounput noinput

%%

 
[ \t\r\n]+              {  }
"--".*                {  }


"int8"                  { return SIGNED; }
"uint8"                 { return UNSIGNED; }
"if"                    { return IF; }
"then"                  { return GOTO; }
"&&"                    { return AND; }
"|"                     { return OR; }
"&|"                    { return XOR; }


"=="                    { return IG; }
"!="                    { return DES; }
"<="                    { return MIG; }
">="                    { return MEG; }
"<"                     { return MENQ; }
">"                     { return MAYQ; }


":="                    { return ASIG; }
"+"                     { return  MAS; }
"-"                     { return MENOS; }


"."                     { return PUNTO; }
":"                     { return DOSPUNTOS; }
"("                     { return PAR_IZQ; }
")"                     { return PAR_DER; }

 
0[xX][0-9a-fA-F]+       { yylval.ival = (int)strtol(yytext, NULL, 16); return NUM_HEX; }
0[xX][0-9a-zA-Z_]*      { fprintf(stderr, "Error léxico (linea %d): número hexadecimal inválido '%s'\n", yylineno, yytext); errores_lexicos++; }
[0-9]+                  { yylval.ival = atoi(yytext); return NUM_DEC; }

[a-zA-Z_][a-zA-Z0-9_]*  { yylval.sval = strdup(yytext); return ID; }





.                       {fprintf(stderr, "Error léxico (linea %d): carácter no reconocido '%c'\n", yylineno, *yytext); errores_lexicos++; }

%%