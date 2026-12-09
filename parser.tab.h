/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     NUM_DEC = 258,
     NUM_HEX = 259,
     ID = 260,
     SIGNED = 261,
     UNSIGNED = 262,
     IF = 263,
     GOTO = 264,
     ASIG = 265,
     PUNTO = 266,
     DOSPUNTOS = 267,
     PAR_IZQ = 268,
     PAR_DER = 269,
     IG = 270,
     DES = 271,
     MIG = 272,
     MEG = 273,
     MENQ = 274,
     MAYQ = 275,
     OR = 276,
     XOR = 277,
     AND = 278,
     MENOS = 279,
     MAS = 280,
     UMENOS = 281
   };
#endif
/* Tokens.  */
#define NUM_DEC 258
#define NUM_HEX 259
#define ID 260
#define SIGNED 261
#define UNSIGNED 262
#define IF 263
#define GOTO 264
#define ASIG 265
#define PUNTO 266
#define DOSPUNTOS 267
#define PAR_IZQ 268
#define PAR_DER 269
#define IG 270
#define DES 271
#define MIG 272
#define MEG 273
#define MENQ 274
#define MAYQ 275
#define OR 276
#define XOR 277
#define AND 278
#define MENOS 279
#define MAS 280
#define UMENOS 281




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 39 "parser.y"
{
    int ival;
    char *sval;
    const char *op_str;
    TipoDato tipo;
    ExprInfo expr;
    CondInfo cond;
}
/* Line 1529 of yacc.c.  */
#line 110 "parser.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

