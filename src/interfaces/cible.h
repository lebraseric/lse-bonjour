/* cible.h — en-tête commun de cible
   EXI: —  VM: —  IV: —
   IMP: IMP-0286 (deux cibles, un seul noyau ; inventaire de portabilité,
        points C-01 à C-03, T-07), IMP-0143 (profils de compilation)
   Tests: toutes les suites (inclus par chaque module du noyau)

   Inclus par chaque module du noyau, avant toute déclaration `LSE_SEGMENT`.
   Il choisit l'en-tête de la cible, qui définit :
     LSE_NOROOT          le module ne porte pas de segment racine ;
     LSE_SEGMENT(nom)    le code qui suit va dans le segment `nom` ;
   ainsi que les réglages de compilation propres à la cible. Il porte les
   gardes du noyau, vérifiées à la compilation sur chaque cible.

   ORCA/C résout un #include relatif depuis le répertoire courant, y compris
   dans un en-tête (Construction §6) : les inclusions ci-dessous s'écrivent
   depuis la racine du dépôt, forme valable depuis tout répertoire de
   compilation et, pour le compilateur de l'hôte, depuis ce répertoire. */

#ifndef LSE_CIBLE_H
#define LSE_CIBLE_H

#include <float.h>
#include <limits.h>

#ifdef __ORCAC__
#include "../../src/interfaces/cible_iigs.h"
#else
#include "../../src/interfaces/cible_posix.h"
#endif

/* T-07 : le noyau suppose `char` non signé, comme ORCA/C. L'hôte compile
   avec -funsigned-char ; sans l'option, la compilation échoue ici. */
_Static_assert(CHAR_MIN == 0, "char doit etre non signe (-funsigned-char)");

/* T-01 : un réel L.S.E. est un float IEEE simple précision de 4 octets,
   rangé tel quel dans RCI-M, RCI-S et les fichiers-données (IMP-0184). */
_Static_assert(sizeof(float) == 4, "float de 4 octets");
_Static_assert(FLT_RADIX == 2 && FLT_MANT_DIG == 24 && FLT_MAX_EXP == 128,
               "float IEEE simple precision");

#endif
