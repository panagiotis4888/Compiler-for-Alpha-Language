/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "phase2.y"

    #include <stdio.h>
    
    #include "phase4.h"

    int yyerror (char* yaccProvideMessage);
    int yylex (void);

    extern int yylineno;
    extern char* yytext;
    extern FILE*yyin;
    
    unsigned int totalscope=0;
    unsigned int funNum=0;
    
    SymbolTableEntry *currentSymbol;
    void synartishGiaFunction22(struct expr *x);
    
    /* to symbol table */
    struct SymTable SyMTABLE;
    int loopcounter=0;
    int functcounter=0;
    


#line 97 "phase2.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "phase2.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IF = 3,                         /* IF  */
  YYSYMBOL_ELSE = 4,                       /* ELSE  */
  YYSYMBOL_WHILE = 5,                      /* WHILE  */
  YYSYMBOL_FOR = 6,                        /* FOR  */
  YYSYMBOL_FUNCTION = 7,                   /* FUNCTION  */
  YYSYMBOL_RETURN = 8,                     /* RETURN  */
  YYSYMBOL_BREAK = 9,                      /* BREAK  */
  YYSYMBOL_CONTINUE = 10,                  /* CONTINUE  */
  YYSYMBOL_AND = 11,                       /* AND  */
  YYSYMBOL_NOT = 12,                       /* NOT  */
  YYSYMBOL_OR = 13,                        /* OR  */
  YYSYMBOL_LOCAL = 14,                     /* LOCAL  */
  YYSYMBOL_TRUE = 15,                      /* TRUE  */
  YYSYMBOL_FALSE = 16,                     /* FALSE  */
  YYSYMBOL_NIL = 17,                       /* NIL  */
  YYSYMBOL_OPERATOR_EQ = 18,               /* OPERATOR_EQ  */
  YYSYMBOL_OPERATOR_NEQ = 19,              /* OPERATOR_NEQ  */
  YYSYMBOL_OPERATOR_LEQ = 20,              /* OPERATOR_LEQ  */
  YYSYMBOL_OPERATOR_GEQ = 21,              /* OPERATOR_GEQ  */
  YYSYMBOL_OPERATOR_AS = 22,               /* OPERATOR_AS  */
  YYSYMBOL_OPERATOR_PP = 23,               /* OPERATOR_PP  */
  YYSYMBOL_OPERATOR_P = 24,                /* OPERATOR_P  */
  YYSYMBOL_OPERATOR_SS = 25,               /* OPERATOR_SS  */
  YYSYMBOL_OPERATOR_S = 26,                /* OPERATOR_S  */
  YYSYMBOL_OPERATOR_L = 27,                /* OPERATOR_L  */
  YYSYMBOL_OPERATOR_G = 28,                /* OPERATOR_G  */
  YYSYMBOL_OPERATOR_M = 29,                /* OPERATOR_M  */
  YYSYMBOL_OPERATOR_MOD = 30,              /* OPERATOR_MOD  */
  YYSYMBOL_OPERATOR_DIV = 31,              /* OPERATOR_DIV  */
  YYSYMBOL_PUNCTUATION_O_CB = 32,          /* PUNCTUATION_O_CB  */
  YYSYMBOL_PUNCTUATION_C_CB = 33,          /* PUNCTUATION_C_CB  */
  YYSYMBOL_PUNCTUATION_O_P = 34,           /* PUNCTUATION_O_P  */
  YYSYMBOL_PUNCTUATION_C_P = 35,           /* PUNCTUATION_C_P  */
  YYSYMBOL_PUNCTUATION_O_SB = 36,          /* PUNCTUATION_O_SB  */
  YYSYMBOL_PUNCTUATION_C_SB = 37,          /* PUNCTUATION_C_SB  */
  YYSYMBOL_PUNCTUATION_S = 38,             /* PUNCTUATION_S  */
  YYSYMBOL_PUNCTUATION_CM = 39,            /* PUNCTUATION_CM  */
  YYSYMBOL_PUNCTUATION_D_C = 40,           /* PUNCTUATION_D_C  */
  YYSYMBOL_PUNCTUATION_C = 41,             /* PUNCTUATION_C  */
  YYSYMBOL_PUNCTUATION_D_D = 42,           /* PUNCTUATION_D_D  */
  YYSYMBOL_PUNCTUATION_D = 43,             /* PUNCTUATION_D  */
  YYSYMBOL_INTEGER = 44,                   /* INTEGER  */
  YYSYMBOL_REAL = 45,                      /* REAL  */
  YYSYMBOL_STRING = 46,                    /* STRING  */
  YYSYMBOL_ID = 47,                        /* ID  */
  YYSYMBOL_OPERATOR_UMIN = 48,             /* OPERATOR_UMIN  */
  YYSYMBOL_YYACCEPT = 49,                  /* $accept  */
  YYSYMBOL_loopstart = 50,                 /* loopstart  */
  YYSYMBOL_loopend = 51,                   /* loopend  */
  YYSYMBOL_loopstmt = 52,                  /* loopstmt  */
  YYSYMBOL_funcblockstart = 53,            /* funcblockstart  */
  YYSYMBOL_funcblockend = 54,              /* funcblockend  */
  YYSYMBOL_program = 55,                   /* program  */
  YYSYMBOL_statement = 56,                 /* statement  */
  YYSYMBOL_stmt = 57,                      /* stmt  */
  YYSYMBOL_expr = 58,                      /* expr  */
  YYSYMBOL_term = 59,                      /* term  */
  YYSYMBOL_assignexpr = 60,                /* assignexpr  */
  YYSYMBOL_primary = 61,                   /* primary  */
  YYSYMBOL_lvalue = 62,                    /* lvalue  */
  YYSYMBOL_63_1 = 63,                      /* $@1  */
  YYSYMBOL_member = 64,                    /* member  */
  YYSYMBOL_call = 65,                      /* call  */
  YYSYMBOL_callsuffix = 66,                /* callsuffix  */
  YYSYMBOL_normcall = 67,                  /* normcall  */
  YYSYMBOL_methodcall = 68,                /* methodcall  */
  YYSYMBOL_elist = 69,                     /* elist  */
  YYSYMBOL_commaexpr = 70,                 /* commaexpr  */
  YYSYMBOL_objectdef = 71,                 /* objectdef  */
  YYSYMBOL_indexed = 72,                   /* indexed  */
  YYSYMBOL_commaindex = 73,                /* commaindex  */
  YYSYMBOL_indexedelem = 74,               /* indexedelem  */
  YYSYMBOL_block = 75,                     /* block  */
  YYSYMBOL_76_2 = 76,                      /* $@2  */
  YYSYMBOL_77_3 = 77,                      /* $@3  */
  YYSYMBOL_funcname = 78,                  /* funcname  */
  YYSYMBOL_funcprefix = 79,                /* funcprefix  */
  YYSYMBOL_funcargs = 80,                  /* funcargs  */
  YYSYMBOL_81_4 = 81,                      /* $@4  */
  YYSYMBOL_82_5 = 82,                      /* $@5  */
  YYSYMBOL_funcbody = 83,                  /* funcbody  */
  YYSYMBOL_funcdef = 84,                   /* funcdef  */
  YYSYMBOL_const = 85,                     /* const  */
  YYSYMBOL_idlist = 86,                    /* idlist  */
  YYSYMBOL_87_6 = 87,                      /* $@6  */
  YYSYMBOL_commaidlist = 88,               /* commaidlist  */
  YYSYMBOL_ifprefix = 89,                  /* ifprefix  */
  YYSYMBOL_elseprefix = 90,                /* elseprefix  */
  YYSYMBOL_ifstmt = 91,                    /* ifstmt  */
  YYSYMBOL_whilestart = 92,                /* whilestart  */
  YYSYMBOL_whilecond = 93,                 /* whilecond  */
  YYSYMBOL_whilestmt = 94,                 /* whilestmt  */
  YYSYMBOL_N3 = 95,                        /* N3  */
  YYSYMBOL_N2 = 96,                        /* N2  */
  YYSYMBOL_N1 = 97,                        /* N1  */
  YYSYMBOL_M = 98,                         /* M  */
  YYSYMBOL_forprefix = 99,                 /* forprefix  */
  YYSYMBOL_forstmt = 100,                  /* forstmt  */
  YYSYMBOL_returnstmt = 101                /* returnstmt  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  72
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   529

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  49
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  53
/* YYNRULES -- Number of rules.  */
#define YYNRULES  113
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  193

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   303


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   136,   136,   137,   138,   140,   141,   143,   144,   148,
     155,   158,   160,   161,   163,   165,   173,   182,   194,   195,
     197,   201,   202,   210,   219,   226,   234,   241,   254,   268,
     282,   296,   310,   324,   335,   346,   351,   352,   360,   366,
     382,   399,   418,   436,   440,   469,   474,   475,   476,   483,
     489,   518,   518,   563,   583,   586,   592,   603,   604,   607,
     612,   618,   631,   632,   635,   646,   658,   662,   669,   689,
     692,   702,   719,   727,   731,   736,   749,   750,   749,   756,
     764,   784,   793,   807,   807,   807,   813,   821,   837,   841,
     845,   848,   852,   856,   863,   863,   882,   885,   905,   910,
     917,   924,   928,   940,   946,   954,   966,   967,   968,   969,
     971,   980,   997,  1001
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "IF", "ELSE", "WHILE",
  "FOR", "FUNCTION", "RETURN", "BREAK", "CONTINUE", "AND", "NOT", "OR",
  "LOCAL", "TRUE", "FALSE", "NIL", "OPERATOR_EQ", "OPERATOR_NEQ",
  "OPERATOR_LEQ", "OPERATOR_GEQ", "OPERATOR_AS", "OPERATOR_PP",
  "OPERATOR_P", "OPERATOR_SS", "OPERATOR_S", "OPERATOR_L", "OPERATOR_G",
  "OPERATOR_M", "OPERATOR_MOD", "OPERATOR_DIV", "PUNCTUATION_O_CB",
  "PUNCTUATION_C_CB", "PUNCTUATION_O_P", "PUNCTUATION_C_P",
  "PUNCTUATION_O_SB", "PUNCTUATION_C_SB", "PUNCTUATION_S",
  "PUNCTUATION_CM", "PUNCTUATION_D_C", "PUNCTUATION_C", "PUNCTUATION_D_D",
  "PUNCTUATION_D", "INTEGER", "REAL", "STRING", "ID", "OPERATOR_UMIN",
  "$accept", "loopstart", "loopend", "loopstmt", "funcblockstart",
  "funcblockend", "program", "statement", "stmt", "expr", "term",
  "assignexpr", "primary", "lvalue", "$@1", "member", "call", "callsuffix",
  "normcall", "methodcall", "elist", "commaexpr", "objectdef", "indexed",
  "commaindex", "indexedelem", "block", "$@2", "$@3", "funcname",
  "funcprefix", "funcargs", "$@4", "$@5", "funcbody", "funcdef", "const",
  "idlist", "$@6", "commaidlist", "ifprefix", "elseprefix", "ifstmt",
  "whilestart", "whilecond", "whilestmt", "N3", "N2", "N1", "M",
  "forprefix", "forstmt", "returnstmt", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-48)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     122,   -23,   -48,   -15,   -26,    -8,   -11,    -7,   215,    -1,
     -48,   -48,   -48,     0,     0,   215,     2,   163,   179,   -48,
       3,   -48,   -48,   -48,   -48,    33,   122,   -48,   269,   -48,
     -48,   -48,    75,   -48,   -14,   -48,   -48,     7,   -48,   -48,
     122,   -48,    24,   -48,   -48,   -48,   -48,   215,   215,   -48,
     -48,   -48,   290,   -48,   -48,   -48,   -48,    61,    48,   -14,
      48,   -48,   -48,   122,   374,    50,   215,   458,    52,    55,
     -48,   -48,   -48,   -48,   215,   215,   215,   215,   215,   215,
     215,   215,   215,   215,   215,   215,   215,   -48,   215,   -48,
     -48,   215,   215,    49,    56,   -48,   -48,   -48,   215,   215,
      57,   -48,   -48,    91,   215,   -48,   215,   395,    64,   -48,
     -48,    70,   122,   -48,    72,   245,    69,   -48,   -48,    71,
      36,   472,   486,   486,   498,   498,    -6,    -6,   498,   498,
     -48,   -48,   -48,   458,    77,   332,    80,   -48,    81,   353,
     -48,    68,    87,   -48,   -48,   122,   416,   122,   -48,    85,
     -48,   -48,    72,    89,   215,   215,   215,    92,   -48,   -48,
     215,   -48,   -48,   -48,   -48,   -48,   -48,   -48,   -48,   -48,
     215,   -48,    98,   437,   458,   -48,   100,   -48,   105,   -48,
     -48,   -48,   311,   -48,   -48,   -48,   102,   -48,   -48,   -48,
      79,   -48,   -48
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       8,     0,   103,     0,    81,     0,     0,     0,     0,     0,
      91,    92,    90,     0,     0,     0,    76,     0,    67,    20,
       0,    88,    93,    89,    50,     0,     7,    10,     0,    35,
      21,    43,    45,    54,    46,    47,    18,     0,    19,    49,
       0,    12,     0,    13,   108,    14,    15,     0,    67,    80,
      82,   112,     0,    16,    17,    38,    51,     0,    39,     0,
      41,    37,    79,     0,     0,     0,     0,    69,     0,     0,
      74,    53,     1,     9,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    11,     0,    40,
      42,    67,     0,     0,     0,    61,    62,    63,    67,     0,
       0,    83,     5,   101,     0,     2,    67,     0,     0,   113,
      52,     0,    77,    36,    48,     0,    66,    70,    71,    72,
      34,    33,    31,    32,    27,    29,    22,    23,    28,    30,
      24,    26,    25,    44,     0,     0,     0,    55,     0,     0,
      57,    96,     0,    87,   100,     0,     0,     0,   105,     0,
      99,   109,     0,     0,    67,     0,     0,     0,    64,    56,
      67,    59,    58,    94,    84,     6,   102,   104,     3,   107,
       0,    78,     0,     0,    68,    73,     0,    98,     0,    86,
       4,     2,     0,    60,    75,    65,    95,    85,   106,   110,
       0,   111,    97
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -48,   -48,   -48,   -39,   -48,   -48,   -48,    83,   -24,    -5,
     -48,   -48,   -48,    35,   -48,   -48,    39,   -48,   -48,   -48,
     -47,   -48,   -48,   -48,   -48,   -13,     1,   -48,   -48,   -48,
     -48,   -48,   -48,   -48,   -48,   -12,   -48,   -48,   -48,   -48,
     -48,   -48,   -48,   -48,   -48,   -48,   -48,   -48,   -48,   -48,
     -48,   -48,   -48
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,   147,   180,   148,   142,   179,    25,    26,    27,    28,
      29,    30,    31,    32,   110,    33,    34,    95,    96,    97,
      68,   116,    35,    69,   119,    70,    36,    63,   153,    50,
      37,   102,   141,   178,   143,    38,    39,   164,   177,   186,
      40,   145,    41,    42,   105,    43,   191,   181,   106,   170,
      44,    45,    46
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      52,   108,    73,    55,     8,    65,     9,    10,    11,    12,
      61,    47,    64,    67,     9,    13,   103,    14,    15,    48,
      98,    49,    99,    84,    85,    86,    17,    53,    18,   100,
      51,    54,    20,    72,    57,    62,    21,    22,    23,    24,
      20,   101,   107,    67,   134,   111,    56,    24,    58,    60,
      71,   138,    59,    59,    76,    77,    78,    79,   104,   149,
      80,   115,    81,    82,    83,    84,    85,    86,     4,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   129,   130,
     131,   132,    91,   133,    92,   114,    67,   135,    73,   117,
      93,    94,   118,    67,   139,   144,   136,    88,    89,   146,
      90,    67,   151,   137,   140,   152,   154,   172,   156,    91,
     157,    92,   158,   176,   160,   163,   161,    93,    94,    16,
     169,   166,   171,   168,    66,     1,   192,     2,     3,     4,
       5,     6,     7,   183,     8,   185,     9,    10,    11,    12,
     187,   190,   188,   165,   175,    13,   112,    14,    15,    67,
     173,   174,     0,     0,    16,    67,    17,     0,    18,     0,
      19,     0,    20,     0,     0,   182,    21,    22,    23,    24,
       4,     0,     0,     0,     0,     8,     0,     9,    10,    11,
      12,     0,     0,     0,     0,     0,    13,     0,    14,    15,
       0,     8,     0,     9,    10,    11,    12,    17,     0,    18,
       0,     0,    13,    20,    14,    15,     0,    21,    22,    23,
      24,    66,     0,    17,     0,    18,     0,     0,     0,    20,
       0,     0,     0,    21,    22,    23,    24,     8,     0,     9,
      10,    11,    12,     0,     0,     0,     0,     0,    13,     0,
      14,    15,     0,     0,     0,     0,     0,     0,     0,    17,
       0,    18,     0,     0,     0,    20,    74,     0,    75,    21,
      22,    23,    24,    76,    77,    78,    79,     0,     0,    80,
       0,    81,    82,    83,    84,    85,    86,     0,     0,     0,
      74,     0,    75,     0,     0,     0,   155,    76,    77,    78,
      79,     0,     0,    80,     0,    81,    82,    83,    84,    85,
      86,    74,     0,    75,     0,     0,     0,    87,    76,    77,
      78,    79,     0,     0,    80,     0,    81,    82,    83,    84,
      85,    86,    74,     0,    75,     0,     0,     0,   109,    76,
      77,    78,    79,     0,     0,    80,     0,    81,    82,    83,
      84,    85,    86,    74,     0,    75,     0,     0,     0,   189,
      76,    77,    78,    79,     0,     0,    80,     0,    81,    82,
      83,    84,    85,    86,    74,     0,    75,     0,     0,   159,
       0,    76,    77,    78,    79,     0,     0,    80,     0,    81,
      82,    83,    84,    85,    86,    74,     0,    75,     0,     0,
     162,     0,    76,    77,    78,    79,     0,     0,    80,     0,
      81,    82,    83,    84,    85,    86,    74,     0,    75,   113,
       0,     0,     0,    76,    77,    78,    79,     0,     0,    80,
       0,    81,    82,    83,    84,    85,    86,    74,     0,    75,
     150,     0,     0,     0,    76,    77,    78,    79,     0,     0,
      80,     0,    81,    82,    83,    84,    85,    86,    74,     0,
      75,   167,     0,     0,     0,    76,    77,    78,    79,     0,
       0,    80,     0,    81,    82,    83,    84,    85,    86,    74,
     184,    75,     0,     0,     0,     0,    76,    77,    78,    79,
       0,     0,    80,    74,    81,    82,    83,    84,    85,    86,
      76,    77,    78,    79,     0,     0,    80,     0,    81,    82,
      83,    84,    85,    86,    -1,    -1,    78,    79,     0,     0,
      80,     0,    81,    82,    83,    84,    85,    86,    -1,    -1,
       0,     0,    80,     0,    81,    -1,    -1,    84,    85,    86
};

static const yytype_int16 yycheck[] =
{
       5,    48,    26,     8,    12,    17,    14,    15,    16,    17,
      15,    34,    17,    18,    14,    23,    40,    25,    26,    34,
      34,    47,    36,    29,    30,    31,    34,    38,    36,    43,
      38,    38,    40,     0,    34,    33,    44,    45,    46,    47,
      40,    34,    47,    48,    91,    57,    47,    47,    13,    14,
      47,    98,    13,    14,    18,    19,    20,    21,    34,   106,
      24,    66,    26,    27,    28,    29,    30,    31,     7,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    34,    88,    36,    35,    91,    92,   112,    37,
      42,    43,    37,    98,    99,     4,    47,    22,    23,   104,
      25,   106,    38,    47,    47,    35,    34,   154,    39,    34,
      39,    36,    35,   160,    34,    47,    35,    42,    43,    32,
      35,   145,    33,   147,    32,     3,    47,     5,     6,     7,
       8,     9,    10,    35,    12,    35,    14,    15,    16,    17,
      35,    39,   181,   142,   157,    23,    63,    25,    26,   154,
     155,   156,    -1,    -1,    32,   160,    34,    -1,    36,    -1,
      38,    -1,    40,    -1,    -1,   170,    44,    45,    46,    47,
       7,    -1,    -1,    -1,    -1,    12,    -1,    14,    15,    16,
      17,    -1,    -1,    -1,    -1,    -1,    23,    -1,    25,    26,
      -1,    12,    -1,    14,    15,    16,    17,    34,    -1,    36,
      -1,    -1,    23,    40,    25,    26,    -1,    44,    45,    46,
      47,    32,    -1,    34,    -1,    36,    -1,    -1,    -1,    40,
      -1,    -1,    -1,    44,    45,    46,    47,    12,    -1,    14,
      15,    16,    17,    -1,    -1,    -1,    -1,    -1,    23,    -1,
      25,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    34,
      -1,    36,    -1,    -1,    -1,    40,    11,    -1,    13,    44,
      45,    46,    47,    18,    19,    20,    21,    -1,    -1,    24,
      -1,    26,    27,    28,    29,    30,    31,    -1,    -1,    -1,
      11,    -1,    13,    -1,    -1,    -1,    41,    18,    19,    20,
      21,    -1,    -1,    24,    -1,    26,    27,    28,    29,    30,
      31,    11,    -1,    13,    -1,    -1,    -1,    38,    18,    19,
      20,    21,    -1,    -1,    24,    -1,    26,    27,    28,    29,
      30,    31,    11,    -1,    13,    -1,    -1,    -1,    38,    18,
      19,    20,    21,    -1,    -1,    24,    -1,    26,    27,    28,
      29,    30,    31,    11,    -1,    13,    -1,    -1,    -1,    38,
      18,    19,    20,    21,    -1,    -1,    24,    -1,    26,    27,
      28,    29,    30,    31,    11,    -1,    13,    -1,    -1,    37,
      -1,    18,    19,    20,    21,    -1,    -1,    24,    -1,    26,
      27,    28,    29,    30,    31,    11,    -1,    13,    -1,    -1,
      37,    -1,    18,    19,    20,    21,    -1,    -1,    24,    -1,
      26,    27,    28,    29,    30,    31,    11,    -1,    13,    35,
      -1,    -1,    -1,    18,    19,    20,    21,    -1,    -1,    24,
      -1,    26,    27,    28,    29,    30,    31,    11,    -1,    13,
      35,    -1,    -1,    -1,    18,    19,    20,    21,    -1,    -1,
      24,    -1,    26,    27,    28,    29,    30,    31,    11,    -1,
      13,    35,    -1,    -1,    -1,    18,    19,    20,    21,    -1,
      -1,    24,    -1,    26,    27,    28,    29,    30,    31,    11,
      33,    13,    -1,    -1,    -1,    -1,    18,    19,    20,    21,
      -1,    -1,    24,    11,    26,    27,    28,    29,    30,    31,
      18,    19,    20,    21,    -1,    -1,    24,    -1,    26,    27,
      28,    29,    30,    31,    18,    19,    20,    21,    -1,    -1,
      24,    -1,    26,    27,    28,    29,    30,    31,    20,    21,
      -1,    -1,    24,    -1,    26,    27,    28,    29,    30,    31
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     5,     6,     7,     8,     9,    10,    12,    14,
      15,    16,    17,    23,    25,    26,    32,    34,    36,    38,
      40,    44,    45,    46,    47,    55,    56,    57,    58,    59,
      60,    61,    62,    64,    65,    71,    75,    79,    84,    85,
      89,    91,    92,    94,    99,   100,   101,    34,    34,    47,
      78,    38,    58,    38,    38,    58,    47,    34,    62,    65,
      62,    58,    33,    76,    58,    84,    32,    58,    69,    72,
      74,    47,     0,    57,    11,    13,    18,    19,    20,    21,
      24,    26,    27,    28,    29,    30,    31,    38,    22,    23,
      25,    34,    36,    42,    43,    66,    67,    68,    34,    36,
      43,    34,    80,    57,    34,    93,    97,    58,    69,    38,
      63,    84,    56,    35,    35,    58,    70,    37,    37,    73,
      58,    58,    58,    58,    58,    58,    58,    58,    58,    58,
      58,    58,    58,    58,    69,    58,    47,    47,    69,    58,
      47,    81,    53,    83,     4,    90,    58,    50,    52,    69,
      35,    38,    35,    77,    34,    41,    39,    39,    35,    37,
      34,    35,    37,    47,    86,    75,    57,    35,    57,    35,
      98,    33,    69,    58,    58,    74,    69,    87,    82,    54,
      51,    96,    58,    35,    33,    35,    88,    35,    52,    38,
      39,    95,    47
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    49,    50,    51,    52,    53,    54,    55,    55,    56,
      56,    57,    57,    57,    57,    57,    57,    57,    57,    57,
      57,    58,    58,    58,    58,    58,    58,    58,    58,    58,
      58,    58,    58,    58,    58,    58,    59,    59,    59,    59,
      59,    59,    59,    59,    60,    61,    61,    61,    61,    61,
      62,    63,    62,    62,    62,    64,    64,    64,    64,    65,
      65,    65,    66,    66,    67,    68,    69,    69,    70,    70,
      71,    71,    72,    73,    73,    74,    76,    77,    75,    75,
      78,    78,    79,    81,    82,    80,    83,    84,    85,    85,
      85,    85,    85,    85,    87,    86,    86,    88,    88,    89,
      90,    91,    91,    92,    93,    94,    95,    96,    97,    98,
      99,   100,   101,   101
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     3,     0,     0,     1,     0,     2,
       1,     2,     1,     1,     1,     1,     2,     2,     1,     1,
       1,     1,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     1,     3,     2,     2,     2,
       2,     2,     2,     1,     3,     1,     1,     1,     3,     1,
       1,     0,     3,     2,     1,     3,     4,     3,     4,     4,
       6,     2,     1,     1,     3,     5,     2,     0,     3,     0,
       3,     3,     2,     3,     0,     5,     0,     0,     5,     2,
       1,     0,     2,     0,     0,     5,     3,     3,     1,     1,
       1,     1,     1,     1,     0,     3,     0,     3,     0,     4,
       1,     2,     4,     1,     3,     3,     0,     0,     0,     0,
       7,     7,     2,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* loopstart: %empty  */
#line 136 "phase2.y"
                {++loopcounter;}
#line 1397 "phase2.c"
    break;

  case 3: /* loopend: %empty  */
#line 137 "phase2.y"
                {--loopcounter;}
#line 1403 "phase2.c"
    break;

  case 4: /* loopstmt: loopstart stmt loopend  */
#line 138 "phase2.y"
                                       {(yyval.stmtNode)=(yyvsp[-1].stmtNode);}
#line 1409 "phase2.c"
    break;

  case 5: /* funcblockstart: %empty  */
#line 140 "phase2.y"
                {++functcounter; push_loopstack(loopcounter); loopcounter=0; }
#line 1415 "phase2.c"
    break;

  case 6: /* funcblockend: %empty  */
#line 141 "phase2.y"
                {--functcounter; loopcounter=pop_loopstack();}
#line 1421 "phase2.c"
    break;

  case 7: /* program: statement  */
#line 143 "phase2.y"
                              {printf("program:statement\n");}
#line 1427 "phase2.c"
    break;

  case 8: /* program: %empty  */
#line 144 "phase2.y"
                     {printf("program:<empyt>\n");}
#line 1433 "phase2.c"
    break;

  case 9: /* statement: statement stmt  */
#line 148 "phase2.y"
                                   {
                        (yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode));
                        printf("statement:statement stmt\n");
                        (yyval.stmtNode)->breakList = mergelist((yyvsp[-1].stmtNode)->breakList, (yyvsp[0].stmtNode)->breakList);
                        (yyval.stmtNode)->contList = mergelist((yyvsp[-1].stmtNode)->contList, (yyvsp[0].stmtNode)->contList); 
                    }
#line 1445 "phase2.c"
    break;

  case 10: /* statement: stmt  */
#line 155 "phase2.y"
                          {(yyval.stmtNode)=(yyvsp[0].stmtNode); printf("statement: stmt\n");}
#line 1451 "phase2.c"
    break;

  case 11: /* stmt: expr PUNCTUATION_S  */
#line 158 "phase2.y"
                                       {printf("stmt:expr ;\n");(yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode));}
#line 1458 "phase2.c"
    break;

  case 12: /* stmt: ifstmt  */
#line 160 "phase2.y"
                             {printf("stmt:ifstmt \n");(yyval.stmtNode)=(yyvsp[0].stmtNode);}
#line 1464 "phase2.c"
    break;

  case 13: /* stmt: whilestmt  */
#line 161 "phase2.y"
                                {printf("stmt:whilestmt \n");(yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode));}
#line 1471 "phase2.c"
    break;

  case 14: /* stmt: forstmt  */
#line 163 "phase2.y"
                               {printf("stmt:forstmt \n");(yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode));}
#line 1478 "phase2.c"
    break;

  case 15: /* stmt: returnstmt  */
#line 165 "phase2.y"
                               {
                        (yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode));
                        if (functcounter==0){
                            yyerror("Error at return");
                        }
                        printf("stmt:returnstmt \n");
                    }
#line 1491 "phase2.c"
    break;

  case 16: /* stmt: BREAK PUNCTUATION_S  */
#line 173 "phase2.y"
                                        {
                        if (loopcounter==0){
                            yyerror("Error at break");
                        }
                        (yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode)); 
                        (yyval.stmtNode)->breakList = newlist(nextquadlabel());
                        emit(jump,NULL,NULL,0,0,yylineno);             
                    }
#line 1505 "phase2.c"
    break;

  case 17: /* stmt: CONTINUE PUNCTUATION_S  */
#line 182 "phase2.y"
                                            {
                        if (loopcounter==0){
                            yyerror("Error at continue");
                        }
                     
                        (yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode)); 
                        (yyval.stmtNode)->contList = newlist(nextquadlabel()); 
                        emit(jump,NULL,NULL,0,0,yylineno); 
                        
                        printf("stmt:continue ; \n");
                    }
#line 1522 "phase2.c"
    break;

  case 18: /* stmt: block  */
#line 194 "phase2.y"
                           {printf("stmt:block \n");(yyval.stmtNode)=(yyvsp[0].stmtNode);}
#line 1528 "phase2.c"
    break;

  case 19: /* stmt: funcdef  */
#line 195 "phase2.y"
                              {printf("stmt:funcdef \n");(yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode));}
#line 1535 "phase2.c"
    break;

  case 20: /* stmt: PUNCTUATION_S  */
#line 197 "phase2.y"
                                   {printf("stmt: ; \n");(yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode));}
#line 1542 "phase2.c"
    break;

  case 21: /* expr: assignexpr  */
#line 201 "phase2.y"
                               {(yyval.exprNode)=(yyvsp[0].exprNode); printf("expr: assignexpr \n"); }
#line 1548 "phase2.c"
    break;

  case 22: /* expr: expr OPERATOR_P expr  */
#line 202 "phase2.y"
                                          {
                        
                        (yyval.exprNode)=newexpr(arithexpr_e);
                        (yyval.exprNode)->sym = newtemp();
                        emit(add, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), (yyval.exprNode), 0 , yylineno);
                        
                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr + expr \n"); }
#line 1561 "phase2.c"
    break;

  case 23: /* expr: expr OPERATOR_S expr  */
#line 210 "phase2.y"
                                          {
                        (yyval.exprNode)=newexpr(arithexpr_e);
                        (yyval.exprNode)->sym = newtemp();
                        emit(sub, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), (yyval.exprNode), 0 , yylineno);
                        
                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr - expr \n");
                    
                    }
#line 1575 "phase2.c"
    break;

  case 24: /* expr: expr OPERATOR_M expr  */
#line 219 "phase2.y"
                                          {
                         (yyval.exprNode)=newexpr(arithexpr_e);
                        (yyval.exprNode)->sym = newtemp();
                        emit(mul, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), (yyval.exprNode), 0 , yylineno);
                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr - expr \n");
                    }
#line 1587 "phase2.c"
    break;

  case 25: /* expr: expr OPERATOR_DIV expr  */
#line 226 "phase2.y"
                                            {
                        (yyval.exprNode)=newexpr(arithexpr_e);
                        (yyval.exprNode)->sym = newtemp();
                        emit(diiv, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), (yyval.exprNode), 0 , yylineno);
                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr / expr \n");
                    
                    }
#line 1600 "phase2.c"
    break;

  case 26: /* expr: expr OPERATOR_MOD expr  */
#line 234 "phase2.y"
                                            {
                        (yyval.exprNode)=newexpr(arithexpr_e);
                        (yyval.exprNode)->sym = newtemp();
                        emit(mod, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), (yyval.exprNode), 0 , yylineno);
                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr %% expr \n");
                    }
#line 1612 "phase2.c"
    break;

  case 27: /* expr: expr OPERATOR_LEQ expr  */
#line 241 "phase2.y"
                                            {
                        (yyval.exprNode) = newexpr(boolexpr_e); 
                        (yyval.exprNode)->sym = newtemp();

                        emit(if_lesseq, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,(yyval.exprNode), 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,(yyval.exprNode), 0 ,yylineno);

                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr <= expr \n");
                    
                    }
#line 1630 "phase2.c"
    break;

  case 28: /* expr: expr OPERATOR_L expr  */
#line 254 "phase2.y"
                                           {
                         (yyval.exprNode) = newexpr(boolexpr_e); 
                        (yyval.exprNode)->sym = newtemp();

                        emit(if_less, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,(yyval.exprNode), 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,(yyval.exprNode), 0 ,yylineno);


                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr < expr \n");
                    
                    }
#line 1649 "phase2.c"
    break;

  case 29: /* expr: expr OPERATOR_GEQ expr  */
#line 268 "phase2.y"
                                            {
                        (yyval.exprNode) = newexpr(boolexpr_e); 
                        (yyval.exprNode)->sym = newtemp();

                        emit(if_greatereq, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,(yyval.exprNode), 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,(yyval.exprNode), 0 ,yylineno);

                        
                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr >= expr \n");
                    
                    }
#line 1668 "phase2.c"
    break;

  case 30: /* expr: expr OPERATOR_G expr  */
#line 282 "phase2.y"
                                          {
                         (yyval.exprNode) = newexpr(boolexpr_e); 
                        (yyval.exprNode)->sym = newtemp();

                        emit(if_greater, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,(yyval.exprNode), 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,(yyval.exprNode), 0 ,yylineno);

                        
                        synartishGiaFunction22((yyvsp[-2].exprNode));synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("expr: expr > expr \n");
                    
                    }
#line 1687 "phase2.c"
    break;

  case 31: /* expr: expr OPERATOR_EQ expr  */
#line 296 "phase2.y"
                                           {
                         (yyval.exprNode) = newexpr(boolexpr_e); 
                        (yyval.exprNode)->sym = newtemp();

                        emit(if_eq, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,(yyval.exprNode), 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,(yyval.exprNode), 0 ,yylineno);


                        //synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr = expr \n");
                    
                    }
#line 1706 "phase2.c"
    break;

  case 32: /* expr: expr OPERATOR_NEQ expr  */
#line 310 "phase2.y"
                                            {
                         (yyval.exprNode) = newexpr(boolexpr_e); 
                        (yyval.exprNode)->sym = newtemp();

                        emit(if_noteq, (yyvsp[-2].exprNode), (yyvsp[0].exprNode), 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,(yyval.exprNode), 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,(yyval.exprNode), 0 ,yylineno);

 
                        //synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr != expr \n");
                    
                    }
#line 1725 "phase2.c"
    break;

  case 33: /* expr: expr OR expr  */
#line 324 "phase2.y"
                                  {
                        //
                        (yyval.exprNode) = newexpr(boolexpr_e); 
                        (yyval.exprNode)->sym = newtemp(); 
                        emit(or, (yyvsp[-2].exprNode) , (yyvsp[0].exprNode), (yyval.exprNode), 0 ,yylineno); 
                        //

                        //synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr or expr \n");
                    
                    }
#line 1741 "phase2.c"
    break;

  case 34: /* expr: expr AND expr  */
#line 335 "phase2.y"
                                   {
                        //
                        (yyval.exprNode) = newexpr(boolexpr_e); 
                        (yyval.exprNode)->sym = newtemp(); 
                        emit(and, (yyvsp[-2].exprNode) , (yyvsp[0].exprNode), (yyval.exprNode), 0 ,yylineno); 
                        //

                        //synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr and expr \n");
                    
                    }
#line 1757 "phase2.c"
    break;

  case 35: /* expr: term  */
#line 346 "phase2.y"
                          {(yyval.exprNode)=(yyvsp[0].exprNode); printf("expr: term \n");}
#line 1763 "phase2.c"
    break;

  case 36: /* term: PUNCTUATION_O_P expr PUNCTUATION_C_P  */
#line 351 "phase2.y"
                                                         {(yyval.exprNode)=(yyvsp[-1].exprNode);printf("term:( expr )\n");}
#line 1769 "phase2.c"
    break;

  case 37: /* term: OPERATOR_S expr  */
#line 352 "phase2.y"
                                                         {
                        check_arith((yyvsp[0].exprNode), "unary minus");
                        (yyval.exprNode) = newexpr(arithexpr_e);
                        (yyval.exprNode)->sym = newtemp();
                        emit(uminus,(yyvsp[0].exprNode), NULL, (yyval.exprNode),0, yylineno);
                        synartishGiaFunction22((yyvsp[0].exprNode));
                        printf("term: - expr\n");
                    }
#line 1782 "phase2.c"
    break;

  case 38: /* term: NOT expr  */
#line 360 "phase2.y"
                              {
                        (yyval.exprNode) = newexpr(boolexpr_e);
                        (yyval.exprNode)->sym = newtemp();
                        emit(not,(yyvsp[0].exprNode), NULL, (yyval.exprNode),0 , yylineno);
                        printf("term:NOT expr\n");
                    }
#line 1793 "phase2.c"
    break;

  case 39: /* term: OPERATOR_PP lvalue  */
#line 366 "phase2.y"
                                        {
                        check_arith((yyvsp[0].exprNode), "++lvalue");
                        if ((yyvsp[0].exprNode)->type == tableitem_e) {
                            (yyval.exprNode) = emit_iftableitem((yyvsp[0].exprNode));
                            emit(add, (yyval.exprNode), newexpr_constnum(1), (yyval.exprNode), 0 ,yylineno);
                            emit(tablesetelem, (yyvsp[0].exprNode), (yyvsp[0].exprNode)->index, (yyval.exprNode),0,yylineno);
                        }
                        else {
                            emit(add, (yyvsp[0].exprNode), newexpr_constnum(1), (yyvsp[0].exprNode),0,yylineno);
                            (yyval.exprNode) = newexpr(arithexpr_e);
                            (yyval.exprNode)->sym = newtemp();
                            emit(assign, (yyvsp[0].exprNode), NULL, (yyval.exprNode),0,yylineno);
                        }
                        synartishGiaFunction22((yyvsp[0].exprNode)); 
                        printf("term: ++ lvalue\n");
                    }
#line 1814 "phase2.c"
    break;

  case 40: /* term: lvalue OPERATOR_PP  */
#line 382 "phase2.y"
                                        {      
                                check_arith((yyvsp[-1].exprNode), "lvalue++");
                                (yyval.exprNode) = newexpr(var_e);
                                (yyval.exprNode)->sym = newtemp();
                                if ((yyvsp[-1].exprNode)->type == tableitem_e) {
                                    expr* val = emit_iftableitem((yyvsp[-1].exprNode));
                                    emit(assign, val, NULL, (yyval.exprNode), 0 ,yylineno);
                                    emit(add, val, newexpr_constnum(1), val, 0 ,yylineno);
                                    emit(tablesetelem, (yyvsp[-1].exprNode),  (yyvsp[-1].exprNode)->index, val, 0 ,yylineno);
                                }
                                else {
                                    emit(assign, (yyvsp[-1].exprNode), NULL, (yyval.exprNode), 0 ,yylineno);
                                    emit(add, (yyvsp[-1].exprNode), newexpr_constnum(1), (yyvsp[-1].exprNode), 0 ,yylineno);
                                }
                                synartishGiaFunction22((yyvsp[-1].exprNode));
                                printf("term: lvalue ++\n");
                    }
#line 1836 "phase2.c"
    break;

  case 41: /* term: OPERATOR_SS lvalue  */
#line 399 "phase2.y"
                                        {
                        check_arith((yyvsp[0].exprNode), "--lvalue");
                        if ((yyvsp[0].exprNode)->type == tableitem_e) {
                            (yyval.exprNode) = emit_iftableitem((yyvsp[0].exprNode));
                            emit(sub, (yyval.exprNode), newexpr_constnum(1), (yyval.exprNode), 0 ,yylineno);
                            emit(tablesetelem, (yyvsp[0].exprNode), (yyvsp[0].exprNode)->index, (yyval.exprNode),0,yylineno);
                        }
                        else {
                            emit(sub, (yyvsp[0].exprNode), newexpr_constnum(1), (yyvsp[0].exprNode),0,yylineno);
                            (yyval.exprNode) = newexpr(arithexpr_e);
                            (yyval.exprNode)->sym = newtemp();
                            emit(assign, (yyvsp[0].exprNode), NULL, (yyval.exprNode),0,yylineno);
                        }
                        synartishGiaFunction22((yyvsp[0].exprNode)); 
                        printf("term: --lvalue\n");



                        }
#line 1860 "phase2.c"
    break;

  case 42: /* term: lvalue OPERATOR_SS  */
#line 418 "phase2.y"
                                        {
                                check_arith((yyvsp[-1].exprNode), "lvalue--");
                                (yyval.exprNode) = newexpr(var_e);
                                (yyval.exprNode)->sym = newtemp();
                                if ((yyvsp[-1].exprNode)->type == tableitem_e) {
                                    expr* val = emit_iftableitem((yyvsp[-1].exprNode));
                                    emit(assign, val, NULL, (yyval.exprNode), 0 ,yylineno);
                                    emit(sub, val, newexpr_constnum(1), val, 0 ,yylineno);
                                    emit(tablesetelem, (yyvsp[-1].exprNode),  (yyvsp[-1].exprNode)->index, val, 0 ,yylineno);
                                }
                                else {
                                    emit(assign, (yyvsp[-1].exprNode), NULL, (yyval.exprNode), 0 ,yylineno);
                                    emit(sub, (yyvsp[-1].exprNode), newexpr_constnum(1), (yyvsp[-1].exprNode), 0 ,yylineno);
                                }
                            synartishGiaFunction22((yyvsp[-1].exprNode)); 
                            printf("term: lvalue --\n");
                            
                        }
#line 1883 "phase2.c"
    break;

  case 43: /* term: primary  */
#line 436 "phase2.y"
                             {(yyval.exprNode)=(yyvsp[0].exprNode);printf("term:primary\n");}
#line 1889 "phase2.c"
    break;

  case 44: /* assignexpr: lvalue OPERATOR_AS expr  */
#line 440 "phase2.y"
                                     {
            synartishGiaFunction22((yyvsp[-2].exprNode)); printf("assignexpr:lvalue = expr\n");
            if ((yyvsp[-2].exprNode)->type == tableitem_e) {
                emit( 
                        tablesetelem,
                        (yyvsp[-2].exprNode),
                        (yyvsp[-2].exprNode)->index,
                        (yyvsp[0].exprNode), // Use result operand for the assigned value
                        0,
                        yylineno);
                
                (yyval.exprNode) = emit_iftableitem((yyvsp[-2].exprNode)); // Will always emit
                (yyval.exprNode)->type = assignexpr_e;
            }
            else {
                    emit( 
                            assign,
                            (yyvsp[0].exprNode),
                            NULL,
                            (yyvsp[-2].exprNode),
                            0,
                            yylineno
                    );
                    (yyval.exprNode) = newexpr(assignexpr_e);
                    (yyval.exprNode)->sym = newtemp();
                    emit(assign, (yyvsp[-2].exprNode), NULL, (yyval.exprNode),0,yylineno);
            }
}
#line 1922 "phase2.c"
    break;

  case 45: /* primary: lvalue  */
#line 469 "phase2.y"
                           {
    
    
    
                    printf("primary:lvalue\n");(yyval.exprNode)=emit_iftableitem((yyvsp[0].exprNode));}
#line 1932 "phase2.c"
    break;

  case 46: /* primary: call  */
#line 474 "phase2.y"
                          {printf("primary:call\n");(yyval.exprNode)=(yyvsp[0].exprNode);}
#line 1938 "phase2.c"
    break;

  case 47: /* primary: objectdef  */
#line 475 "phase2.y"
                               {printf("primary:objectdef\n");(yyval.exprNode)=(yyvsp[0].exprNode);}
#line 1944 "phase2.c"
    break;

  case 48: /* primary: PUNCTUATION_O_P funcdef PUNCTUATION_C_P  */
#line 477 "phase2.y"
                    {
                        (yyval.exprNode)= newexpr(programfunc_e);
                        (yyval.exprNode)->sym=(yyvsp[-1].symNode);
                        printf("primary: (fundef)\n");
                        
                    }
#line 1955 "phase2.c"
    break;

  case 49: /* primary: const  */
#line 483 "phase2.y"
                           {printf("primary:const\n");(yyval.exprNode)=(yyvsp[0].exprNode);}
#line 1961 "phase2.c"
    break;

  case 50: /* lvalue: ID  */
#line 489 "phase2.y"
                       {printf("lvalue:ID\n");
                  
                
                    if (simplevar(&SyMTABLE, yytext,totalscope)==0){
                        enum SymbolType type;

                        if(totalscope==0){
                            type=__global;
                        }else{
                            type=__local;
                        }

                        currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno, totalscope, type);
                        currentSymbol->space = currscopespace();
                        currentSymbol->offset = currscopeoffset();
                        inccurrscopeoffset();
                        (yyval.exprNode) = lvalue_expr(currentSymbol);
                    }else{
                        /* anaferomaste edw */
                    /*    if(findscopefound(&SyMTABLE, yytext,totalscope)!=0){
                            yyerror("doesnt have access");
                        }*/
                    
                        (yyval.exprNode)=lvalue_expr(currentSymbol);
              
                    }

                    
                    }
#line 1995 "phase2.c"
    break;

  case 51: /* $@1: %empty  */
#line 518 "phase2.y"
                              {printf("lvalue:LOCAL ID\n");}
#line 2001 "phase2.c"
    break;

  case 52: /* lvalue: LOCAL ID $@1  */
#line 521 "phase2.y"
                    {
                        
                        int apotelesma = SymTableLookup(&SyMTABLE,yytext,totalscope);
                        
                        /* elegxos kai raise error gia to collision me lib func */
                        //collision elegxos me lib function 
                        int isLibFunction=SymTable_isLibFunction(&SyMTABLE,yytext);
                        if(isLibFunction) {
                            if(totalscope!=0){
                                fprintf(stderr,"\t\t\n\nError:Symbol'%s'conflicts with a library function.\n\n", yytext);
                                yyerror("Error: Symbol conflicts with a library function.");
                            }
                            (yyval.exprNode)=NULL;
                        }else{


                            if(apotelesma==0){
                                enum SymbolType type;

                                if(totalscope==0){
                                    type=__global;
                                }else{
                                    type=__local;
                                }

                                currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno, totalscope, type);
                                currentSymbol->space = currscopespace();
                                currentSymbol->offset = currscopeoffset();
                                inccurrscopeoffset();
                                (yyval.exprNode)=lvalue_expr(currentSymbol);
                        
                            }else{
                                (yyval.exprNode)=lvalue_expr(currentSymbol);

                                /* anaferomaste ekei */
                            }
                    
                        }
                    
                    
                    
                    }
#line 2048 "phase2.c"
    break;

  case 53: /* lvalue: PUNCTUATION_D_C ID  */
#line 563 "phase2.y"
                                        {printf("lvalue: :ID\n");
                    
                     

                        if (globalvar(&SyMTABLE ,yytext)==0){
                                printf("ERROR:no %s\n",yytext);
                                yyerror("ERROR: global var");
                                (yyval.exprNode)=NULL;  
                        }else{
                            /* anaferomaste edw */
                            
                            (yyval.exprNode)=lvalue_expr(currentSymbol);

                        }

                              


                    
                    }
#line 2073 "phase2.c"
    break;

  case 54: /* lvalue: member  */
#line 583 "phase2.y"
                            {printf("lvalue:member\n"); (yyval.exprNode)=(yyvsp[0].exprNode);}
#line 2079 "phase2.c"
    break;

  case 55: /* member: lvalue PUNCTUATION_D ID  */
#line 586 "phase2.y"
                                            {
    
                        (yyval.exprNode) = member_item((yyvsp[-2].exprNode), (yyvsp[0].stringValue));
                        
                        printf("member:lvalue.ID\n");
                    }
#line 2090 "phase2.c"
    break;

  case 56: /* member: lvalue PUNCTUATION_O_SB expr PUNCTUATION_C_SB  */
#line 592 "phase2.y"
                                                                   {
                        
                        (yyvsp[-3].exprNode)= emit_iftableitem((yyvsp[-3].exprNode));
                        (yyval.exprNode)= newexpr(tableitem_e);
                        (yyval.exprNode)->sym=(yyvsp[-3].exprNode)->sym;
                        (yyval.exprNode)->index= (yyvsp[-1].exprNode);
                        
                        printf("member:lvalue [expr]\n");
                        
                        
                    }
#line 2106 "phase2.c"
    break;

  case 57: /* member: call PUNCTUATION_D ID  */
#line 603 "phase2.y"
                                           {printf("member:call .ID\n");}
#line 2112 "phase2.c"
    break;

  case 58: /* member: call PUNCTUATION_O_SB expr PUNCTUATION_C_SB  */
#line 604 "phase2.y"
                                                                 {printf("member:call [expr]\n");}
#line 2118 "phase2.c"
    break;

  case 59: /* call: call PUNCTUATION_O_P elist PUNCTUATION_C_P  */
#line 608 "phase2.y"
                    {
                        (yyval.exprNode)=make_call((yyvsp[-3].exprNode),(yyvsp[-1].exprNode));
                        printf("call:call(elist)\n");
                    }
#line 2127 "phase2.c"
    break;

  case 60: /* call: PUNCTUATION_O_P funcdef PUNCTUATION_C_P PUNCTUATION_O_P elist PUNCTUATION_C_P  */
#line 613 "phase2.y"
                {
                    expr* func=newexpr(programfunc_e);
                    func->sym= (yyvsp[-4].symNode);
                    (yyval.exprNode)=make_call(func,(yyvsp[-1].exprNode));
                }
#line 2137 "phase2.c"
    break;

  case 61: /* call: lvalue callsuffix  */
#line 618 "phase2.y"
                                  {
                    (yyvsp[-1].exprNode)=emit_iftableitem((yyvsp[-1].exprNode));
                    if ((yyvsp[0].callNode)->method){
                        //get_last($2->elist)->next=$1 ;
                        (yyvsp[-1].exprNode)->next = get_first((yyvsp[0].callNode)->elist);
                        (yyvsp[0].callNode)->elist=(yyvsp[-1].exprNode);
                        (yyvsp[-1].exprNode)=emit_iftableitem(member_item((yyvsp[-1].exprNode),(yyvsp[0].callNode)->name));
                    }
                    (yyval.exprNode)=make_call((yyvsp[-1].exprNode),(yyvsp[0].callNode)->elist);
                    printf("call: lvalue callsuffixf\n");
                }
#line 2153 "phase2.c"
    break;

  case 62: /* callsuffix: normcall  */
#line 631 "phase2.y"
                       { (yyval.callNode) = (yyvsp[0].callNode);printf("callsuffix: normcall\n");}
#line 2159 "phase2.c"
    break;

  case 63: /* callsuffix: methodcall  */
#line 632 "phase2.y"
                          { (yyval.callNode)=(yyvsp[0].callNode);printf("callsuffix: methodcall\n");}
#line 2165 "phase2.c"
    break;

  case 64: /* normcall: PUNCTUATION_O_P elist PUNCTUATION_C_P  */
#line 635 "phase2.y"
                                                     {
                    (yyval.callNode)=malloc(sizeof(struct call));
                    (yyval.callNode)=(yyval.callNode);

                    (yyval.callNode)->elist=(yyvsp[-1].exprNode);
                    (yyval.callNode)->method=0;
                    (yyval.callNode)->name=NULL;
                    printf("normcall:(elist)\n");
                }
#line 2179 "phase2.c"
    break;

  case 65: /* methodcall: PUNCTUATION_D_D ID PUNCTUATION_O_P elist PUNCTUATION_C_P  */
#line 646 "phase2.y"
                                                                         {
                    (yyval.callNode)=malloc(sizeof(struct call));
                    (yyval.callNode)=(yyval.callNode);


                        (yyval.callNode)->elist=(yyvsp[-1].exprNode);
                        (yyval.callNode)->method=1;
                        (yyval.callNode)->name=strdup((yyvsp[-3].stringValue));
                        printf("methodcall:.. ID (elist)\n");
                    }
#line 2194 "phase2.c"
    break;

  case 66: /* elist: expr commaexpr  */
#line 658 "phase2.y"
                                   {
                        (yyval.exprNode)=(yyvsp[-1].exprNode);
                        (yyvsp[-1].exprNode)->next=(yyvsp[0].exprNode);            
                        printf("elist:expr commaexpr\n");}
#line 2203 "phase2.c"
    break;

  case 67: /* elist: %empty  */
#line 662 "phase2.y"
                      {
                        printf("<empty>\n");
                        (yyval.exprNode)=NULL;
                    }
#line 2212 "phase2.c"
    break;

  case 68: /* commaexpr: commaexpr PUNCTUATION_CM expr  */
#line 669 "phase2.y"
                                                  {
                         
                        printf("commaexpr:commaexpr,expr \n");
                        
                        expr* e=(yyval.exprNode);

                        if (e!=NULL){
                            while(e->next!=NULL){
                                e=e->next;
                            } 
                            e->next=(yyvsp[0].exprNode);
                            (yyvsp[0].exprNode)->next=NULL;

                           
                        }else{
                            (yyvsp[0].exprNode)->next=NULL;
                            (yyval.exprNode)=(yyvsp[0].exprNode);     

                        }   
                    }
#line 2237 "phase2.c"
    break;

  case 69: /* commaexpr: %empty  */
#line 689 "phase2.y"
                      {(yyval.exprNode)=NULL;printf("commaexpr: <empty>\n");}
#line 2243 "phase2.c"
    break;

  case 70: /* objectdef: PUNCTUATION_O_SB elist PUNCTUATION_C_SB  */
#line 692 "phase2.y"
                                                             {
                        expr* t = newexpr(newtable_e);
                        t->sym = newtemp();
                        emit(tablecreate, t, NULL, NULL,0,yylineno);
                        for (int i = 0; (yyvsp[-1].exprNode); (yyvsp[-1].exprNode) = (yyvsp[-1].exprNode)->next)
                            emit(tablesetelem, t, newexpr_constnum(i++), (yyvsp[-1].exprNode),0,yylineno);
                        (yyval.exprNode) = t;
                        printf("objectdef: [elist]\n");
                        
                    }
#line 2258 "phase2.c"
    break;

  case 71: /* objectdef: PUNCTUATION_O_SB indexed PUNCTUATION_C_SB  */
#line 702 "phase2.y"
                                                               {
                        expr* t = newexpr(newtable_e);
                        t->sym = newtemp();
                        emit(tablecreate, t,  0, 0, 0, yylineno);
                        int i;
                        for (i = 0; (yyvsp[-1].indexNode); (yyvsp[-1].indexNode) = (yyvsp[-1].indexNode)->next){
                            emit(tablesetelem,  t, (yyvsp[-1].indexNode)->exprecion1, (yyvsp[-1].indexNode)->exprecion2,0, yylineno);
                        
                        }

                        (yyval.exprNode) = t;
                        printf("objectdef:[indexed]\n");

                    }
#line 2277 "phase2.c"
    break;

  case 72: /* indexed: indexedelem commaindex  */
#line 719 "phase2.y"
                                            {
                        indexList* l=(yyvsp[-1].indexNode);
                        (yyval.indexNode) = l;
                        (yyval.indexNode)->next=(yyvsp[0].indexNode);
                        printf("indexed:indexedelem commaindex\n");
                    }
#line 2288 "phase2.c"
    break;

  case 73: /* commaindex: commaindex PUNCTUATION_CM indexedelem  */
#line 727 "phase2.y"
                                                          {//san oura
                        printf("commaindex:commaindex , indexedelem\n");
                        (yyval.indexNode)=insert_indexlist((yyvsp[0].indexNode),(yyval.indexNode));
                    }
#line 2297 "phase2.c"
    break;

  case 74: /* commaindex: %empty  */
#line 731 "phase2.y"
                      { (yyval.indexNode)=NULL;
                        printf("3 commaindex:<empty>\n");
                        }
#line 2305 "phase2.c"
    break;

  case 75: /* indexedelem: PUNCTUATION_O_CB expr PUNCTUATION_C expr PUNCTUATION_C_CB  */
#line 736 "phase2.y"
                                                                              {
                        indexList* l=createNode((yyvsp[-3].exprNode),(yyvsp[-1].exprNode));
                        (yyval.indexNode) = l;
                        /*
                        indexList* mainList=NULL;
                        mainList=insert_indexlist(l,mainList);
                        */
                        
                        
                        printf("indexedelem:{expr:expr}\n");
                    }
#line 2321 "phase2.c"
    break;

  case 76: /* $@2: %empty  */
#line 749 "phase2.y"
                                     {totalscope++; printf("\t SCOPE %d \n",totalscope);}
#line 2327 "phase2.c"
    break;

  case 77: /* $@3: %empty  */
#line 750 "phase2.y"
                    { 
                        Hide(&SyMTABLE,totalscope); 
                        totalscope--; 
                        printf("\t SCOPE %d \n",totalscope);
                        
                    }
#line 2338 "phase2.c"
    break;

  case 78: /* block: PUNCTUATION_O_CB $@2 statement $@3 PUNCTUATION_C_CB  */
#line 755 "phase2.y"
                                       {printf("block:{stmt}\n");   (yyval.stmtNode)=(yyvsp[-2].stmtNode); }
#line 2344 "phase2.c"
    break;

  case 79: /* block: PUNCTUATION_O_CB PUNCTUATION_C_CB  */
#line 756 "phase2.y"
                                                        {
                        (yyval.stmtNode)=NULL;
                        (yyval.stmtNode)=make_stmt((yyval.stmtNode));
                        printf("block:{<empty>}\n");}
#line 2353 "phase2.c"
    break;

  case 80: /* funcname: ID  */
#line 764 "phase2.y"
                      {
                        int apotelesma = SymTableLookup(&SyMTABLE,yytext,totalscope);
                        if(apotelesma==0){

                                currentSymbol=NULL;
                                //collision elegxos me lib function 
                                int isLibFunction=SymTable_isLibFunction(&SyMTABLE,yytext);
                                if(isLibFunction) 
                                 {
                                    yyerror("Error: Symbol conflicts with a library function.");
                                 }else{
                                //No collision no same name function, no  metavliti DO put
                                    currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno, totalscope, __userfunc);
                                 }
                            }else{
                                yyerror("Εrror: Function name already exists.");
                            }
                        (yyval.stringValue)=(yyvsp[0].stringValue);

                    }
#line 2378 "phase2.c"
    break;

  case 81: /* funcname: %empty  */
#line 784 "phase2.y"
                      {
                        char str[10];
                            snprintf(str, sizeof(str), "$%d", funNum);//metatrepei to funNum se string kai to vazei mesa sto "$+funNum", tou bazoume mexri posous xaraktires na grapsei max
                            funNum++;
                            currentSymbol=SymTable_put(&SyMTABLE,str,yylineno,totalscope, __userfunc);
                            (yyval.stringValue)=strdup(str);
                    }
#line 2390 "phase2.c"
    break;

  case 82: /* funcprefix: FUNCTION funcname  */
#line 793 "phase2.y"
                                       {
                        
                        (yyval.symNode)=currentSymbol;
                        //////////////////////////////////////////
                        emit(jump,NULL, NULL, 0,0,yylineno);
                        (yyval.symNode)->iaddress = nextquadlabel();
                        /////////
                        emit(funcstart, lvalue_expr((yyval.symNode)),NULL,NULL,0,yylineno);
                        push_scopeoffstack();
                        enterscopespace();
                        resetformalargsoffset();                    
                    }
#line 2407 "phase2.c"
    break;

  case 83: /* $@4: %empty  */
#line 807 "phase2.y"
                                   {totalscope++;}
#line 2413 "phase2.c"
    break;

  case 84: /* $@5: %empty  */
#line 807 "phase2.y"
                                                          {totalscope--;}
#line 2419 "phase2.c"
    break;

  case 85: /* funcargs: PUNCTUATION_O_P $@4 idlist $@5 PUNCTUATION_C_P  */
#line 808 "phase2.y"
                    { 
                        enterscopespace();   
                        resetfunctionlocalsoffset();
                    }
#line 2428 "phase2.c"
    break;

  case 86: /* funcbody: funcblockstart block funcblockend  */
#line 814 "phase2.y"
                    { 
                        (yyval.intValue) = currscopeoffset(); 
                        exitscopespace();  
                    }
#line 2437 "phase2.c"
    break;

  case 87: /* funcdef: funcprefix funcargs funcbody  */
#line 822 "phase2.y"
                    {
                        exitscopespace(); 
                        (yyvsp[-2].symNode)->totalLocals = (yyvsp[0].intValue);  
                        int offset  = pop();  
                        restorecurrscopeoffset(offset);  
                        (yyval.symNode) = (yyvsp[-2].symNode);   
                        ///////////////////////////////////////////////////////////
                        patchlabel((yyvsp[-2].symNode)->iaddress-1, nextquadlabel()+1);
                        ///////////////
                        emit(funcend, lvalue_expr((yyvsp[-2].symNode)), NULL, NULL,0,yylineno);
                        
                    }
#line 2454 "phase2.c"
    break;

  case 88: /* const: INTEGER  */
#line 837 "phase2.y"
                             {printf("const: INTEGER");
                        (yyval.exprNode) = newexpr(constnum_e);
                        (yyval.exprNode)->numConst= (yyvsp[0].intValue);
                    }
#line 2463 "phase2.c"
    break;

  case 89: /* const: STRING  */
#line 841 "phase2.y"
                              {printf("const: STRING");
                            (yyval.exprNode) = newexpr(conststring_e);
                            (yyval.exprNode)->strConst = (yyvsp[0].stringValue);
                    }
#line 2472 "phase2.c"
    break;

  case 90: /* const: NIL  */
#line 845 "phase2.y"
                           {printf("const: NIL");
                        (yyval.exprNode) = newexpr(nil_e);
                    }
#line 2480 "phase2.c"
    break;

  case 91: /* const: TRUE  */
#line 848 "phase2.y"
                            {printf("const: TRUE");
                        (yyval.exprNode) = newexpr(constbool_e);
                        (yyval.exprNode)->boolConst=1;
                    }
#line 2489 "phase2.c"
    break;

  case 92: /* const: FALSE  */
#line 852 "phase2.y"
                             {printf("const: FALSE");
                        (yyval.exprNode) = newexpr(constbool_e);
                        (yyval.exprNode)->boolConst=0;
                    }
#line 2498 "phase2.c"
    break;

  case 93: /* const: REAL  */
#line 856 "phase2.y"
                           {printf("const: REAL");
                        (yyval.exprNode) = newexpr(constnum_e);
                        (yyval.exprNode)->numConst= (yyvsp[0].realValue);
                    }
#line 2507 "phase2.c"
    break;

  case 94: /* $@6: %empty  */
#line 863 "phase2.y"
                       {
                                     int result=formal_arguments(&SyMTABLE, yytext, totalscope) ;
                                        printf("\t SCOPE: FUN %d \n",totalscope);
                                        if (result ==1 ){
                                            yyerror("Error: Param name exists.");
                                           
                                        }else{
                                            if (SymTable_isLibFunction(&SyMTABLE, yytext)){
                                                yyerror("Error: Symbol conflicts with a library function.");
                                            }else{
                                                currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno,totalscope,__formal );
                                                currentSymbol->space = currscopespace();
                                                currentSymbol->offset = currscopeoffset();
                                                inccurrscopeoffset();
                                
                                            }

                                        }
                                        }
#line 2531 "phase2.c"
    break;

  case 95: /* idlist: ID $@6 commaidlist  */
#line 881 "phase2.y"
                                                     {printf("idlist:ID commaidlist\n");}
#line 2537 "phase2.c"
    break;

  case 96: /* idlist: %empty  */
#line 882 "phase2.y"
                      {printf("idlist:<empty>\n");}
#line 2543 "phase2.c"
    break;

  case 97: /* commaidlist: commaidlist PUNCTUATION_CM ID  */
#line 885 "phase2.y"
                                                  {
                    
                                     int result=formal_arguments(&SyMTABLE, yytext, totalscope) ;
                                        printf("\t SCOPE: FUN %d \n",totalscope);
                                        if (result ==1 ){
                                            yyerror("Error: Param name exists.");
                                           
                                        }else{
                                            if (SymTable_isLibFunction(&SyMTABLE, yytext)){
                                                yyerror("Error: Symbol conflicts with a library function.");
                                            }else{
                                                currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno,totalscope,__formal );
                                                currentSymbol->space = currscopespace();
                                                currentSymbol->offset = currscopeoffset();
                                                inccurrscopeoffset();
                                            }

                                        }
                        printf("commaidlist: commaidlist ,ID\n");
                    }
#line 2568 "phase2.c"
    break;

  case 98: /* commaidlist: %empty  */
#line 905 "phase2.y"
                      {printf("commaidlist:<empty>\n");}
#line 2574 "phase2.c"
    break;

  case 99: /* ifprefix: IF PUNCTUATION_O_P expr PUNCTUATION_C_P  */
#line 910 "phase2.y"
                                                  {
                emit(if_eq, (yyvsp[-1].exprNode), newexpr_constbool(1), NULL, nextquadlabel() + 2, yylineno );
                (yyval.intValue) = nextquadlabel();
                emit(jump, NULL, NULL, 0,0,yylineno);
                printf("ifstmt:IF (expr) stmt\n");
            }
#line 2585 "phase2.c"
    break;

  case 100: /* elseprefix: ELSE  */
#line 917 "phase2.y"
                 {
                (yyval.intValue) = nextquadlabel();
                emit(jump, NULL, NULL, 0, 0,yylineno);
                printf("ifstmt: IF (expr) stmt  ELSE stmt \n");
            }
#line 2595 "phase2.c"
    break;

  case 101: /* ifstmt: ifprefix stmt  */
#line 924 "phase2.y"
                         {
                (yyval.stmtNode)=(yyvsp[0].stmtNode);
                patchlabel((yyvsp[-1].intValue), nextquadlabel());
            }
#line 2604 "phase2.c"
    break;

  case 102: /* ifstmt: ifprefix stmt elseprefix stmt  */
#line 928 "phase2.y"
                                          {
                patchlabel((yyvsp[-3].intValue), (yyvsp[-1].intValue) + 1);
                patchlabel((yyvsp[-1].intValue), nextquadlabel());
                (yyval.stmtNode)=NULL;
                (yyval.stmtNode)=make_stmt((yyval.stmtNode));
                        
                (yyval.stmtNode)->breakList = mergelist((yyvsp[-2].stmtNode)->breakList, (yyvsp[0].stmtNode)->breakList);
                (yyval.stmtNode)->contList = mergelist((yyvsp[-2].stmtNode)->contList, (yyvsp[0].stmtNode)->contList);

            }
#line 2619 "phase2.c"
    break;

  case 103: /* whilestart: WHILE  */
#line 941 "phase2.y"
                {
                    (yyval.intValue) = nextquadlabel();
                }
#line 2627 "phase2.c"
    break;

  case 104: /* whilecond: PUNCTUATION_O_P expr PUNCTUATION_C_P  */
#line 947 "phase2.y"
                    {
                        emit(if_eq, (yyvsp[-1].exprNode), newexpr_constbool(1), NULL, nextquadlabel() + 2,yylineno);
                        (yyval.intValue) = nextquadlabel();
                        emit(jump, NULL, NULL, 0,0,yylineno);
                    }
#line 2637 "phase2.c"
    break;

  case 105: /* whilestmt: whilestart whilecond loopstmt  */
#line 955 "phase2.y"
                    {
                        emit(jump, NULL, NULL, 0, (yyvsp[-2].intValue),yylineno);
                        patchlabel((yyvsp[-1].intValue),   nextquadlabel());
                        patchlist((yyvsp[0].stmtNode)->breakList, nextquadlabel());
                        patchlist((yyvsp[0].stmtNode)->contList,  (yyvsp[-2].intValue));
                        printf("whilestmt: WHILE (expr) stmt\n");
                        
                    }
#line 2650 "phase2.c"
    break;

  case 106: /* N3: %empty  */
#line 966 "phase2.y"
    { (yyval.intValue) = nextquadlabel(); emit(jump,NULL,NULL,0,0,yylineno); }
#line 2656 "phase2.c"
    break;

  case 107: /* N2: %empty  */
#line 967 "phase2.y"
    { (yyval.intValue) = nextquadlabel(); emit(jump,NULL,NULL,0,0,yylineno); }
#line 2662 "phase2.c"
    break;

  case 108: /* N1: %empty  */
#line 968 "phase2.y"
    { (yyval.intValue) = nextquadlabel(); emit(jump,NULL,NULL,0,0,yylineno); }
#line 2668 "phase2.c"
    break;

  case 109: /* M: %empty  */
#line 969 "phase2.y"
    { (yyval.intValue) = nextquadlabel();  }
#line 2674 "phase2.c"
    break;

  case 110: /* forprefix: FOR PUNCTUATION_O_P elist PUNCTUATION_S M expr PUNCTUATION_S  */
#line 972 "phase2.y"
                {
                    (yyval.forNode)=(forprefix*)malloc(sizeof(forprefix));
                    struct forprefix* temp = (yyval.forNode);
                    temp->test    = (yyvsp[-2].intValue);
                    temp->enter = nextquadlabel();
                    emit(if_eq, (yyvsp[-1].exprNode), newexpr_constbool(1), 0,0,yylineno);
                }
#line 2686 "phase2.c"
    break;

  case 111: /* forstmt: forprefix N1 elist PUNCTUATION_C_P N2 loopstmt N3  */
#line 981 "phase2.y"
            {
                patchlabel((yyvsp[-6].forNode)->enter, (yyvsp[-2].intValue)+1);  
                patchlabel((yyvsp[-5].intValue), nextquadlabel());   

                patchlabel((yyvsp[-2].intValue), (yyvsp[-6].forNode)->test); 
                patchlabel((yyvsp[0].intValue), (yyvsp[-5].intValue)+1); // closure jump
                patchlist((yyvsp[-1].stmtNode)->breakList, nextquadlabel());
                patchlist((yyvsp[-1].stmtNode)->contList, (yyvsp[-5].intValue)+1); 
                printf("forstmt: FOR( elist; expr; elist) stmt\n");
            }
#line 2701 "phase2.c"
    break;

  case 112: /* returnstmt: RETURN PUNCTUATION_S  */
#line 997 "phase2.y"
                                     { 
                        emit(ret, NULL,0,0,0,yylineno); 
                    
                    }
#line 2710 "phase2.c"
    break;

  case 113: /* returnstmt: RETURN expr PUNCTUATION_S  */
#line 1001 "phase2.y"
                                            { 
                        emit(ret, (yyvsp[-1].exprNode),0,0,0,yylineno);
                    
                    }
#line 2719 "phase2.c"
    break;


#line 2723 "phase2.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 1019 "phase2.y"


 
int yyerror(char* yaccProvideMessage){
    fprintf(stderr, "%s: at line %d, before token: %s\n", yaccProvideMessage, yylineno, yytext);
    fprintf(stderr, "INPUT NOT VALID\n");
    exit(1);

}

void synartishGiaFunction22(struct expr *y){
    if(y==NULL)return;
    struct SymbolTableEntry *x = y->sym;
    if(x!=NULL && (x->type==3||x->type==4)){
            yyerror("ERROR , function misuse!");
    }   
}

int main(int argc, char** argv){
    
    if(argc > 1){
        if(!(yyin = fopen(argv[1],"r"))){
            fprintf(stderr,"Cannot read file: %s\n", argv[1]);
            return 1;
        }
    }else{
        yyin = stdin;
    }

    SymTable_init(&SyMTABLE);

    SymTable_put_Libfunctions(&SyMTABLE);

    yyparse();
   
    
 //   print_Sym(&SyMTABLE );
 
    print_the_quads();

    

    print_the_instructions();



    binary_file();

    return 0;

}
