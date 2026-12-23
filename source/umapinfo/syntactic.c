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
#define YYPURE 1

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Substitute the type names.  */
#define YYSTYPE         UMAPINFO_STYPE
/* Substitute the variable and function names.  */
#define yyparse         umapinfo_parse
#define yylex           umapinfo_lex
#define yyerror         umapinfo_error
#define yydebug         umapinfo_debug
#define yynerrs         umapinfo_nerrs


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

#include "syntactic.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_TOKEN_MAP = 3,                  /* TOKEN_MAP  */
  YYSYMBOL_TOKEN_CLEAR = 4,                /* TOKEN_CLEAR  */
  YYSYMBOL_TOKEN_LEVELNAME = 5,            /* TOKEN_LEVELNAME  */
  YYSYMBOL_TOKEN_LABEL = 6,                /* TOKEN_LABEL  */
  YYSYMBOL_TOKEN_AUTHOR = 7,               /* TOKEN_AUTHOR  */
  YYSYMBOL_TOKEN_LEVELPIC = 8,             /* TOKEN_LEVELPIC  */
  YYSYMBOL_TOKEN_NEXT = 9,                 /* TOKEN_NEXT  */
  YYSYMBOL_TOKEN_NEXTSECRET = 10,          /* TOKEN_NEXTSECRET  */
  YYSYMBOL_TOKEN_SKYTEXTURE = 11,          /* TOKEN_SKYTEXTURE  */
  YYSYMBOL_TOKEN_MUSIC = 12,               /* TOKEN_MUSIC  */
  YYSYMBOL_TOKEN_EXITPIC = 13,             /* TOKEN_EXITPIC  */
  YYSYMBOL_TOKEN_ENTERPIC = 14,            /* TOKEN_ENTERPIC  */
  YYSYMBOL_TOKEN_PARTIME = 15,             /* TOKEN_PARTIME  */
  YYSYMBOL_TOKEN_ENDGAME = 16,             /* TOKEN_ENDGAME  */
  YYSYMBOL_TOKEN_ENDPIC = 17,              /* TOKEN_ENDPIC  */
  YYSYMBOL_TOKEN_ENDBUNNY = 18,            /* TOKEN_ENDBUNNY  */
  YYSYMBOL_TOKEN_ENDPALETTE = 19,          /* TOKEN_ENDPALETTE  */
  YYSYMBOL_TOKEN_ENDCAST = 20,             /* TOKEN_ENDCAST  */
  YYSYMBOL_TOKEN_NOINTERMISSION = 21,      /* TOKEN_NOINTERMISSION  */
  YYSYMBOL_TOKEN_INTERTEXT = 22,           /* TOKEN_INTERTEXT  */
  YYSYMBOL_TOKEN_INTERTEXTSECRET = 23,     /* TOKEN_INTERTEXTSECRET  */
  YYSYMBOL_TOKEN_INTERBACKDROP = 24,       /* TOKEN_INTERBACKDROP  */
  YYSYMBOL_TOKEN_INTERMUSIC = 25,          /* TOKEN_INTERMUSIC  */
  YYSYMBOL_TOKEN_EPISODE = 26,             /* TOKEN_EPISODE  */
  YYSYMBOL_TOKEN_BOSSACTION = 27,          /* TOKEN_BOSSACTION  */
  YYSYMBOL_TOKEN_JUMPING = 28,             /* TOKEN_JUMPING  */
  YYSYMBOL_TOKEN_CROUCHING = 29,           /* TOKEN_CROUCHING  */
  YYSYMBOL_TOKEN_FREEAIM = 30,             /* TOKEN_FREEAIM  */
  YYSYMBOL_TOKEN_BOOLEAN = 31,             /* TOKEN_BOOLEAN  */
  YYSYMBOL_TOKEN_REQUIREMENT = 32,         /* TOKEN_REQUIREMENT  */
  YYSYMBOL_TOKEN_NUMBER = 33,              /* TOKEN_NUMBER  */
  YYSYMBOL_TOKEN_THINGTYPE = 34,           /* TOKEN_THINGTYPE  */
  YYSYMBOL_TOKEN_STRING = 35,              /* TOKEN_STRING  */
  YYSYMBOL_TOKEN_IDENTIFIER = 36,          /* TOKEN_IDENTIFIER  */
  YYSYMBOL_37_ = 37,                       /* '{'  */
  YYSYMBOL_38_ = 38,                       /* '}'  */
  YYSYMBOL_39_ = 39,                       /* ','  */
  YYSYMBOL_40_ = 40,                       /* '='  */
  YYSYMBOL_YYACCEPT = 41,                  /* $accept  */
  YYSYMBOL_map_info_list = 42,             /* map_info_list  */
  YYSYMBOL_map_info = 43,                  /* map_info  */
  YYSYMBOL_map_info_header = 44,           /* map_info_header  */
  YYSYMBOL_intertext = 45,                 /* intertext  */
  YYSYMBOL_junk_setting = 46,              /* junk_setting  */
  YYSYMBOL_setting_list = 47,              /* setting_list  */
  YYSYMBOL_setting = 48                    /* setting  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;



/* Unqualified %code blocks.  */
#line 119 "syntactic.y"


#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int umapinfo_lex(UMAPINFO_STYPE *yylval_param, void *yyscanner);

static cc_bool ParseMapNameEXMX(Map *map, const char *string)
{
	if (sscanf(string, "E%dM%d", &map->episode, &map->map) != 2)
		return cc_false;

	return cc_true;
}

static cc_bool ParseMapNameMAPXX(Map *map, const char *string)
{
	map->episode = 1;
	if (sscanf(string, "MAP%d", &map->map) != 1)
		return cc_false;

	return cc_true;
}

static cc_bool ParseMapName(Map *map, const char *string)
{
	return ParseMapNameEXMX(map, string) || ParseMapNameMAPXX(map, string);
}

void DestroyUMapInfo(UMapInfo* const umapinfo)
{
	/* It is official - I no longer enjoy programming in C. */
	unsigned int episode_index;

	for (episode_index = 0; episode_index < umapinfo->total_episode_metadata; ++episode_index)
	{
		EpisodeMetadata* const episode_metadata = &umapinfo->episode_metadata[episode_index];

		String_Destroy(&episode_metadata->patch);
		String_Destroy(&episode_metadata->name);
		String_Destroy(&episode_metadata->key);
	}

	free(umapinfo->episode_metadata);

	for (episode_index = 0; episode_index < umapinfo->total_episodes; ++episode_index)
	{
		Episode* const episode = &umapinfo->episodes[episode_index];
		unsigned int map_index;

		for (map_index = 0; map_index < episode->total_maps; ++map_index)
		{
			MapInfo* const map = &episode->maps[map_index];

			String_Destroy(&map->levelname);
			String_Destroy(&map->label);
			String_Destroy(&map->author);
			String_Destroy(&map->levelpic);

			String_Destroy(&map->skytexture);
			String_Destroy(&map->music);
			String_Destroy(&map->exitpic);
			String_Destroy(&map->enterpic);

			String_Destroy(&map->endpic);

			String_Destroy(&map->endpalette);

			String_Destroy(&map->intertext);
			String_Destroy(&map->intertextsecret);
			String_Destroy(&map->interbackdrop);
			String_Destroy(&map->intermusic);

			free(map->bossactionlist.actions);
		}

		free(episode->maps);
	}

	free(umapinfo->episodes);
}


#line 245 "syntactic.c"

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

#if 1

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
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined UMAPINFO_STYPE_IS_TRIVIAL && UMAPINFO_STYPE_IS_TRIVIAL)))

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
#define YYFINAL  6
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   149

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  41
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  8
/* YYNRULES -- Number of rules.  */
#define YYNRULES  55
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  125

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
       2,     2,     2,     2,    39,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    40,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    37,     2,    38,     2,     2,     2,     2,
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

#if UMAPINFO_DEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   255,   255,   256,   260,   264,   328,   332,   348,   349,
     350,   351,   352,   353,   354,   355,   356,   357,   358,   359,
     360,   361,   365,   366,   370,   374,   378,   382,   386,   390,
     398,   406,   410,   414,   418,   422,   426,   433,   440,   447,
     451,   458,   462,   466,   470,   474,   478,   482,   486,   505,
     511,   531,   539,   543,   547,   551
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "TOKEN_MAP",
  "TOKEN_CLEAR", "TOKEN_LEVELNAME", "TOKEN_LABEL", "TOKEN_AUTHOR",
  "TOKEN_LEVELPIC", "TOKEN_NEXT", "TOKEN_NEXTSECRET", "TOKEN_SKYTEXTURE",
  "TOKEN_MUSIC", "TOKEN_EXITPIC", "TOKEN_ENTERPIC", "TOKEN_PARTIME",
  "TOKEN_ENDGAME", "TOKEN_ENDPIC", "TOKEN_ENDBUNNY", "TOKEN_ENDPALETTE",
  "TOKEN_ENDCAST", "TOKEN_NOINTERMISSION", "TOKEN_INTERTEXT",
  "TOKEN_INTERTEXTSECRET", "TOKEN_INTERBACKDROP", "TOKEN_INTERMUSIC",
  "TOKEN_EPISODE", "TOKEN_BOSSACTION", "TOKEN_JUMPING", "TOKEN_CROUCHING",
  "TOKEN_FREEAIM", "TOKEN_BOOLEAN", "TOKEN_REQUIREMENT", "TOKEN_NUMBER",
  "TOKEN_THINGTYPE", "TOKEN_STRING", "TOKEN_IDENTIFIER", "'{'", "'}'",
  "','", "'='", "$accept", "map_info_list", "map_info", "map_info_header",
  "intertext", "junk_setting", "setting_list", "setting", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-21)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      25,    -7,    27,   -21,    -3,   -21,   -21,   -21,    60,    -4,
      -2,    -1,     0,     1,     2,     3,     4,     5,     6,     7,
       8,     9,    10,    11,    12,    55,    58,    59,    61,    62,
      63,    64,    65,    66,    67,    68,    70,    -5,   -21,    75,
      87,    76,    77,    78,    79,    80,    81,    82,    83,    86,
      69,    85,    95,    94,    97,    99,    88,    89,    96,    98,
      90,    93,   100,   102,   103,    22,    28,   -21,   -21,   -21,
     -21,   -21,   -21,   -21,   -21,   -21,   -21,   -21,   -21,   -21,
     -21,   -21,   -21,   -21,   -21,   -21,   -21,   -21,   -21,   101,
     -21,   101,   -21,   -21,   -21,   104,   -21,   105,   -21,   -21,
     -21,   -21,   -21,   -21,   -21,   -21,   -21,   -21,   -21,   -21,
     -21,   -21,   -21,   -21,   -21,   106,   107,   112,   -21,   108,
     109,   111,   116,   -21,   -21
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     2,     0,     5,     1,     3,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    55,     0,    22,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     4,    23,    24,
      26,    25,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    43,     6,    42,
      45,    44,    46,    47,    49,     0,    51,     0,    52,    53,
      54,    10,    14,    12,    18,    16,    20,     8,    11,    15,
      13,    19,    17,    21,     9,     0,     0,     0,     7,     0,
       0,     0,     0,    48,    50
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -21,   -21,    33,   -21,   -20,   -21,   -21,    84
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     2,     3,     4,    89,    36,    37,    38
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,   101,     6,     1,     5,
       1,    35,   108,    67,     8,     7,    39,    91,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    49,    50,    51,
      52,    53,    54,   102,   103,   104,   105,   106,   107,   109,
     110,   111,   112,   113,   114,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    70,    87,    90,    94,    55,    35,    96,    56,    57,
      81,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      69,    72,    73,    74,    75,    76,    77,    78,    79,    80,
      82,    68,    71,    88,    88,    95,    83,    97,    85,    84,
      86,    92,    98,    93,    99,   100,     0,     0,     0,     0,
     115,   118,   119,   116,   117,   120,   123,   121,   122,   124
};

static const yytype_int8 yycheck[] =
{
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,     4,     0,     3,    36,
       3,    36,     4,    38,    37,     2,    40,    57,    40,    40,
      40,    40,    40,    40,    40,    40,    40,    40,    40,    40,
      40,    40,    40,    31,    32,    33,    34,    35,    36,    31,
      32,    33,    34,    35,    36,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,     4,     4,     4,     4,    40,    36,     4,    40,    40,
      31,    40,    40,    40,    40,    40,    40,    40,    40,    39,
      35,    35,    35,    35,    35,    35,    35,    35,    35,    33,
      35,    37,    35,    35,    35,    35,    31,    34,    31,    35,
      31,    35,    32,    35,    32,    32,    -1,    -1,    -1,    -1,
      39,    35,    35,    39,    39,    33,    35,    39,    39,    33
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    42,    43,    44,    36,     0,    43,    37,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    36,    46,    47,    48,    40,
      40,    40,    40,    40,    40,    40,    40,    40,    40,    40,
      40,    40,    40,    40,    40,    40,    40,    40,    40,    40,
      40,    40,    40,    40,    40,    40,    39,    38,    48,    35,
       4,    35,    35,    35,    35,    35,    35,    35,    35,    35,
      33,    31,    35,    31,    35,    31,    31,     4,    35,    45,
       4,    45,    35,    35,     4,    35,     4,    34,    32,    32,
      32,     4,    31,    32,    33,    34,    35,    36,     4,    31,
      32,    33,    34,    35,    36,    39,    39,    39,    35,    35,
      33,    39,    39,    35,    33
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    41,    42,    42,    43,    44,    45,    45,    46,    46,
      46,    46,    46,    46,    46,    46,    46,    46,    46,    46,
      46,    46,    47,    47,    48,    48,    48,    48,    48,    48,
      48,    48,    48,    48,    48,    48,    48,    48,    48,    48,
      48,    48,    48,    48,    48,    48,    48,    48,    48,    48,
      48,    48,    48,    48,    48,    48
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     4,     2,     1,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     1,     2,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     7,     3,
       7,     3,     3,     3,     3,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = UMAPINFO_EMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == UMAPINFO_EMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (scanner, umapinfo, state, YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use UMAPINFO_error or UMAPINFO_UNDEF. */
#define YYERRCODE UMAPINFO_UNDEF


/* Enable debugging if requested.  */
#if UMAPINFO_DEBUG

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
                  Kind, Value, scanner, umapinfo, state); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, void *scanner, UMapInfo *umapinfo, UMapInfoState *state)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (scanner);
  YY_USE (umapinfo);
  YY_USE (state);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, void *scanner, UMapInfo *umapinfo, UMapInfoState *state)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep, scanner, umapinfo, state);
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
                 int yyrule, void *scanner, UMapInfo *umapinfo, UMapInfoState *state)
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
                       &yyvsp[(yyi + 1) - (yynrhs)], scanner, umapinfo, state);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule, scanner, umapinfo, state); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !UMAPINFO_DEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !UMAPINFO_DEBUG */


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


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, void *scanner, UMapInfo *umapinfo, UMapInfoState *state)
{
  YY_USE (yyvaluep);
  YY_USE (scanner);
  YY_USE (umapinfo);
  YY_USE (state);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}






/*----------.
| yyparse.  |
`----------*/

int
yyparse (void *scanner, UMapInfo *umapinfo, UMapInfoState *state)
{
/* Lookahead token kind.  */
int yychar;


/* The semantic value of the lookahead symbol.  */
/* Default value used for initialization, for pacifying older GCCs
   or non-GCC compilers.  */
YY_INITIAL_VALUE (static YYSTYPE yyval_default;)
YYSTYPE yylval YY_INITIAL_VALUE (= yyval_default);

    /* Number of syntax errors so far.  */
    int yynerrs = 0;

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

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = UMAPINFO_EMPTY; /* Cause a token to be read.  */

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
  if (yychar == UMAPINFO_EMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex (&yylval, scanner);
    }

  if (yychar <= UMAPINFO_EOF)
    {
      yychar = UMAPINFO_EOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == UMAPINFO_error)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = UMAPINFO_UNDEF;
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
  yychar = UMAPINFO_EMPTY;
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
  case 5: /* map_info_header: TOKEN_MAP TOKEN_IDENTIFIER  */
#line 265 "syntactic.y"
        {
		Map map;
		Episode *episode;

		if (!ParseMapName(&map, String_CStr(&(yyvsp[0].string))))
		{
			umapinfo_error_formatted(scanner, umapinfo, state, "Value '%s' was not a valid 'mapname'", String_CStr(&(yyvsp[0].string)));
			YYERROR;
		}

		if (map.episode >= umapinfo->total_episodes)
		{
			const size_t new_total_episodes = map.episode + 1;
			Episode* const new_episode_list = (Episode*)realloc(umapinfo->episodes, new_total_episodes * sizeof(*umapinfo->episodes));

			if (new_episode_list == NULL)
			{
				YYNOMEM;
			}
			else
			{
				memset(&new_episode_list[umapinfo->total_episodes], 0, (new_total_episodes - umapinfo->total_episodes) * sizeof(*new_episode_list));

				umapinfo->episodes = new_episode_list;
				umapinfo->total_episodes = new_total_episodes;
			}
		}

		episode = &umapinfo->episodes[map.episode];

		if (map.map >= episode->total_maps)
		{
			const size_t new_total_maps = map.map + 1;
			MapInfo* const new_map_list = (MapInfo*)realloc(episode->maps, new_total_maps * sizeof(*episode->maps));

			if (new_map_list == NULL)
			{
				YYNOMEM;
			}
			else
			{
				memset(&new_map_list[episode->total_maps], 0, (new_total_maps - episode->total_maps) * sizeof(*new_map_list));

				episode->maps = new_map_list;
				episode->total_maps = new_total_maps;
			}
		}

		state->current_map = &episode->maps[map.map];

		/* Set the defaults specifically if they are not initialised. */
		if (state->current_map->label.view.buffer == NULL)
			state->current_map->label = (yyvsp[0].string);

		if (state->current_map->interbackdrop.view.buffer == NULL)
		{
			static const StringView default_interbackdrop = STRING_VIEW_INITIALISER("FLOOR4_8");
			String_CreateCopyView(&state->current_map->interbackdrop, &default_interbackdrop);
		}
	}
#line 1619 "syntactic.c"
    break;

  case 6: /* intertext: TOKEN_STRING  */
#line 329 "syntactic.y"
        {
		(yyval.string) = (yyvsp[0].string);
	}
#line 1627 "syntactic.c"
    break;

  case 7: /* intertext: intertext ',' TOKEN_STRING  */
#line 333 "syntactic.y"
        {
		/* Combine the multiple string arguments into a single string, with newlines inserted between them. */
		const size_t initial_intertext_length = String_Length(&(yyval.string));

		if (!String_ResizeNoFill(&(yyval.string), initial_intertext_length + 1 + String_Length(&(yyvsp[0].string))))
			YYNOMEM;

		String_At(&(yyval.string), initial_intertext_length) = '\n';

		memcpy(&String_At(&(yyval.string), initial_intertext_length + 1), String_Data(&(yyvsp[0].string)), String_Length(&(yyvsp[0].string)));
		String_Destroy(&(yyvsp[0].string));
	}
#line 1644 "syntactic.c"
    break;

  case 24: /* setting: TOKEN_LEVELNAME '=' TOKEN_STRING  */
#line 371 "syntactic.y"
        {
		state->current_map->levelname = (yyvsp[0].string);
	}
#line 1652 "syntactic.c"
    break;

  case 25: /* setting: TOKEN_LABEL '=' TOKEN_STRING  */
#line 375 "syntactic.y"
        {
		state->current_map->label = (yyvsp[0].string);
	}
#line 1660 "syntactic.c"
    break;

  case 26: /* setting: TOKEN_LABEL '=' TOKEN_CLEAR  */
#line 379 "syntactic.y"
        {
		String_CreateBlank(&state->current_map->label);
	}
#line 1668 "syntactic.c"
    break;

  case 27: /* setting: TOKEN_AUTHOR '=' TOKEN_STRING  */
#line 383 "syntactic.y"
        {
		state->current_map->author = (yyvsp[0].string);
	}
#line 1676 "syntactic.c"
    break;

  case 28: /* setting: TOKEN_LEVELPIC '=' TOKEN_STRING  */
#line 387 "syntactic.y"
        {
		state->current_map->levelpic = (yyvsp[0].string);
	}
#line 1684 "syntactic.c"
    break;

  case 29: /* setting: TOKEN_NEXT '=' TOKEN_STRING  */
#line 391 "syntactic.y"
        {
		if (!ParseMapName(&state->current_map->next, String_CStr(&(yyvsp[0].string))))
		{
			umapinfo_error_formatted(scanner, umapinfo, state, "Value '%s' was not a valid 'mapname'", String_CStr(&(yyvsp[0].string)));
			YYERROR;
		}
	}
#line 1696 "syntactic.c"
    break;

  case 30: /* setting: TOKEN_NEXTSECRET '=' TOKEN_STRING  */
#line 399 "syntactic.y"
        {
		if (!ParseMapName(&state->current_map->nextsecret, String_CStr(&(yyvsp[0].string))))
		{
			umapinfo_error_formatted(scanner, umapinfo, state, "Value '%s' was not a valid 'mapname'", String_CStr(&(yyvsp[0].string)));
			YYERROR;
		}
	}
#line 1708 "syntactic.c"
    break;

  case 31: /* setting: TOKEN_SKYTEXTURE '=' TOKEN_STRING  */
#line 407 "syntactic.y"
        {
		state->current_map->skytexture = (yyvsp[0].string);
	}
#line 1716 "syntactic.c"
    break;

  case 32: /* setting: TOKEN_MUSIC '=' TOKEN_STRING  */
#line 411 "syntactic.y"
        {
		state->current_map->music = (yyvsp[0].string);
	}
#line 1724 "syntactic.c"
    break;

  case 33: /* setting: TOKEN_EXITPIC '=' TOKEN_STRING  */
#line 415 "syntactic.y"
        {
		state->current_map->exitpic = (yyvsp[0].string);
	}
#line 1732 "syntactic.c"
    break;

  case 34: /* setting: TOKEN_ENTERPIC '=' TOKEN_STRING  */
#line 419 "syntactic.y"
        {
		state->current_map->enterpic = (yyvsp[0].string);
	}
#line 1740 "syntactic.c"
    break;

  case 35: /* setting: TOKEN_PARTIME '=' TOKEN_NUMBER  */
#line 423 "syntactic.y"
        {
		state->current_map->partime = (yyvsp[0].unsigned_long);
	}
#line 1748 "syntactic.c"
    break;

  case 36: /* setting: TOKEN_ENDGAME '=' TOKEN_BOOLEAN  */
#line 427 "syntactic.y"
        {
		state->current_map->endgame = (yyvsp[0].boolean);
		String_Destroy(&state->current_map->endpic);
		state->current_map->endbunny = cc_false;
		state->current_map->endcast = cc_false;
	}
#line 1759 "syntactic.c"
    break;

  case 37: /* setting: TOKEN_ENDPIC '=' TOKEN_STRING  */
#line 434 "syntactic.y"
        {
		state->current_map->endgame = cc_true;
		state->current_map->endpic = (yyvsp[0].string);
		state->current_map->endbunny = cc_false;
		state->current_map->endcast = cc_false;
	}
#line 1770 "syntactic.c"
    break;

  case 38: /* setting: TOKEN_ENDBUNNY '=' TOKEN_BOOLEAN  */
#line 441 "syntactic.y"
        {
		state->current_map->endgame = (yyvsp[0].boolean);
		String_Destroy(&state->current_map->endpic);
		state->current_map->endbunny = (yyvsp[0].boolean);
		state->current_map->endcast = cc_false;
	}
#line 1781 "syntactic.c"
    break;

  case 39: /* setting: TOKEN_ENDPALETTE '=' TOKEN_STRING  */
#line 448 "syntactic.y"
        {
		state->current_map->endpalette = (yyvsp[0].string);
	}
#line 1789 "syntactic.c"
    break;

  case 40: /* setting: TOKEN_ENDCAST '=' TOKEN_BOOLEAN  */
#line 452 "syntactic.y"
        {
		state->current_map->endgame = (yyvsp[0].boolean);
		String_Destroy(&state->current_map->endpic);
		state->current_map->endbunny = cc_false;
		state->current_map->endcast = (yyvsp[0].boolean);
	}
#line 1800 "syntactic.c"
    break;

  case 41: /* setting: TOKEN_NOINTERMISSION '=' TOKEN_BOOLEAN  */
#line 459 "syntactic.y"
        {
		state->current_map->nointermission = (yyvsp[0].boolean);
	}
#line 1808 "syntactic.c"
    break;

  case 42: /* setting: TOKEN_INTERTEXT '=' intertext  */
#line 463 "syntactic.y"
        {
		state->current_map->intertext = (yyvsp[0].string);
	}
#line 1816 "syntactic.c"
    break;

  case 43: /* setting: TOKEN_INTERTEXT '=' TOKEN_CLEAR  */
#line 467 "syntactic.y"
        {
		String_CreateBlank(&state->current_map->intertext);
	}
#line 1824 "syntactic.c"
    break;

  case 44: /* setting: TOKEN_INTERTEXTSECRET '=' intertext  */
#line 471 "syntactic.y"
        {
		state->current_map->intertextsecret = (yyvsp[0].string);
	}
#line 1832 "syntactic.c"
    break;

  case 45: /* setting: TOKEN_INTERTEXTSECRET '=' TOKEN_CLEAR  */
#line 475 "syntactic.y"
        {
		String_CreateBlank(&state->current_map->intertextsecret);
	}
#line 1840 "syntactic.c"
    break;

  case 46: /* setting: TOKEN_INTERBACKDROP '=' TOKEN_STRING  */
#line 479 "syntactic.y"
        {
		state->current_map->interbackdrop = (yyvsp[0].string);
	}
#line 1848 "syntactic.c"
    break;

  case 47: /* setting: TOKEN_INTERMUSIC '=' TOKEN_STRING  */
#line 483 "syntactic.y"
        {
		state->current_map->intermusic = (yyvsp[0].string);
	}
#line 1856 "syntactic.c"
    break;

  case 48: /* setting: TOKEN_EPISODE '=' TOKEN_STRING ',' TOKEN_STRING ',' TOKEN_STRING  */
#line 487 "syntactic.y"
        {
		EpisodeMetadata* const new_list = (EpisodeMetadata*)realloc(umapinfo->episode_metadata, ++umapinfo->total_episode_metadata * sizeof(*umapinfo->episode_metadata));

		if (new_list == NULL)
		{
			YYNOMEM;
		}
		else
		{
			EpisodeMetadata* const episode_metadata = &new_list[umapinfo->total_episode_metadata - 1];

			umapinfo->episode_metadata = new_list;

			episode_metadata->patch = (yyvsp[-4].string);
			episode_metadata->name = (yyvsp[-2].string);
			episode_metadata->key = (yyvsp[0].string); /* Completely undocumented; great specification, fellas! */
		}
	}
#line 1879 "syntactic.c"
    break;

  case 49: /* setting: TOKEN_EPISODE '=' TOKEN_CLEAR  */
#line 506 "syntactic.y"
        {
		free(umapinfo->episode_metadata);
		umapinfo->episode_metadata = NULL;
		umapinfo->total_episode_metadata = 0;
	}
#line 1889 "syntactic.c"
    break;

  case 50: /* setting: TOKEN_BOSSACTION '=' TOKEN_THINGTYPE ',' TOKEN_NUMBER ',' TOKEN_NUMBER  */
#line 512 "syntactic.y"
        {
		BossActionList* const bossactionlist = &state->current_map->bossactionlist;
		BossAction* const new_list = (BossAction*)realloc(bossactionlist->actions, ++bossactionlist->total_actions * sizeof(*bossactionlist->actions));

		if (new_list == NULL)
		{
			YYNOMEM;
		}
		else
		{
			BossAction* const boss_action = &new_list[bossactionlist->total_actions - 1];

			bossactionlist->actions = new_list;

			boss_action->thingtype = (yyvsp[-4].unsigned_long);
			boss_action->linespecial = (yyvsp[-2].unsigned_long);
			boss_action->tag = (yyvsp[0].unsigned_long);
		}
	}
#line 1913 "syntactic.c"
    break;

  case 51: /* setting: TOKEN_BOSSACTION '=' TOKEN_CLEAR  */
#line 532 "syntactic.y"
        {
		BossActionList* const bossactionlist = &state->current_map->bossactionlist;

		free(bossactionlist->actions);
		bossactionlist->actions = NULL;
		bossactionlist->total_actions = 0;
	}
#line 1925 "syntactic.c"
    break;

  case 52: /* setting: TOKEN_JUMPING '=' TOKEN_REQUIREMENT  */
#line 540 "syntactic.y"
        {
		state->current_map->jumping = (yyvsp[0].requirement);
	}
#line 1933 "syntactic.c"
    break;

  case 53: /* setting: TOKEN_CROUCHING '=' TOKEN_REQUIREMENT  */
#line 544 "syntactic.y"
        {
		state->current_map->crouching = (yyvsp[0].requirement);
	}
#line 1941 "syntactic.c"
    break;

  case 54: /* setting: TOKEN_FREEAIM '=' TOKEN_REQUIREMENT  */
#line 548 "syntactic.y"
        {
		state->current_map->freeaim = (yyvsp[0].requirement);
	}
#line 1949 "syntactic.c"
    break;

  case 55: /* setting: junk_setting  */
#line 552 "syntactic.y"
        {
		/* Safely ignore unrecognised settings. */
	}
#line 1957 "syntactic.c"
    break;


#line 1961 "syntactic.c"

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
  yytoken = yychar == UMAPINFO_EMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (scanner, umapinfo, state, yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= UMAPINFO_EOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == UMAPINFO_EOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, scanner, umapinfo, state);
          yychar = UMAPINFO_EMPTY;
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
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, scanner, umapinfo, state);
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
  yyerror (scanner, umapinfo, state, YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != UMAPINFO_EMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, scanner, umapinfo, state);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, scanner, umapinfo, state);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 557 "syntactic.y"

