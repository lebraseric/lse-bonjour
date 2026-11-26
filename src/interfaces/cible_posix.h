/* cible_posix.h — cible POSIX (macOS, Linux), compilateur C de l'hôte
   EXI: —  VM: —  IV: —
   IMP: IMP-0286 (en-tête de cible, inventaire C-01 à C-03)
   Tests: suites compilées en natif (étape 3 d'IMP-0286)

   N'est inclus que par cible.h. Options de compilation attendues :
   -std=c17 -pedantic -funsigned-char (inventaire T-07, B-05). */

#ifndef LSE_CIBLE_POSIX_H
#define LSE_CIBLE_POSIX_H

/* Ni segment ni segment racine sur cette cible. */
#define LSE_NOROOT
#define LSE_SEGMENT(nom)

#endif
