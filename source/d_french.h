/******************************************************************************

   Copyright (C) 1993-1996 by id Software, Inc.

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License
   as published by the Free Software Foundation; either version 3
   of the License, or (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   DESCRIPTION:
        Printed strings, french translation.

******************************************************************************/


#ifndef __D_FRENCH__
#define __D_FRENCH__

/* D_Main.C */
#define D_DEVSTR        "MODE DEVELOPPEMENT ON.\n"
#define D_CDROM         "VERSION CD-ROM: DEFAULT.CFG DANS C:\\DOOMDATA\n"

/*      M_Menu.C */
#define PRESSKEY        "APPUYEZ SUR UNE TOUCHE."
#define PRESSYN         "APPUYEZ SUR Y OU N"
#define QUITMSG         "VOUS VOULEZ VRAIMENT\nQUITTER CE SUPER JEU?"
#define LOADNET         "VOUS NE POUVEZ PAS CHARGER\nUN JEU EN RESEAU!\n\n"PRESSKEY
#define QLOADNET        "CHARGEMENT RAPIDE INTERDIT EN RESEAU!\n\n"PRESSKEY
#define QSAVESPOT       "VOUS N'AVEZ PAS CHOISI UN EMPLACEMENT!\n\n"PRESSKEY
#define SAVEDEAD        "VOUS NE POUVEZ PAS SAUVER SI VOUS NE JOUEZ PAS!\n\n"PRESSKEY
#define QSPROMPT        "SAUVEGARDE RAPIDE DANS LE FICHIER \n\n'%s'?\n\n"PRESSYN
#define QLPROMPT        "VOULEZ-VOUS CHARGER LA SAUVEGARDE\n\n'%s'?\n\n"PRESSYN
#define NEWGAME         "VOUS NE POUVEZ PAS LANCER\nUN NOUVEAU JEU SUR RESEAU.\n\n"PRESSKEY
#define NIGHTMARE       "VOUS CONFIRMEZ? CE NIVEAU EST\nVRAIMENT IMPITOYABLE!\n\n"PRESSYN
#define SWSTRING        "CECI EST UNE VERSION SHAREWARE DE DOOM.\n\nVOUS DEVRIEZ COMMANDER LA TRILOGIE COMPLETE.\n\n"PRESSKEY
#define MSGOFF          "MESSAGES OFF"
#define MSGON           "MESSAGES ON"
#define NETEND          "VOUS NE POUVEZ PAS METTRE FIN A UN JEU SUR RESEAU!\n\n"PRESSKEY
#define ENDGAME         "VOUS VOULEZ VRAIMENT METTRE FIN AU JEU?\n\n"PRESSYN

#define DOSY            "(APPUYEZ SUR Y POUR REVENIR AU OS.)"

#define DETAILHI        "GRAPHISMES MAXIMUM "
#define DETAILLO        "GRAPHISMES MINIMUM "
#define GAMMALVL0       "CORRECTION GAMMA OFF"
#define GAMMALVL1       "CORRECTION GAMMA NIVEAU 1"
#define GAMMALVL2       "CORRECTION GAMMA NIVEAU 2"
#define GAMMALVL3       "CORRECTION GAMMA NIVEAU 3"
#define GAMMALVL4       "CORRECTION GAMMA NIVEAU 4"
#define EMPTYSTRING     "EMPLACEMENT VIDE"

/*      P_inter.C */
#define GOTARMOR        "ARMURE RECUPEREE."
#define GOTMEGA         "MEGA-ARMURE RECUPEREE!"
#define GOTHTHBONUS     "BONUS DE SANTE RECUPERE."
#define GOTARMBONUS     "BONUS D'ARMURE RECUPERE."
#define GOTSTIM         "STIMPACK RECUPERE."
#define GOTMEDINEED     "MEDIKIT RECUPERE. VOUS EN AVEZ VRAIMENT BESOIN!"
#define GOTMEDIKIT      "MEDIKIT RECUPERE."
#define GOTSUPER        "SUPERCHARGE!"

#define GOTBLUECARD     "CARTE MAGNETIQUE BLEUE RECUPEREE."
#define GOTYELWCARD     "CARTE MAGNETIQUE JAUNE RECUPEREE."
#define GOTREDCARD      "CARTE MAGNETIQUE ROUGE RECUPEREE."
#define GOTBLUESKUL     "CLEF CRANE BLEUE RECUPEREE."
#define GOTYELWSKUL     "CLEF CRANE JAUNE RECUPEREE."
#define GOTREDSKULL     "CLEF CRANE ROUGE RECUPEREE."

#define GOTINVUL        "INVULNERABILITE!"
#define GOTBERSERK      "BERSERK!"
#define GOTINVIS        "INVISIBILITE PARTIELLE "
#define GOTSUIT         "COMBINAISON ANTI-RADIATIONS "
#define GOTMAP          "CARTE INFORMATIQUE "
#define GOTVISOR        "VISEUR A AMPLIFICATION DE LUMIERE "
#define GOTMSPHERE      "MEGASPHERE!"

#define GOTCLIP         "CHARGEUR RECUPERE."
#define GOTCLIPBOX      "BOITE DE BALLES RECUPEREE."
#define GOTROCKET       "ROQUETTE RECUPEREE."
#define GOT2ROCKETS     "2 ROQUETTES RECUPEREES."
#define GOTROCKBOX      "CAISSE DE ROQUETTES RECUPEREE."
#define GOTCELL         "CELLULE D'ENERGIE RECUPEREE."
#define GOTCELLBOX      "PACK DE CELLULES D'ENERGIE RECUPERE."
#define GOT4SHELLS      "4 CARTOUCHES RECUPEREES."
#define GOT8SHELLS      "8 CARTOUCHES RECUPEREES."
#define GOTSHELLBOX     "BOITE DE CARTOUCHES RECUPEREE."
#define GOTBACKPACK     "SAC PLEIN DE MUNITIONS RECUPERE!"

#define GOTBFG9000      "VOUS AVEZ UN BFG9000!  OH, OUI!"
#define GOTCHAINGUN     "VOUS AVEZ LA MITRAILLEUSE!"
#define GOTCHAINSAW     "UNE TRONCONNEUSE!"
#define GOTLAUNCHER     "VOUS AVEZ UN LANCE-ROQUETTES!"
#define GOTPLASMA       "VOUS AVEZ UN FUSIL A PLASMA!"
#define GOTSHOTGUN      "VOUS AVEZ UN FUSIL!"
#define GOTSHOTGUN2     "VOUS AVEZ UN SUPER FUSIL!"

#define SECRETFOUND     "SECRET TROUVE!"

/* P_Doors.C */
#define PD_BLUEO        "IL VOUS FAUT UNE CLEF BLEUE"
#define PD_REDO         "IL VOUS FAUT UNE CLEF ROUGE"
#define PD_YELLOWO      "IL VOUS FAUT UNE CLEF JAUNE"
#define PD_BLUEK        PD_BLUEO
#define PD_REDK         PD_REDO
#define PD_YELLOWK      PD_YELLOWO

/*      G_game.C */
#define GGSAVED         "JEU SAUVEGARDE."

/*      HU_stuff.C */
#define HUSTR_MSGU      "[MESSAGE NON ENVOYE]"


#define HUSTR_CHATMACRO1        "JE SUIS PRET A LEUR EN FAIRE BAVER!"
#define HUSTR_CHATMACRO2        "JE VAIS BIEN."
#define HUSTR_CHATMACRO3        "JE N'AI PAS L'AIR EN FORME!"
#define HUSTR_CHATMACRO4        "AU SECOURS!"
#define HUSTR_CHATMACRO5        "TU CRAINS!"
#define HUSTR_CHATMACRO6        "LA PROCHAINE FOIS, MINABLE..."
#define HUSTR_CHATMACRO7        "VIENS ICI!"
#define HUSTR_CHATMACRO8        "JE VAIS M'EN OCCUPER."
#define HUSTR_CHATMACRO9        "OUI"
#define HUSTR_CHATMACRO0        "NON"

#define HUSTR_TALKTOSELF1       "VOUS PARLEZ TOUT SEUL "
#define HUSTR_TALKTOSELF2       "QUI EST LA?"
#define HUSTR_TALKTOSELF3       "VOUS VOUS FAITES PEUR "
#define HUSTR_TALKTOSELF4       "VOUS COMMENCEZ A DELIRER "
#define HUSTR_TALKTOSELF5       "VOUS ETES LARGUE..."

#define HUSTR_MESSAGESENT       "[MESSAGE ENVOYE]"

/* The following should NOT be changed unless it seems */
/* just AWFULLY necessary */

#define HUSTR_PLRGREEN          "VERT: "
#define HUSTR_PLRINDIGO         "INDIGO: "
#define HUSTR_PLRBROWN          "BRUN: "
#define HUSTR_PLRRED            "ROUGE: "

#define HUSTR_KEYGREEN          'g'     /* french key should be "V" */
#define HUSTR_KEYINDIGO         'i'
#define HUSTR_KEYBROWN          'b'
#define HUSTR_KEYRED            'r'

/*      AM_map.C */

#define AMSTR_FOLLOWON          "MODE POURSUITE ON"
#define AMSTR_FOLLOWOFF         "MODE POURSUITE OFF"

#define AMSTR_GRIDON            "GRILLE ON"
#define AMSTR_GRIDOFF           "GRILLE OFF"

#define AMSTR_MARKEDSPOT        "REPERE MARQUE "
#define AMSTR_MARKSCLEARED      "REPERES EFFACES "

/*      ST_stuff.C */

#define STSTR_MUS               "CHANGEMENT DE MUSIQUE "
#define STSTR_NOMUS             "IMPOSSIBLE SELECTION"
#define STSTR_DQDON             "INVULNERABILITE ON "
#define STSTR_DQDOFF            "INVULNERABILITE OFF"

#define STSTR_KFAADDED          "ARMEMENT MAXIMUM! "
#define STSTR_FAADDED           "ARMES (SAUF CLEFS) AJOUTEES"

#define STSTR_NCON              "BARRIERES ON"
#define STSTR_NCOFF             "BARRIERES OFF"

#define STSTR_BEHOLD            " inVuln, Str, Inviso, Rad, Allmap, or Lite-amp"
#define STSTR_BEHOLDX           "AMELIORATION ACTIVEE"

#define STSTR_CHOPPERS          "... DOESN'T SUCK - GM"
#define STSTR_CLEV              "CHANGEMENT DE NIVEAU..."

/* Character cast strings F_FINALE.C */
#define CC_ZOMBIE       "ZOMBIE"
#define CC_SHOTGUN      "TYPE AU FUSIL"
#define CC_HEAVY        "MEC SUPER-ARME"
#define CC_IMP          "DIABLOTIN"
#define CC_DEMON        "DEMON"
#define CC_LOST         "AME PERDUE"
#define CC_CACO         "CACODEMON"
#define CC_HELL         "CHEVALIER DE L'ENFER"
#define CC_BARON        "BARON DE L'ENFER"
#define CC_ARACH        "ARACHNOTRON"
#define CC_PAIN         "ELEMENTAIRE DE LA DOULEUR"
#define CC_REVEN        "REVENANT"
#define CC_MANCU        "MANCUBUS"
#define CC_ARCH         "ARCHI-INFAME"
#define CC_SPIDER       "L'ARAIGNEE CERVEAU"
#define CC_CYBER        "LE CYBERDEMON"
#define CC_HERO         "NOTRE HEROS"



#endif


