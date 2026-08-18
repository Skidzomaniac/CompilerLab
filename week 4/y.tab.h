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

#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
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
    IDENTIFIER = 258,              /* IDENTIFIER  */
    CONSTANT = 259,                /* CONSTANT  */
    STRING_LITERAL = 260,          /* STRING_LITERAL  */
    STATIC = 261,                  /* STATIC  */
    VOID = 262,                    /* VOID  */
    CHAR = 263,                    /* CHAR  */
    SHORT = 264,                   /* SHORT  */
    INT = 265,                     /* INT  */
    LONG = 266,                    /* LONG  */
    FLOAT = 267,                   /* FLOAT  */
    DOUBLE = 268,                  /* DOUBLE  */
    SIGNED = 269,                  /* SIGNED  */
    UNSIGNED = 270,                /* UNSIGNED  */
    BOOL = 271,                    /* BOOL  */
    IF = 272,                      /* IF  */
    ELSE = 273,                    /* ELSE  */
    WHILE = 274,                   /* WHILE  */
    DO = 275,                      /* DO  */
    FOR = 276,                     /* FOR  */
    CONTINUE = 277,                /* CONTINUE  */
    BREAK = 278,                   /* BREAK  */
    RETURN = 279,                  /* RETURN  */
    CASE = 280,                    /* CASE  */
    DEFAULT = 281,                 /* DEFAULT  */
    INC = 282,                     /* INC  */
    DEC = 283,                     /* DEC  */
    LE = 284,                      /* LE  */
    GE = 285,                      /* GE  */
    EQ = 286,                      /* EQ  */
    NE = 287,                      /* NE  */
    LAND = 288,                    /* LAND  */
    LOR = 289,                     /* LOR  */
    SHL = 290,                     /* SHL  */
    SHR = 291,                     /* SHR  */
    MUL_ASSIGN = 292,              /* MUL_ASSIGN  */
    DIV_ASSIGN = 293,              /* DIV_ASSIGN  */
    MOD_ASSIGN = 294,              /* MOD_ASSIGN  */
    ADD_ASSIGN = 295,              /* ADD_ASSIGN  */
    SUB_ASSIGN = 296,              /* SUB_ASSIGN  */
    SHL_ASSIGN = 297,              /* SHL_ASSIGN  */
    SHR_ASSIGN = 298,              /* SHR_ASSIGN  */
    AND_ASSIGN = 299,              /* AND_ASSIGN  */
    XOR_ASSIGN = 300,              /* XOR_ASSIGN  */
    OR_ASSIGN = 301,               /* OR_ASSIGN  */
    ELLIPSIS = 302,                /* ELLIPSIS  */
    LOWER_THAN_ELSE = 303          /* LOWER_THAN_ELSE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define IDENTIFIER 258
#define CONSTANT 259
#define STRING_LITERAL 260
#define STATIC 261
#define VOID 262
#define CHAR 263
#define SHORT 264
#define INT 265
#define LONG 266
#define FLOAT 267
#define DOUBLE 268
#define SIGNED 269
#define UNSIGNED 270
#define BOOL 271
#define IF 272
#define ELSE 273
#define WHILE 274
#define DO 275
#define FOR 276
#define CONTINUE 277
#define BREAK 278
#define RETURN 279
#define CASE 280
#define DEFAULT 281
#define INC 282
#define DEC 283
#define LE 284
#define GE 285
#define EQ 286
#define NE 287
#define LAND 288
#define LOR 289
#define SHL 290
#define SHR 291
#define MUL_ASSIGN 292
#define DIV_ASSIGN 293
#define MOD_ASSIGN 294
#define ADD_ASSIGN 295
#define SUB_ASSIGN 296
#define SHL_ASSIGN 297
#define SHR_ASSIGN 298
#define AND_ASSIGN 299
#define XOR_ASSIGN 300
#define OR_ASSIGN 301
#define ELLIPSIS 302
#define LOWER_THAN_ELSE 303

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 15 "a4_230101119.y"

    char *str;

#line 167 "y.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
