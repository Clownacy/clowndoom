/*
 * Copyright (C) 2022-2026 Clownacy
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

%option never-interactive
%option nounistd
%option nounput noyywrap nodefault
%option reentrant bison-bridge
%option prefix="umapinfo_"
%option caseless

%{

#include <stdlib.h>
#include <string.h>

#include "syntactic.h"

static cc_bool ParseNumber(unsigned long* const value, const char* const string_start, const size_t string_length, const unsigned long base)
{
	char *string_end;

	*value = strtoul(string_start, &string_end, base);

	return string_end == string_start + string_length;
}

%}

/* Regular expression. */
decimal_digit     [0-9]
decimal           {decimal_digit}+

%x STRING_MODE

%%

 /* Ignore whitespace */
[ \t\r\n]+        ;

<<EOF>>           yyterminate();
"//".*$           ; /* C++-style comment. */

"map"             return TOKEN_MAP;
"clear"           return TOKEN_CLEAR;

"levelname"       return TOKEN_LEVELNAME;
"label"           return TOKEN_LABEL;
"author"          return TOKEN_AUTHOR;
"levelpic"        return TOKEN_LEVELPIC;
"next"            return TOKEN_NEXT;
"nextsecret"      return TOKEN_NEXTSECRET;
"skytexture"      return TOKEN_SKYTEXTURE;
"music"           return TOKEN_MUSIC;
"exitpic"         return TOKEN_EXITPIC;
"enterpic"        return TOKEN_ENTERPIC;
"partime"         return TOKEN_PARTIME;
"endgame"         return TOKEN_ENDGAME;
"endpic"          return TOKEN_ENDPIC;
"endbunny"        return TOKEN_ENDBUNNY;
"endpalette"      return TOKEN_ENDPALETTE;
"endcast"         return TOKEN_ENDCAST;
"nointermission"  return TOKEN_NOINTERMISSION;
"intertext"       return TOKEN_INTERTEXT;
"intertextsecret" return TOKEN_INTERTEXTSECRET;
"interbackdrop"   return TOKEN_INTERBACKDROP;
"intermusic"      return TOKEN_INTERMUSIC;
"episode"         return TOKEN_EPISODE;
"bossaction"      return TOKEN_BOSSACTION;
"jumping"         return TOKEN_JUMPING;
"crouching"       return TOKEN_CROUCHING;
"freeaim"         return TOKEN_FREEAIM;

E{decimal}M{decimal} {
	if (!ParseMapNameEXMX(&yylval->map, yytext))
		return UMAPINFO_error;

	return TOKEN_MAPNAME;
}

MAP{decimal} {
	if (!ParseMapNameMAPXX(&yylval->map, yytext))
		return UMAPINFO_error;

	return TOKEN_MAPNAME;
}

 /* thingtype. This is absolutely the worst thing about the UMAPINFO standard. */
DoomPlayer {
	yylval->unsigned_long = 0;
	return TOKEN_THINGTYPE;
}

ZombieMan {
	yylval->unsigned_long = 1;
	return TOKEN_THINGTYPE;
}

ShotgunGuy {
	yylval->unsigned_long = 2;
	return TOKEN_THINGTYPE;
}

Archvile {
	yylval->unsigned_long = 3;
	return TOKEN_THINGTYPE;
}

ArchvileFire {
	yylval->unsigned_long = 4;
	return TOKEN_THINGTYPE;
}

Revenant {
	yylval->unsigned_long = 5;
	return TOKEN_THINGTYPE;
}

RevenantTracer {
	yylval->unsigned_long = 6;
	return TOKEN_THINGTYPE;
}

RevenantTracerSmoke {
	yylval->unsigned_long = 7;
	return TOKEN_THINGTYPE;
}

Fatso {
	yylval->unsigned_long = 8;
	return TOKEN_THINGTYPE;
}

FatShot {
	yylval->unsigned_long = 9;
	return TOKEN_THINGTYPE;
}

ChaingunGuy {
	yylval->unsigned_long = 10;
	return TOKEN_THINGTYPE;
}

DoomImp {
	yylval->unsigned_long = 11;
	return TOKEN_THINGTYPE;
}

Demon {
	yylval->unsigned_long = 12;
	return TOKEN_THINGTYPE;
}

Spectre {
	yylval->unsigned_long = 13;
	return TOKEN_THINGTYPE;
}

Cacodemon {
	yylval->unsigned_long = 14;
	return TOKEN_THINGTYPE;
}

BaronOfHell {
	yylval->unsigned_long = 15;
	return TOKEN_THINGTYPE;
}

BaronBall {
	yylval->unsigned_long = 16;
	return TOKEN_THINGTYPE;
}

HellKnight {
	yylval->unsigned_long = 17;
	return TOKEN_THINGTYPE;
}

LostSoul {
	yylval->unsigned_long = 18;
	return TOKEN_THINGTYPE;
}

SpiderMastermind {
	yylval->unsigned_long = 19;
	return TOKEN_THINGTYPE;
}

Arachnotron {
	yylval->unsigned_long = 20;
	return TOKEN_THINGTYPE;
}

Cyberdemon {
	yylval->unsigned_long = 21;
	return TOKEN_THINGTYPE;
}

PainElemental {
	yylval->unsigned_long = 22;
	return TOKEN_THINGTYPE;
}

WolfensteinSS {
	yylval->unsigned_long = 23;
	return TOKEN_THINGTYPE;
}

CommanderKeen {
	yylval->unsigned_long = 24;
	return TOKEN_THINGTYPE;
}

BossBrain {
	yylval->unsigned_long = 25;
	return TOKEN_THINGTYPE;
}

BossEye {
	yylval->unsigned_long = 26;
	return TOKEN_THINGTYPE;
}

BossTarget {
	yylval->unsigned_long = 27;
	return TOKEN_THINGTYPE;
}

SpawnShot {
	yylval->unsigned_long = 28;
	return TOKEN_THINGTYPE;
}

SpawnFire {
	yylval->unsigned_long = 29;
	return TOKEN_THINGTYPE;
}

ExplosiveBarrel {
	yylval->unsigned_long = 30;
	return TOKEN_THINGTYPE;
}

DoomImpBall {
	yylval->unsigned_long = 31;
	return TOKEN_THINGTYPE;
}

CacodemonBall {
	yylval->unsigned_long = 32;
	return TOKEN_THINGTYPE;
}

Rocket {
	yylval->unsigned_long = 33;
	return TOKEN_THINGTYPE;
}

PlasmaBall {
	yylval->unsigned_long = 34;
	return TOKEN_THINGTYPE;
}

BFGBall {
	yylval->unsigned_long = 35;
	return TOKEN_THINGTYPE;
}

ArachnotronPlasma {
	yylval->unsigned_long = 36;
	return TOKEN_THINGTYPE;
}

BulletPuff {
	yylval->unsigned_long = 37;
	return TOKEN_THINGTYPE;
}

Blood {
	yylval->unsigned_long = 38;
	return TOKEN_THINGTYPE;
}

TeleportFog {
	yylval->unsigned_long = 39;
	return TOKEN_THINGTYPE;
}

ItemFog {
	yylval->unsigned_long = 40;
	return TOKEN_THINGTYPE;
}

TeleportDest {
	yylval->unsigned_long = 41;
	return TOKEN_THINGTYPE;
}

BFGExtra {
	yylval->unsigned_long = 42;
	return TOKEN_THINGTYPE;
}

GreenArmor {
	yylval->unsigned_long = 43;
	return TOKEN_THINGTYPE;
}

BlueArmor {
	yylval->unsigned_long = 44;
	return TOKEN_THINGTYPE;
}

HealthBonus {
	yylval->unsigned_long = 45;
	return TOKEN_THINGTYPE;
}

ArmorBonus {
	yylval->unsigned_long = 46;
	return TOKEN_THINGTYPE;
}

BlueCard {
	yylval->unsigned_long = 47;
	return TOKEN_THINGTYPE;
}

RedCard {
	yylval->unsigned_long = 48;
	return TOKEN_THINGTYPE;
}

YellowCard {
	yylval->unsigned_long = 49;
	return TOKEN_THINGTYPE;
}

YellowSkull {
	yylval->unsigned_long = 50;
	return TOKEN_THINGTYPE;
}

RedSkull {
	yylval->unsigned_long = 51;
	return TOKEN_THINGTYPE;
}

BlueSkull {
	yylval->unsigned_long = 52;
	return TOKEN_THINGTYPE;
}

Stimpack {
	yylval->unsigned_long = 53;
	return TOKEN_THINGTYPE;
}

Medikit {
	yylval->unsigned_long = 54;
	return TOKEN_THINGTYPE;
}

Soulsphere {
	yylval->unsigned_long = 55;
	return TOKEN_THINGTYPE;
}

InvulnerabilitySphere {
	yylval->unsigned_long = 56;
	return TOKEN_THINGTYPE;
}

Berserk {
	yylval->unsigned_long = 57;
	return TOKEN_THINGTYPE;
}

BlurSphere {
	yylval->unsigned_long = 58;
	return TOKEN_THINGTYPE;
}

RadSuit {
	yylval->unsigned_long = 59;
	return TOKEN_THINGTYPE;
}

Allmap {
	yylval->unsigned_long = 60;
	return TOKEN_THINGTYPE;
}

Infrared {
	yylval->unsigned_long = 61;
	return TOKEN_THINGTYPE;
}

Megasphere {
	yylval->unsigned_long = 62;
	return TOKEN_THINGTYPE;
}

Clip {
	yylval->unsigned_long = 63;
	return TOKEN_THINGTYPE;
}

ClipBox {
	yylval->unsigned_long = 64;
	return TOKEN_THINGTYPE;
}

RocketAmmo {
	yylval->unsigned_long = 65;
	return TOKEN_THINGTYPE;
}

RocketBox {
	yylval->unsigned_long = 66;
	return TOKEN_THINGTYPE;
}

Cell {
	yylval->unsigned_long = 67;
	return TOKEN_THINGTYPE;
}

CellPack {
	yylval->unsigned_long = 68;
	return TOKEN_THINGTYPE;
}

Shell {
	yylval->unsigned_long = 69;
	return TOKEN_THINGTYPE;
}

ShellBox {
	yylval->unsigned_long = 70;
	return TOKEN_THINGTYPE;
}

Backpack {
	yylval->unsigned_long = 71;
	return TOKEN_THINGTYPE;
}

BFG9000 {
	yylval->unsigned_long = 72;
	return TOKEN_THINGTYPE;
}

Chaingun {
	yylval->unsigned_long = 73;
	return TOKEN_THINGTYPE;
}

Chainsaw {
	yylval->unsigned_long = 74;
	return TOKEN_THINGTYPE;
}

RocketLauncher {
	yylval->unsigned_long = 75;
	return TOKEN_THINGTYPE;
}

PlasmaRifle {
	yylval->unsigned_long = 76;
	return TOKEN_THINGTYPE;
}

Shotgun {
	yylval->unsigned_long = 77;
	return TOKEN_THINGTYPE;
}

SuperShotgun {
	yylval->unsigned_long = 78;
	return TOKEN_THINGTYPE;
}

TechLamp {
	yylval->unsigned_long = 79;
	return TOKEN_THINGTYPE;
}

TechLamp2 {
	yylval->unsigned_long = 80;
	return TOKEN_THINGTYPE;
}

Column {
	yylval->unsigned_long = 81;
	return TOKEN_THINGTYPE;
}

TallGreenColumn {
	yylval->unsigned_long = 82;
	return TOKEN_THINGTYPE;
}

ShortGreenColumn {
	yylval->unsigned_long = 83;
	return TOKEN_THINGTYPE;
}

TallRedColumn {
	yylval->unsigned_long = 84;
	return TOKEN_THINGTYPE;
}

ShortRedColumn {
	yylval->unsigned_long = 85;
	return TOKEN_THINGTYPE;
}

SkullColumn {
	yylval->unsigned_long = 86;
	return TOKEN_THINGTYPE;
}

HeartColumn {
	yylval->unsigned_long = 87;
	return TOKEN_THINGTYPE;
}

EvilEye {
	yylval->unsigned_long = 88;
	return TOKEN_THINGTYPE;
}

FloatingSkull {
	yylval->unsigned_long = 89;
	return TOKEN_THINGTYPE;
}

TorchTree {
	yylval->unsigned_long = 90;
	return TOKEN_THINGTYPE;
}

BlueTorch {
	yylval->unsigned_long = 91;
	return TOKEN_THINGTYPE;
}

GreenTorch {
	yylval->unsigned_long = 92;
	return TOKEN_THINGTYPE;
}

RedTorch {
	yylval->unsigned_long = 93;
	return TOKEN_THINGTYPE;
}

ShortBlueTorch {
	yylval->unsigned_long = 94;
	return TOKEN_THINGTYPE;
}

ShortGreenTorch {
	yylval->unsigned_long = 95;
	return TOKEN_THINGTYPE;
}

ShortRedTorch {
	yylval->unsigned_long = 96;
	return TOKEN_THINGTYPE;
}

Stalagtite {
	yylval->unsigned_long = 97;
	return TOKEN_THINGTYPE;
}

TechPillar {
	yylval->unsigned_long = 98;
	return TOKEN_THINGTYPE;
}

CandleStick {
	yylval->unsigned_long = 99;
	return TOKEN_THINGTYPE;
}

Candelabra {
	yylval->unsigned_long = 100;
	return TOKEN_THINGTYPE;
}

BloodyTwitch {
	yylval->unsigned_long = 101;
	return TOKEN_THINGTYPE;
}

Meat2 {
	yylval->unsigned_long = 102;
	return TOKEN_THINGTYPE;
}

Meat3 {
	yylval->unsigned_long = 103;
	return TOKEN_THINGTYPE;
}

Meat4 {
	yylval->unsigned_long = 104;
	return TOKEN_THINGTYPE;
}

Meat5 {
	yylval->unsigned_long = 105;
	return TOKEN_THINGTYPE;
}

NonsolidMeat2 {
	yylval->unsigned_long = 106;
	return TOKEN_THINGTYPE;
}

NonsolidMeat4 {
	yylval->unsigned_long = 107;
	return TOKEN_THINGTYPE;
}

NonsolidMeat3 {
	yylval->unsigned_long = 108;
	return TOKEN_THINGTYPE;
}

NonsolidMeat5 {
	yylval->unsigned_long = 109;
	return TOKEN_THINGTYPE;
}

NonsolidTwitch {
	yylval->unsigned_long = 110;
	return TOKEN_THINGTYPE;
}

DeadCacodemon {
	yylval->unsigned_long = 111;
	return TOKEN_THINGTYPE;
}

DeadMarine {
	yylval->unsigned_long = 112;
	return TOKEN_THINGTYPE;
}

DeadZombieMan {
	yylval->unsigned_long = 113;
	return TOKEN_THINGTYPE;
}

DeadDemon {
	yylval->unsigned_long = 114;
	return TOKEN_THINGTYPE;
}

DeadLostSoul {
	yylval->unsigned_long = 115;
	return TOKEN_THINGTYPE;
}

DeadDoomImp {
	yylval->unsigned_long = 116;
	return TOKEN_THINGTYPE;
}

DeadShotgunGuy {
	yylval->unsigned_long = 117;
	return TOKEN_THINGTYPE;
}

GibbedMarine {
	yylval->unsigned_long = 118;
	return TOKEN_THINGTYPE;
}

GibbedMarineExtra {
	yylval->unsigned_long = 119;
	return TOKEN_THINGTYPE;
}

HeadsOnAStick {
	yylval->unsigned_long = 120;
	return TOKEN_THINGTYPE;
}

Gibs {
	yylval->unsigned_long = 121;
	return TOKEN_THINGTYPE;
}

HeadOnAStick {
	yylval->unsigned_long = 122;
	return TOKEN_THINGTYPE;
}

HeadCandles {
	yylval->unsigned_long = 123;
	return TOKEN_THINGTYPE;
}

DeadStick {
	yylval->unsigned_long = 124;
	return TOKEN_THINGTYPE;
}

LiveStick {
	yylval->unsigned_long = 125;
	return TOKEN_THINGTYPE;
}

BigTree {
	yylval->unsigned_long = 126;
	return TOKEN_THINGTYPE;
}

BurningBarrel {
	yylval->unsigned_long = 127;
	return TOKEN_THINGTYPE;
}

HangNoGuts {
	yylval->unsigned_long = 128;
	return TOKEN_THINGTYPE;
}

HangBNoBrain {
	yylval->unsigned_long = 129;
	return TOKEN_THINGTYPE;
}

HangTLookingDown {
	yylval->unsigned_long = 130;
	return TOKEN_THINGTYPE;
}

HangTSkull {
	yylval->unsigned_long = 131;
	return TOKEN_THINGTYPE;
}

HangTLookingUp {
	yylval->unsigned_long = 132;
	return TOKEN_THINGTYPE;
}

HangTNoBrain {
	yylval->unsigned_long = 133;
	return TOKEN_THINGTYPE;
}

ColonGibs {
	yylval->unsigned_long = 134;
	return TOKEN_THINGTYPE;
}

SmallBloodPool {
	yylval->unsigned_long = 135;
	return TOKEN_THINGTYPE;
}

BrainStem {
	yylval->unsigned_long = 136;
	return TOKEN_THINGTYPE;
}

PointPusher {
	yylval->unsigned_long = 137;
	return TOKEN_THINGTYPE;
}

PointPuller {
	yylval->unsigned_long = 138;
	return TOKEN_THINGTYPE;
}

MBFHelperDog {
	yylval->unsigned_long = 139;
	return TOKEN_THINGTYPE;
}

PlasmaBall1 {
	yylval->unsigned_long = 140;
	return TOKEN_THINGTYPE;
}

PlasmaBall2 {
	yylval->unsigned_long = 141;
	return TOKEN_THINGTYPE;
}

EvilSceptre {
	yylval->unsigned_long = 142;
	return TOKEN_THINGTYPE;
}

UnholyBible {
	yylval->unsigned_long = 143;
	return TOKEN_THINGTYPE;
}

MusicChanger {
	yylval->unsigned_long = 144;
	return TOKEN_THINGTYPE;
}

Deh_Actor_{decimal} {
	if (!ParseNumber(&yylval->unsigned_long, yytext + 10, yyleng - 10, 10))
		return UMAPINFO_error;

	return TOKEN_THINGTYPE;	
}

 /* Requirement. */
"disallow" {
	yylval->requirement = REQUIREMENT_DISALLOW;
	return TOKEN_REQUIREMENT;
}

"allow" {
	yylval->requirement = REQUIREMENT_ALLOW;
	return TOKEN_REQUIREMENT;
}

"require" {
	yylval->requirement = REQUIREMENT_REQUIRE;
	return TOKEN_REQUIREMENT;
}

 /* Boolean. */
"true" {
	yylval->boolean = cc_true;
	return TOKEN_BOOLEAN;
}

"false" {
	yylval->boolean = cc_false;
	return TOKEN_BOOLEAN;
}

 /* Decimal number. */
{decimal} {
	if (!ParseNumber(&yylval->unsigned_long, yytext, yyleng, 10))
		return UMAPINFO_error;

	return TOKEN_NUMBER;
}

 /* Generic identifier. */
[0-9a-z_]+ {
	return TOKEN_IDENTIFIER;
}

 /* String. */
\" {
	/* Begin string. */
	BEGIN(STRING_MODE); 
	String_CreateBlank(&yylval->string);
}

<STRING_MODE>{
	\"      {
		/* End string. */
		BEGIN(INITIAL);
		return TOKEN_STRING; 
	}

	/* Proper escape characters. */
	\\n  { String_AppendCharacter(&yylval->string, '\n'); }
	\\t  { String_AppendCharacter(&yylval->string, '\t'); }
	\\r  { String_AppendCharacter(&yylval->string, '\r'); }
	\\b  { String_AppendCharacter(&yylval->string, '\b'); }
	\\f  { String_AppendCharacter(&yylval->string, '\f'); }
	\\\" { String_AppendCharacter(&yylval->string, '\"'); }
	\\\\ { String_AppendCharacter(&yylval->string, '\\'); }

	/* Fallback for redundantly escaped characters (for instance, '\a' to 'a'). */
	\\(.|\n) {
		String_AppendCharacter(&yylval->string, yytext[1]); 
	}

	/* Regular characters. */
	[^\\\"]+ {
		StringView string;
		StringView_Create(&string, yytext, yyleng);
		String_AppendView(&yylval->string, &string);
	}
}

 /* ANSI C comments. */
"/*" {
	char character = '\0', last_character;

	do
	{
		last_character = character;
#ifdef __cplusplus
		character = yyinput(yyscanner);
#else
		character = input(yyscanner);
#endif
	} while  (last_character != '*' || character != '/');
}

 /* Make Bison signal a syntax error for unrecognised symbols */
.       return yytext[0];

%%
