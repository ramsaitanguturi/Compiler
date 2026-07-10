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
#line 1 "parser.y"

#include <stdio.h>
#include <stdlib.h>
#include "symbol.h"
#include <string.h>
#include "ast.h"

AST *root;
char current_scope_name[128] = "";
extern int yylineno;
void yyerror(const char *s);
int yylex(void);
void free_ir(void);

#line 86 "parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_NUM = 3,                        /* NUM  */
  YYSYMBOL_FLOAT_NUM = 4,                  /* FLOAT_NUM  */
  YYSYMBOL_TYPE = 5,                       /* TYPE  */
  YYSYMBOL_STRING = 6,                     /* STRING  */
  YYSYMBOL_LT = 7,                         /* LT  */
  YYSYMBOL_GT = 8,                         /* GT  */
  YYSYMBOL_LE = 9,                         /* LE  */
  YYSYMBOL_GE = 10,                        /* GE  */
  YYSYMBOL_EQ = 11,                        /* EQ  */
  YYSYMBOL_NE = 12,                        /* NE  */
  YYSYMBOL_PRINT = 13,                     /* PRINT  */
  YYSYMBOL_SCAN = 14,                      /* SCAN  */
  YYSYMBOL_IF = 15,                        /* IF  */
  YYSYMBOL_ELSE = 16,                      /* ELSE  */
  YYSYMBOL_WHILE = 17,                     /* WHILE  */
  YYSYMBOL_RETURN = 18,                    /* RETURN  */
  YYSYMBOL_PLUS = 19,                      /* PLUS  */
  YYSYMBOL_MINUS = 20,                     /* MINUS  */
  YYSYMBOL_MUL = 21,                       /* MUL  */
  YYSYMBOL_DIV = 22,                       /* DIV  */
  YYSYMBOL_REM = 23,                       /* REM  */
  YYSYMBOL_ASSIGN = 24,                    /* ASSIGN  */
  YYSYMBOL_LPAREN = 25,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 26,                    /* RPAREN  */
  YYSYMBOL_SEMICOLON = 27,                 /* SEMICOLON  */
  YYSYMBOL_LBRACE = 28,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 29,                    /* RBRACE  */
  YYSYMBOL_FUNC = 30,                      /* FUNC  */
  YYSYMBOL_COMMA = 31,                     /* COMMA  */
  YYSYMBOL_AND = 32,                       /* AND  */
  YYSYMBOL_OR = 33,                        /* OR  */
  YYSYMBOL_NOT = 34,                       /* NOT  */
  YYSYMBOL_UNARY_MINUS = 35,               /* UNARY_MINUS  */
  YYSYMBOL_ID = 36,                        /* ID  */
  YYSYMBOL_YYACCEPT = 37,                  /* $accept  */
  YYSYMBOL_program = 38,                   /* program  */
  YYSYMBOL_top_list = 39,                  /* top_list  */
  YYSYMBOL_top = 40,                       /* top  */
  YYSYMBOL_function = 41,                  /* function  */
  YYSYMBOL_42_1 = 42,                      /* $@1  */
  YYSYMBOL_stmt_list = 43,                 /* stmt_list  */
  YYSYMBOL_stmt = 44,                      /* stmt  */
  YYSYMBOL_matched_stmt = 45,              /* matched_stmt  */
  YYSYMBOL_unmatched_stmt = 46,            /* unmatched_stmt  */
  YYSYMBOL_expr = 47,                      /* expr  */
  YYSYMBOL_add_expr = 48,                  /* add_expr  */
  YYSYMBOL_term = 49,                      /* term  */
  YYSYMBOL_factor = 50,                    /* factor  */
  YYSYMBOL_param_list = 51,                /* param_list  */
  YYSYMBOL_arg_list = 52                   /* arg_list  */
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
typedef yytype_int8 yy_state_t;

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
#define YYFINAL  38
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   294

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  37
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  16
/* YYNRULES -- Number of rules.  */
#define YYNRULES  54
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  117

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   291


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
      35,    36
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    62,    62,    68,    70,    74,    75,    78,    78,    92,
      94,    99,   100,   104,   106,   113,   124,   135,   144,   146,
     151,   158,   160,   162,   167,   170,   176,   177,   178,   179,
     180,   181,   182,   183,   184,   188,   189,   190,   195,   200,
     205,   210,   218,   223,   228,   239,   243,   254,   258,   264,
     276,   288,   292,   293,   294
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
  "\"end of file\"", "error", "\"invalid token\"", "NUM", "FLOAT_NUM",
  "TYPE", "STRING", "LT", "GT", "LE", "GE", "EQ", "NE", "PRINT", "SCAN",
  "IF", "ELSE", "WHILE", "RETURN", "PLUS", "MINUS", "MUL", "DIV", "REM",
  "ASSIGN", "LPAREN", "RPAREN", "SEMICOLON", "LBRACE", "RBRACE", "FUNC",
  "COMMA", "AND", "OR", "NOT", "UNARY_MINUS", "ID", "$accept", "program",
  "top_list", "top", "function", "$@1", "stmt_list", "stmt",
  "matched_stmt", "unmatched_stmt", "expr", "add_expr", "term", "factor",
  "param_list", "arg_list", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-79)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      51,   -35,    12,   -32,    -1,     2,    25,   100,   -25,    33,
      13,    51,   -79,   -79,   -79,   -79,   -79,    -4,   -79,   -79,
      -6,    25,    25,    25,     8,   115,    58,    30,   -79,    14,
      25,    25,   146,    57,   -79,   -79,    25,    25,   -79,   -79,
      25,   -79,   -79,   -79,   154,   -79,    25,    25,    25,    25,
      25,    25,    25,   -79,    25,    25,    25,    25,    25,    25,
      25,   -79,   181,   189,   -79,   -79,   -79,    10,   216,   256,
     -23,   223,   -79,   -14,    58,    58,    58,    58,    58,    58,
     160,   262,    30,    30,   -79,   -79,   -79,   100,   116,     3,
     -79,    20,    25,   -79,   -79,   -79,    44,    24,   -79,   -79,
     -12,   -79,   256,   100,    25,    35,    31,   -79,   -79,   250,
     100,   -79,   116,    83,    60,   -79,   116
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     2,     4,     6,     5,    11,    12,     0,    42,    43,
       0,     0,     0,     0,    44,     0,    34,    37,    41,     0,
       0,     0,     0,     0,     9,     7,     0,    54,     1,     3,
       0,    15,    19,    47,     0,    48,    54,     0,     0,     0,
       0,     0,     0,    18,     0,     0,     0,     0,     0,     0,
       0,    20,     0,     0,    23,    22,    10,     0,     0,    52,
       0,     0,    45,     0,    27,    26,    29,    28,    30,    31,
      32,    33,    35,    36,    38,    39,    40,     0,     0,    51,
      14,     0,     0,    16,    46,    24,    11,     0,    21,    49,
       0,    17,    53,     0,     0,     0,     0,    13,    25,     0,
       0,    50,     0,     0,     0,     8,     0
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -79,   -79,   -79,    62,   -79,   -79,   -26,    -7,   -78,   -13,
       0,   190,    26,   -16,   -79,    43
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,    10,    11,    12,    13,    67,    33,    14,    15,    16,
      69,    26,    27,    28,   100,    70
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      34,    17,    25,    91,    29,    43,    32,    45,    92,    96,
      98,    35,    94,    38,   105,    18,    19,    92,    20,   106,
      40,    42,    44,    41,    30,   107,    66,    31,    18,    19,
      62,    63,    21,    46,   114,    89,    68,    22,   107,    99,
      71,    61,    84,    85,    86,    21,    23,   101,    24,   104,
      22,    58,    59,    60,    80,    81,     1,    36,    37,    23,
     103,    24,     1,   110,     2,     3,     4,   111,     5,     6,
       2,     3,     4,    39,     5,     6,   116,    56,    57,     7,
      95,     8,    82,    83,   113,     7,    65,     9,     1,    73,
     108,     0,   102,     9,     0,     0,     2,     3,     4,     0,
       5,     6,     0,    34,   109,     1,    66,     0,     0,     0,
       0,     7,   115,     2,     3,     4,     0,     5,     6,     9,
       0,     1,    47,    48,    49,    50,    51,    52,     7,     2,
       3,    97,     0,     5,     6,     0,     9,     0,     0,     0,
       0,     0,    53,     0,     7,     0,     0,    54,    55,     0,
       0,     0,     9,    47,    48,    49,    50,    51,    52,     0,
       0,    47,    48,    49,    50,    51,    52,    47,    48,    49,
      50,    51,    52,    64,     0,     0,     0,     0,    54,    55,
      72,     0,     0,     0,     0,     0,    54,    55,    47,    48,
      49,    50,    51,    52,     0,     0,    47,    48,    49,    50,
      51,    52,     0,     0,     0,     0,     0,    87,     0,     0,
       0,     0,     0,    54,    55,    88,     0,     0,     0,     0,
       0,    54,    55,    47,    48,    49,    50,    51,    52,     0,
      47,    48,    49,    50,    51,    52,     0,    74,    75,    76,
      77,    78,    79,    90,     0,     0,     0,     0,    54,    55,
      93,     0,     0,     0,     0,    54,    55,    47,    48,    49,
      50,    51,    52,    47,    48,    49,    50,    51,    52,    47,
      48,    49,    50,    51,    52,     0,   112,     0,     0,     0,
       0,     0,    54,    55,     0,     0,     0,     0,    54,    55,
       0,     0,     0,     0,    54
};

static const yytype_int8 yycheck[] =
{
       7,    36,     2,    26,    36,    21,     6,    23,    31,    87,
      88,    36,    26,     0,    26,     3,     4,    31,     6,    31,
      24,    27,    22,    27,    25,   103,    33,    25,     3,     4,
      30,    31,    20,    25,   112,    25,    36,    25,   116,    36,
      40,    27,    58,    59,    60,    20,    34,    27,    36,    25,
      25,    21,    22,    23,    54,    55,     5,    24,    25,    34,
      16,    36,     5,    28,    13,    14,    15,    36,    17,    18,
      13,    14,    15,    11,    17,    18,    16,    19,    20,    28,
      87,    30,    56,    57,   110,    28,    29,    36,     5,    46,
     103,    -1,    92,    36,    -1,    -1,    13,    14,    15,    -1,
      17,    18,    -1,   110,   104,     5,   113,    -1,    -1,    -1,
      -1,    28,    29,    13,    14,    15,    -1,    17,    18,    36,
      -1,     5,     7,     8,     9,    10,    11,    12,    28,    13,
      14,    15,    -1,    17,    18,    -1,    36,    -1,    -1,    -1,
      -1,    -1,    27,    -1,    28,    -1,    -1,    32,    33,    -1,
      -1,    -1,    36,     7,     8,     9,    10,    11,    12,    -1,
      -1,     7,     8,     9,    10,    11,    12,     7,     8,     9,
      10,    11,    12,    27,    -1,    -1,    -1,    -1,    32,    33,
      26,    -1,    -1,    -1,    -1,    -1,    32,    33,     7,     8,
       9,    10,    11,    12,    -1,    -1,     7,     8,     9,    10,
      11,    12,    -1,    -1,    -1,    -1,    -1,    26,    -1,    -1,
      -1,    -1,    -1,    32,    33,    26,    -1,    -1,    -1,    -1,
      -1,    32,    33,     7,     8,     9,    10,    11,    12,    -1,
       7,     8,     9,    10,    11,    12,    -1,    47,    48,    49,
      50,    51,    52,    27,    -1,    -1,    -1,    -1,    32,    33,
      27,    -1,    -1,    -1,    -1,    32,    33,     7,     8,     9,
      10,    11,    12,     7,     8,     9,    10,    11,    12,     7,
       8,     9,    10,    11,    12,    -1,    26,    -1,    -1,    -1,
      -1,    -1,    32,    33,    -1,    -1,    -1,    -1,    32,    33,
      -1,    -1,    -1,    -1,    32
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     5,    13,    14,    15,    17,    18,    28,    30,    36,
      38,    39,    40,    41,    44,    45,    46,    36,     3,     4,
       6,    20,    25,    34,    36,    47,    48,    49,    50,    36,
      25,    25,    47,    43,    44,    36,    24,    25,     0,    40,
      24,    27,    27,    50,    47,    50,    25,     7,     8,     9,
      10,    11,    12,    27,    32,    33,    19,    20,    21,    22,
      23,    27,    47,    47,    27,    29,    44,    42,    47,    47,
      52,    47,    26,    52,    48,    48,    48,    48,    48,    48,
      47,    47,    49,    49,    50,    50,    50,    26,    26,    25,
      27,    26,    31,    27,    26,    44,    45,    15,    45,    36,
      51,    27,    47,    16,    25,    26,    31,    45,    46,    47,
      28,    36,    26,    43,    45,    29,    16
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    37,    38,    39,    39,    40,    40,    42,    41,    43,
      43,    44,    44,    45,    45,    45,    45,    45,    45,    45,
      45,    45,    45,    45,    46,    46,    47,    47,    47,    47,
      47,    47,    47,    47,    47,    48,    48,    48,    49,    49,
      49,    49,    50,    50,    50,    50,    50,    50,    50,    51,
      51,    51,    52,    52,    52
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     0,     9,     1,
       2,     1,     1,     7,     4,     3,     5,     5,     3,     3,
       3,     5,     3,     3,     5,     7,     3,     3,     3,     3,
       3,     3,     3,     3,     1,     3,     3,     1,     3,     3,
       3,     1,     1,     1,     1,     3,     4,     2,     2,     1,
       3,     0,     1,     3,     0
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
  switch (yykind)
    {
    case YYSYMBOL_STRING: /* STRING  */
#line 47 "parser.y"
            { free(((*yyvaluep).str)); }
#line 969 "parser.tab.c"
        break;

    case YYSYMBOL_ID: /* ID  */
#line 47 "parser.y"
            { free(((*yyvaluep).str)); }
#line 975 "parser.tab.c"
        break;

    case YYSYMBOL_program: /* program  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 981 "parser.tab.c"
        break;

    case YYSYMBOL_top_list: /* top_list  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 987 "parser.tab.c"
        break;

    case YYSYMBOL_top: /* top  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 993 "parser.tab.c"
        break;

    case YYSYMBOL_function: /* function  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 999 "parser.tab.c"
        break;

    case YYSYMBOL_stmt_list: /* stmt_list  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1005 "parser.tab.c"
        break;

    case YYSYMBOL_stmt: /* stmt  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1011 "parser.tab.c"
        break;

    case YYSYMBOL_matched_stmt: /* matched_stmt  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1017 "parser.tab.c"
        break;

    case YYSYMBOL_unmatched_stmt: /* unmatched_stmt  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1023 "parser.tab.c"
        break;

    case YYSYMBOL_expr: /* expr  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1029 "parser.tab.c"
        break;

    case YYSYMBOL_add_expr: /* add_expr  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1035 "parser.tab.c"
        break;

    case YYSYMBOL_term: /* term  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1041 "parser.tab.c"
        break;

    case YYSYMBOL_factor: /* factor  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1047 "parser.tab.c"
        break;

    case YYSYMBOL_param_list: /* param_list  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1053 "parser.tab.c"
        break;

    case YYSYMBOL_arg_list: /* arg_list  */
#line 46 "parser.y"
            { if (((*yyvaluep).node) != root) free_ast(((*yyvaluep).node)); }
#line 1059 "parser.tab.c"
        break;

      default:
        break;
    }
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
  case 2: /* program: top_list  */
#line 63 "parser.y"
        {
            root = (yyvsp[0].node);  /*final ast stored in root(redsult of $1)*/
        }
#line 1331 "parser.tab.c"
    break;

  case 3: /* top_list: top_list top  */
#line 69 "parser.y"
        { (yyval.node) = new_node(AST_SEQ,(yyvsp[-1].node),(yyvsp[0].node)); }
#line 1337 "parser.tab.c"
    break;

  case 4: /* top_list: top  */
#line 71 "parser.y"
        { (yyval.node) = (yyvsp[0].node); }
#line 1343 "parser.tab.c"
    break;

  case 7: /* $@1: %empty  */
#line 78 "parser.y"
            {
        if(lookup_symbol((yyvsp[0].str), "") == -1)
            add_symbol((yyvsp[0].str), SYM_FUNC, "", TYPE_INT);
        strncpy(current_scope_name, (yyvsp[0].str), sizeof(current_scope_name) - 1);
        current_scope_name[sizeof(current_scope_name) - 1] = '\0';
    }
#line 1354 "parser.tab.c"
    break;

  case 8: /* function: FUNC ID $@1 LPAREN param_list RPAREN LBRACE stmt_list RBRACE  */
#line 84 "parser.y"
{
    strcpy(current_scope_name, "");
    (yyval.node) = new_func((yyvsp[-7].str), (yyvsp[-4].node), (yyvsp[-1].node));  /*$2 is name, $5 is param_list, $8 is stmt_list*/
    free((yyvsp[-7].str));
}
#line 1364 "parser.tab.c"
    break;

  case 9: /* stmt_list: stmt  */
#line 93 "parser.y"
        { (yyval.node) = (yyvsp[0].node); }
#line 1370 "parser.tab.c"
    break;

  case 10: /* stmt_list: stmt_list stmt  */
#line 95 "parser.y"
        { (yyval.node) = new_node(AST_SEQ,(yyvsp[-1].node),(yyvsp[0].node)); }
#line 1376 "parser.tab.c"
    break;

  case 13: /* matched_stmt: IF LPAREN expr RPAREN matched_stmt ELSE matched_stmt  */
#line 105 "parser.y"
        { (yyval.node) = new_if((yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].node)); }
#line 1382 "parser.tab.c"
    break;

  case 14: /* matched_stmt: ID ASSIGN expr SEMICOLON  */
#line 107 "parser.y"
        { 
        if(lookup_symbol((yyvsp[-3].str), current_scope_name) == -1)              // for semantic analysis we use lookup
            add_symbol((yyvsp[-3].str), SYM_VAR, current_scope_name, TYPE_INT);
        (yyval.node) = new_assign(new_var((yyvsp[-3].str)),(yyvsp[-1].node)); 
        free((yyvsp[-3].str));
        }
#line 1393 "parser.tab.c"
    break;

  case 15: /* matched_stmt: TYPE ID SEMICOLON  */
#line 114 "parser.y"
        {
            int idx = lookup_symbol((yyvsp[-1].str), current_scope_name);
            if (idx != -1 && strcmp(symtab[idx].scope_name, current_scope_name) == 0) {
                printf("Semantic Error: Line %d: variable %s already declared in this scope\n", yylineno, (yyvsp[-1].str));
                clean_exit(1);
            }
            add_symbol((yyvsp[-1].str), SYM_VAR, current_scope_name, (yyvsp[-2].num));
            (yyval.node) = new_decl((yyvsp[-2].num), (yyvsp[-1].str));
            free((yyvsp[-1].str));
        }
#line 1408 "parser.tab.c"
    break;

  case 16: /* matched_stmt: TYPE ID ASSIGN expr SEMICOLON  */
#line 125 "parser.y"
        {
            int idx = lookup_symbol((yyvsp[-3].str), current_scope_name);
            if (idx != -1 && strcmp(symtab[idx].scope_name, current_scope_name) == 0) {
                printf("Semantic Error: Line %d: variable %s already declared in this scope\n", yylineno, (yyvsp[-3].str));
                clean_exit(1);
            }
            add_symbol((yyvsp[-3].str), SYM_VAR, current_scope_name, (yyvsp[-4].num));
            (yyval.node) = new_node(AST_SEQ, new_decl((yyvsp[-4].num), (yyvsp[-3].str)), new_assign(new_var((yyvsp[-3].str)), (yyvsp[-1].node)));
            free((yyvsp[-3].str));
        }
#line 1423 "parser.tab.c"
    break;

  case 17: /* matched_stmt: ID LPAREN arg_list RPAREN SEMICOLON  */
#line 136 "parser.y"
        {
            if(lookup_symbol((yyvsp[-4].str), "") == -1) {
                printf("Semantic Error: Line %d: function %s not declared\n", yylineno, (yyvsp[-4].str));
                clean_exit(1);
            }
            (yyval.node) = new_call((yyvsp[-4].str), (yyvsp[-2].node));
            free((yyvsp[-4].str));
        }
#line 1436 "parser.tab.c"
    break;

  case 18: /* matched_stmt: PRINT expr SEMICOLON  */
#line 145 "parser.y"
        { (yyval.node) = new_print((yyvsp[-1].node)); }
#line 1442 "parser.tab.c"
    break;

  case 19: /* matched_stmt: PRINT STRING SEMICOLON  */
#line 147 "parser.y"
        { 
            (yyval.node) = new_print(new_string((yyvsp[-1].str))); 
            free((yyvsp[-1].str));
        }
#line 1451 "parser.tab.c"
    break;

  case 20: /* matched_stmt: SCAN ID SEMICOLON  */
#line 152 "parser.y"
    {
        if(lookup_symbol((yyvsp[-1].str), current_scope_name) == -1)
            add_symbol((yyvsp[-1].str), SYM_VAR, current_scope_name, TYPE_INT);
        (yyval.node) = new_scan(new_var((yyvsp[-1].str)));
        free((yyvsp[-1].str));
    }
#line 1462 "parser.tab.c"
    break;

  case 21: /* matched_stmt: WHILE LPAREN expr RPAREN matched_stmt  */
#line 159 "parser.y"
        { (yyval.node) = new_while((yyvsp[-2].node),(yyvsp[0].node)); }
#line 1468 "parser.tab.c"
    break;

  case 22: /* matched_stmt: LBRACE stmt_list RBRACE  */
#line 161 "parser.y"
        { (yyval.node) = (yyvsp[-1].node); }
#line 1474 "parser.tab.c"
    break;

  case 23: /* matched_stmt: RETURN expr SEMICOLON  */
#line 163 "parser.y"
        { (yyval.node) = new_return((yyvsp[-1].node)); }
#line 1480 "parser.tab.c"
    break;

  case 24: /* unmatched_stmt: IF LPAREN expr RPAREN stmt  */
#line 168 "parser.y"
        { (yyval.node) = new_if((yyvsp[-2].node),(yyvsp[0].node),NULL); }
#line 1486 "parser.tab.c"
    break;

  case 25: /* unmatched_stmt: IF LPAREN expr RPAREN matched_stmt ELSE unmatched_stmt  */
#line 171 "parser.y"
        { (yyval.node) = new_if((yyvsp[-4].node),(yyvsp[-2].node),(yyvsp[0].node)); }
#line 1492 "parser.tab.c"
    break;

  case 26: /* expr: expr GT add_expr  */
#line 176 "parser.y"
                         { (yyval.node) = new_node(AST_GT, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1498 "parser.tab.c"
    break;

  case 27: /* expr: expr LT add_expr  */
#line 177 "parser.y"
                         { (yyval.node) = new_node(AST_LT, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1504 "parser.tab.c"
    break;

  case 28: /* expr: expr GE add_expr  */
#line 178 "parser.y"
                         { (yyval.node) = new_node(AST_GE, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1510 "parser.tab.c"
    break;

  case 29: /* expr: expr LE add_expr  */
#line 179 "parser.y"
                         { (yyval.node) = new_node(AST_LE, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1516 "parser.tab.c"
    break;

  case 30: /* expr: expr EQ add_expr  */
#line 180 "parser.y"
                         { (yyval.node) = new_node(AST_EQ, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1522 "parser.tab.c"
    break;

  case 31: /* expr: expr NE add_expr  */
#line 181 "parser.y"
                         { (yyval.node) = new_node(AST_NE, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1528 "parser.tab.c"
    break;

  case 32: /* expr: expr AND expr  */
#line 182 "parser.y"
                         { (yyval.node) = new_node(AST_AND, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1534 "parser.tab.c"
    break;

  case 33: /* expr: expr OR expr  */
#line 183 "parser.y"
                         { (yyval.node) = new_node(AST_OR, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1540 "parser.tab.c"
    break;

  case 34: /* expr: add_expr  */
#line 184 "parser.y"
                         { (yyval.node) = (yyvsp[0].node); }
#line 1546 "parser.tab.c"
    break;

  case 35: /* add_expr: add_expr PLUS term  */
#line 188 "parser.y"
                           { (yyval.node) = new_node(AST_ADD, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1552 "parser.tab.c"
    break;

  case 36: /* add_expr: add_expr MINUS term  */
#line 189 "parser.y"
                           { (yyval.node) = new_node(AST_SUB, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 1558 "parser.tab.c"
    break;

  case 37: /* add_expr: term  */
#line 190 "parser.y"
                           { (yyval.node) = (yyvsp[0].node); }
#line 1564 "parser.tab.c"
    break;

  case 38: /* term: term MUL factor  */
#line 196 "parser.y"
        {
             (yyval.node) = new_node(AST_MUL, (yyvsp[-2].node), (yyvsp[0].node));
        }
#line 1572 "parser.tab.c"
    break;

  case 39: /* term: term DIV factor  */
#line 201 "parser.y"
        {
            (yyval.node) = new_node(AST_DIV, (yyvsp[-2].node), (yyvsp[0].node));
        }
#line 1580 "parser.tab.c"
    break;

  case 40: /* term: term REM factor  */
#line 206 "parser.y"
        {
	    (yyval.node) = new_node(AST_REM, (yyvsp[-2].node), (yyvsp[0].node));
	}
#line 1588 "parser.tab.c"
    break;

  case 41: /* term: factor  */
#line 211 "parser.y"
        {
            (yyval.node) = (yyvsp[0].node);
        }
#line 1596 "parser.tab.c"
    break;

  case 42: /* factor: NUM  */
#line 219 "parser.y"
        {
            (yyval.node) = new_num((yyvsp[0].num));
        }
#line 1604 "parser.tab.c"
    break;

  case 43: /* factor: FLOAT_NUM  */
#line 224 "parser.y"
        {
            (yyval.node) = new_float_num((yyvsp[0].fnum));
        }
#line 1612 "parser.tab.c"
    break;

  case 44: /* factor: ID  */
#line 229 "parser.y"
        {
             if(lookup_symbol((yyvsp[0].str), current_scope_name) == -1)   /*if non declared variables get accessed then error*/
	    {
		printf("Semantic Error: Line %d: variable %s not declared\n", yylineno, (yyvsp[0].str));
		clean_exit(1);
	    }
            (yyval.node) = new_var((yyvsp[0].str));
            free((yyvsp[0].str));
	}
#line 1626 "parser.tab.c"
    break;

  case 45: /* factor: LPAREN expr RPAREN  */
#line 240 "parser.y"
        {
            (yyval.node) = (yyvsp[-1].node);
        }
#line 1634 "parser.tab.c"
    break;

  case 46: /* factor: ID LPAREN arg_list RPAREN  */
#line 244 "parser.y"
        {
    if(lookup_symbol((yyvsp[-3].str), "") == -1) // functions are global scope ""
    {
        printf("Semantic Error: Line %d: function %s not declared\n", yylineno, (yyvsp[-3].str));
        clean_exit(1);
    }

    (yyval.node) = new_call((yyvsp[-3].str),(yyvsp[-1].node));
    free((yyvsp[-3].str));
}
#line 1649 "parser.tab.c"
    break;

  case 47: /* factor: MINUS factor  */
#line 255 "parser.y"
        {
            (yyval.node) = new_node(AST_UNARY_MINUS, (yyvsp[0].node), NULL);
        }
#line 1657 "parser.tab.c"
    break;

  case 48: /* factor: NOT factor  */
#line 259 "parser.y"
        {
            (yyval.node) = new_node(AST_NOT, (yyvsp[0].node), NULL);
        }
#line 1665 "parser.tab.c"
    break;

  case 49: /* param_list: ID  */
#line 265 "parser.y"
        { 
            int idx = lookup_symbol((yyvsp[0].str), current_scope_name);
            if (idx != -1 && strcmp(symtab[idx].scope_name, current_scope_name) == 0) {
                printf("Semantic Error: Line %d: duplicate parameter name '%s'\n", yylineno, (yyvsp[0].str));
                clean_exit(1);
            }
	    add_symbol((yyvsp[0].str), SYM_PARAM, current_scope_name, TYPE_INT);
	    (yyval.node) = new_var((yyvsp[0].str));
            free((yyvsp[0].str));
        }
#line 1680 "parser.tab.c"
    break;

  case 50: /* param_list: param_list COMMA ID  */
#line 278 "parser.y"
    {
        int idx = lookup_symbol((yyvsp[0].str), current_scope_name);
        if (idx != -1 && strcmp(symtab[idx].scope_name, current_scope_name) == 0) {
            printf("Semantic Error: Line %d: duplicate parameter name '%s'\n", yylineno, (yyvsp[0].str));
            clean_exit(1);
        }
        add_symbol((yyvsp[0].str), SYM_PARAM, current_scope_name, TYPE_INT);
        (yyval.node) = new_node(AST_SEQ,(yyvsp[-2].node),new_var((yyvsp[0].str)));
        free((yyvsp[0].str));
    }
#line 1695 "parser.tab.c"
    break;

  case 51: /* param_list: %empty  */
#line 288 "parser.y"
           { (yyval.node) = NULL; }
#line 1701 "parser.tab.c"
    break;

  case 52: /* arg_list: expr  */
#line 292 "parser.y"
                         { (yyval.node) = (yyvsp[0].node); }
#line 1707 "parser.tab.c"
    break;

  case 53: /* arg_list: arg_list COMMA expr  */
#line 293 "parser.y"
                          { (yyval.node) = new_node(AST_SEQ,(yyvsp[-2].node),(yyvsp[0].node)); }
#line 1713 "parser.tab.c"
    break;

  case 54: /* arg_list: %empty  */
#line 294 "parser.y"
          { (yyval.node) = NULL; }
#line 1719 "parser.tab.c"
    break;


#line 1723 "parser.tab.c"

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

#line 296 "parser.y"


void yyerror(const char *s) {       /*error handeling*/
    printf("Syntax error: Line %d: %s\n", yylineno, s);
}

void generate_ir(AST *node);       /*genereates intermedite representation*/
void print_ir();
void generate_c();			/*generates output.c*/
void optimize_ir(void);

DataType check_type(AST *node, const char *scope)
{
    if (node == NULL) return TYPE_INT; // default
    if (node->type == AST_NUM) return TYPE_INT;
    if (node->type == AST_FLOAT_NUM) return TYPE_FLOAT;
    if (node->type == AST_STRING) return TYPE_CHAR;
    if (node->type == AST_VAR)
    {
        int idx = lookup_symbol(node->name, scope);
        if (idx != -1) return symtab[idx].data_type;
        return TYPE_INT; // default
    }
    if (node->type == AST_CALL)
    {
        int idx = lookup_symbol(node->name, "");
        if (idx != -1) return symtab[idx].data_type;
        return TYPE_INT;
    }
    if (node->type == AST_UNARY_MINUS || node->type == AST_NOT)
    {
        return check_type(node->left, scope);
    }
    if (node->type == AST_ADD || node->type == AST_SUB || node->type == AST_MUL || node->type == AST_DIV || node->type == AST_REM)
    {
        DataType t1 = check_type(node->left, scope);
        DataType t2 = check_type(node->right, scope);
        if (t1 != t2) {
            if (t1 == TYPE_FLOAT || t2 == TYPE_FLOAT) return TYPE_FLOAT;
            if (t1 == TYPE_CHAR || t2 == TYPE_CHAR) return TYPE_INT;
        }
        return t1;
    }
    if (node->type == AST_GT || node->type == AST_LT || node->type == AST_GE || node->type == AST_LE || node->type == AST_EQ || node->type == AST_NE || node->type == AST_AND || node->type == AST_OR)
    {
        return TYPE_INT;
    }
    return TYPE_INT;
}

void check_function_call(AST *node, const char *scope)
{
    if (node->type != AST_CALL) return;
    
    int param_indices[128];
    int param_count = 0;
    for(int i = 0; i < symcount; i++)
    {
        if(strcmp(symtab[i].scope_name, node->name) == 0 && symtab[i].type == SYM_PARAM)
        {
            if (param_count < 128) {
                param_indices[param_count++] = i;
            }
        }
    }
    
    AST *arg = node->left;
    int arg_index = 0;
    while(arg)
    {
        AST *current_arg = arg;
        if(arg->type == AST_SEQ)
        {
            current_arg = arg->left;
            arg = arg->right;
        }
        else
        {
            arg = NULL;
        }
        
        if (current_arg)
        {
            DataType t_arg = check_type(current_arg, scope);
            if(arg_index < param_count)
            {
                DataType t_param = symtab[param_indices[arg_index]].data_type;
                if(t_arg != t_param)
                {
                    printf("Semantic Warning: Line %d: Type mismatch in call to function '%s' at argument %d. Expected %s, got %s\n",
                           node->lineno,
                           node->name,
                           arg_index + 1,
                           (t_param == TYPE_INT) ? "int" : (t_param == TYPE_FLOAT) ? "float" : "char",
                           (t_arg == TYPE_INT) ? "int" : (t_arg == TYPE_FLOAT) ? "float" : "char");
                }
            }
            arg_index++;
        }
    }
    
    if(arg_index != param_count)
    {
        printf("Semantic Warning: Line %d: Argument count mismatch in call to function '%s'. Expected %d, got %d\n",
               node->lineno, node->name, param_count, arg_index);
    }
}

void semantic_type_check(AST *node, const char *scope)
{
    if (node == NULL) return;

    if (node->type == AST_ASSIGN)
    {
        DataType t_lhs = check_type(node->left, scope);
        DataType t_rhs = check_type(node->right, scope);
        if (t_lhs != t_rhs)
        {
            printf("Semantic Warning: Line %d: Type mismatch in assignment to '%s'. LHS is %s, RHS is %s\n",
                   node->lineno,
                   node->left->name,
                   (t_lhs == TYPE_INT) ? "int" : (t_lhs == TYPE_FLOAT) ? "float" : "char",
                   (t_rhs == TYPE_INT) ? "int" : (t_rhs == TYPE_FLOAT) ? "float" : "char");
        }
    }
    else if (node->type == AST_FUNC)
    {
        semantic_type_check(node->right, node->name);
        return;
    }
    else if (node->type == AST_CALL)
    {
        check_function_call(node, scope);
    }
    
    semantic_type_check(node->left, scope);
    semantic_type_check(node->right, scope);
    semantic_type_check(node->third, scope);
}

void clean_exit(int code)
{
    if (root) {
        free_ast(root);
        root = NULL;
    }
    free_ir();
    free_symbols();
    exit(code);
}

int main()
{
    printf("Enter program:\n");

    if(yyparse() != 0 || root == NULL){
        printf("Parsing failed\n");
        clean_exit(1);
    }

    semantic_type_check(root, "");
    generate_ir(root);
    optimize_ir();
    print_ir();
    generate_c();

    printf("\nC code generated in output.c\n");

    free_ast(root);
    free_ir();
    free_symbols();

    return 0;
}
