/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PHASE2_H_INCLUDED
# define YY_YY_PHASE2_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    IF = 258,                      /* IF  */
    ELSE = 259,                    /* ELSE  */
    WHILE = 260,                   /* WHILE  */
    FOR = 261,                     /* FOR  */
    FUNCTION = 262,                /* FUNCTION  */
    RETURN = 263,                  /* RETURN  */
    BREAK = 264,                   /* BREAK  */
    CONTINUE = 265,                /* CONTINUE  */
    AND = 266,                     /* AND  */
    NOT = 267,                     /* NOT  */
    OR = 268,                      /* OR  */
    LOCAL = 269,                   /* LOCAL  */
    TRUE = 270,                    /* TRUE  */
    FALSE = 271,                   /* FALSE  */
    NIL = 272,                     /* NIL  */
    OPERATOR_EQ = 273,             /* OPERATOR_EQ  */
    OPERATOR_NEQ = 274,            /* OPERATOR_NEQ  */
    OPERATOR_LEQ = 275,            /* OPERATOR_LEQ  */
    OPERATOR_GEQ = 276,            /* OPERATOR_GEQ  */
    OPERATOR_AS = 277,             /* OPERATOR_AS  */
    OPERATOR_PP = 278,             /* OPERATOR_PP  */
    OPERATOR_P = 279,              /* OPERATOR_P  */
    OPERATOR_SS = 280,             /* OPERATOR_SS  */
    OPERATOR_S = 281,              /* OPERATOR_S  */
    OPERATOR_L = 282,              /* OPERATOR_L  */
    OPERATOR_G = 283,              /* OPERATOR_G  */
    OPERATOR_M = 284,              /* OPERATOR_M  */
    OPERATOR_MOD = 285,            /* OPERATOR_MOD  */
    OPERATOR_DIV = 286,            /* OPERATOR_DIV  */
    PUNCTUATION_O_CB = 287,        /* PUNCTUATION_O_CB  */
    PUNCTUATION_C_CB = 288,        /* PUNCTUATION_C_CB  */
    PUNCTUATION_O_P = 289,         /* PUNCTUATION_O_P  */
    PUNCTUATION_C_P = 290,         /* PUNCTUATION_C_P  */
    PUNCTUATION_O_SB = 291,        /* PUNCTUATION_O_SB  */
    PUNCTUATION_C_SB = 292,        /* PUNCTUATION_C_SB  */
    PUNCTUATION_S = 293,           /* PUNCTUATION_S  */
    PUNCTUATION_CM = 294,          /* PUNCTUATION_CM  */
    PUNCTUATION_D_C = 295,         /* PUNCTUATION_D_C  */
    PUNCTUATION_C = 296,           /* PUNCTUATION_C  */
    PUNCTUATION_D_D = 297,         /* PUNCTUATION_D_D  */
    PUNCTUATION_D = 298,           /* PUNCTUATION_D  */
    INTEGER = 299,                 /* INTEGER  */
    REAL = 300,                    /* REAL  */
    STRING = 301,                  /* STRING  */
    ID = 302,                      /* ID  */
    OPERATOR_UMIN = 303            /* OPERATOR_UMIN  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define IF 258
#define ELSE 259
#define WHILE 260
#define FOR 261
#define FUNCTION 262
#define RETURN 263
#define BREAK 264
#define CONTINUE 265
#define AND 266
#define NOT 267
#define OR 268
#define LOCAL 269
#define TRUE 270
#define FALSE 271
#define NIL 272
#define OPERATOR_EQ 273
#define OPERATOR_NEQ 274
#define OPERATOR_LEQ 275
#define OPERATOR_GEQ 276
#define OPERATOR_AS 277
#define OPERATOR_PP 278
#define OPERATOR_P 279
#define OPERATOR_SS 280
#define OPERATOR_S 281
#define OPERATOR_L 282
#define OPERATOR_G 283
#define OPERATOR_M 284
#define OPERATOR_MOD 285
#define OPERATOR_DIV 286
#define PUNCTUATION_O_CB 287
#define PUNCTUATION_C_CB 288
#define PUNCTUATION_O_P 289
#define PUNCTUATION_C_P 290
#define PUNCTUATION_O_SB 291
#define PUNCTUATION_C_SB 292
#define PUNCTUATION_S 293
#define PUNCTUATION_CM 294
#define PUNCTUATION_D_C 295
#define PUNCTUATION_C 296
#define PUNCTUATION_D_D 297
#define PUNCTUATION_D 298
#define INTEGER 299
#define REAL 300
#define STRING 301
#define ID 302
#define OPERATOR_UMIN 303

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 110 "phase2.y"

    char*   stringValue;
    int     intValue;
    double  realValue;
    struct SymbolTableEntry* symNode;
    struct expr* exprNode;
    struct call* callNode;
    struct indexList* indexNode;
    struct forprefix* forNode; 
    struct stmt_t* stmtNode;

#line 175 "phase2.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PHASE2_H_INCLUDED  */
