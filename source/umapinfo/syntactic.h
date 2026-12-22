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

#ifndef YY_UMAPINFO_SYNTACTIC_H_INCLUDED
# define YY_UMAPINFO_SYNTACTIC_H_INCLUDED
/* Debug traces.  */
#ifndef UMAPINFO_DEBUG
# if defined YYDEBUG
#if YYDEBUG
#   define UMAPINFO_DEBUG 1
#  else
#   define UMAPINFO_DEBUG 0
#  endif
# else /* ! defined YYDEBUG */
#  define UMAPINFO_DEBUG 0
# endif /* ! defined YYDEBUG */
#endif  /* ! defined UMAPINFO_DEBUG */
#if UMAPINFO_DEBUG
extern int umapinfo_debug;
#endif
/* "%code requires" blocks.  */
#line 31 "syntactic.y"


#include "../clownlibs/clowncommon/clowncommon.h"
#include "string.h"

/* A hack for older versions of Bison. */
/* Should probably be removed when they go out of circulation. */
#if defined(YYBISON) && YYBISON < 30802 && !defined(YYNOMEM)
#define YYNOMEM goto yyexhaustedlab;
#endif

#define YYSTYPE UMAPINFO_STYPE

typedef enum Requirement
{
	REQUIREMENT_ALLOW,
	REQUIREMENT_DISALLOW,
	REQUIREMENT_REQUIRE
} Requirement;

typedef struct Map
{
	unsigned int episode, map;
} Map;

typedef struct BossAction
{
	unsigned int thingtype, linespecial, tag;
} BossAction;

typedef struct BossActionList
{
	BossAction *actions;
	size_t total_actions;
} BossActionList;

typedef struct MapInfo
{
	String levelname, label, author, levelpic;
	Map next, nextsecret;
	String skytexture, music, exitpic, enterpic;
	unsigned int partime;
	cc_bool endgame;
	String endpic;
	cc_bool endbunny;
	String endpalette;
	cc_bool endcast, nointermission;
	String intertext, intertextsecret, interbackdrop, intermusic;
	BossActionList bossactionlist;
	Requirement jumping, crouching, freeaim;
} MapInfo;

typedef struct EpisodeMetadata
{
	String patch, name, key;
} EpisodeMetadata;

typedef struct Episode
{
	MapInfo *maps;
	size_t total_maps;
} Episode;

typedef struct UMapInfo
{
	EpisodeMetadata *episode_metadata;
	size_t total_episode_metadata;
	Episode *episodes;
	size_t total_episodes;
} UMapInfo;

typedef struct UMapInfoState
{
	MapInfo *current_map;
} UMapInfoState;

void DestroyUMapInfo(UMapInfo *umapinfo);

void umapinfo_error(const void *scanner, const UMapInfo *umapinfo, const UMapInfoState *state, const char *message);
CC_ATTRIBUTE_PRINTF(4, 5)
void umapinfo_error_formatted(const void *scanner, const UMapInfo *umapinfo, const UMapInfoState *state, const char *message, ...);


#line 141 "syntactic.h"

/* Token kinds.  */
#ifndef UMAPINFO_TOKENTYPE
# define UMAPINFO_TOKENTYPE
  enum umapinfo_tokentype
  {
    UMAPINFO_EMPTY = -2,
    UMAPINFO_EOF = 0,              /* "end of file"  */
    UMAPINFO_error = 256,          /* error  */
    UMAPINFO_UNDEF = 257,          /* "invalid token"  */
    TOKEN_MAP = 258,               /* TOKEN_MAP  */
    TOKEN_CLEAR = 259,             /* TOKEN_CLEAR  */
    TOKEN_LEVELNAME = 260,         /* TOKEN_LEVELNAME  */
    TOKEN_LABEL = 261,             /* TOKEN_LABEL  */
    TOKEN_AUTHOR = 262,            /* TOKEN_AUTHOR  */
    TOKEN_LEVELPIC = 263,          /* TOKEN_LEVELPIC  */
    TOKEN_NEXT = 264,              /* TOKEN_NEXT  */
    TOKEN_NEXTSECRET = 265,        /* TOKEN_NEXTSECRET  */
    TOKEN_SKYTEXTURE = 266,        /* TOKEN_SKYTEXTURE  */
    TOKEN_MUSIC = 267,             /* TOKEN_MUSIC  */
    TOKEN_EXITPIC = 268,           /* TOKEN_EXITPIC  */
    TOKEN_ENTERPIC = 269,          /* TOKEN_ENTERPIC  */
    TOKEN_PARTIME = 270,           /* TOKEN_PARTIME  */
    TOKEN_ENDGAME = 271,           /* TOKEN_ENDGAME  */
    TOKEN_ENDPIC = 272,            /* TOKEN_ENDPIC  */
    TOKEN_ENDBUNNY = 273,          /* TOKEN_ENDBUNNY  */
    TOKEN_ENDPALETTE = 274,        /* TOKEN_ENDPALETTE  */
    TOKEN_ENDCAST = 275,           /* TOKEN_ENDCAST  */
    TOKEN_NOINTERMISSION = 276,    /* TOKEN_NOINTERMISSION  */
    TOKEN_INTERTEXT = 277,         /* TOKEN_INTERTEXT  */
    TOKEN_INTERTEXTSECRET = 278,   /* TOKEN_INTERTEXTSECRET  */
    TOKEN_INTERBACKDROP = 279,     /* TOKEN_INTERBACKDROP  */
    TOKEN_INTERMUSIC = 280,        /* TOKEN_INTERMUSIC  */
    TOKEN_EPISODE = 281,           /* TOKEN_EPISODE  */
    TOKEN_BOSSACTION = 282,        /* TOKEN_BOSSACTION  */
    TOKEN_JUMPING = 283,           /* TOKEN_JUMPING  */
    TOKEN_CROUCHING = 284,         /* TOKEN_CROUCHING  */
    TOKEN_FREEAIM = 285,           /* TOKEN_FREEAIM  */
    TOKEN_BOOLEAN = 286,           /* TOKEN_BOOLEAN  */
    TOKEN_REQUIREMENT = 287,       /* TOKEN_REQUIREMENT  */
    TOKEN_NUMBER = 288,            /* TOKEN_NUMBER  */
    TOKEN_THINGTYPE = 289,         /* TOKEN_THINGTYPE  */
    TOKEN_STRING = 290,            /* TOKEN_STRING  */
    TOKEN_IDENTIFIER = 291         /* TOKEN_IDENTIFIER  */
  };
  typedef enum umapinfo_tokentype umapinfo_token_kind_t;
#endif

/* Value type.  */
#if ! defined UMAPINFO_STYPE && ! defined UMAPINFO_STYPE_IS_DECLARED
union UMAPINFO_STYPE
{
#line 206 "syntactic.y"

	cc_bool boolean;
	unsigned long unsigned_long;
	String string;
	Requirement requirement;

#line 201 "syntactic.h"

};
typedef union UMAPINFO_STYPE UMAPINFO_STYPE;
# define UMAPINFO_STYPE_IS_TRIVIAL 1
# define UMAPINFO_STYPE_IS_DECLARED 1
#endif




int umapinfo_parse (void *scanner, UMapInfo *umapinfo, UMapInfoState *state);

/* "%code provides" blocks.  */
#line 115 "syntactic.y"



#line 219 "syntactic.h"

#endif /* !YY_UMAPINFO_SYNTACTIC_H_INCLUDED  */
