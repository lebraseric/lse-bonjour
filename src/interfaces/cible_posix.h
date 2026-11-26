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

/* Structure sans bourrage, quand sa taille doit être celle de l'Apple IIGS
   (en-tête de bloc du gestionnaire d'objets, IMP-0286, L-12). */
#define LSE_PACKE         __attribute__((packed))

#define LSE_CIBLE_IIGS    0

/* Réel intermédiaire des opérations entre réels (IMP-0286, inventaire R-02) :
   le double IEEE, 53 bits de mantisse ; le format de long double varie d'un
   système POSIX à l'autre et n'est pas employé. */
typedef double ReelLarge;
#define LSE_REEL_LARGE_SANE 0

/* Plafonds physiques des tables du noyau (IMP-0286, inventaire L-10, L-11) :
   les mêmes sur les deux cibles, pour un même comportement (C 108, EX 03) et
   des fichiers-programmes échangeables. Valeurs de l'Apple IIGS ;
   les entrées ont ici une autre taille, sans conséquence. */
#define LSE_SYMBOLES_MAX    6553u    /* IMP-0104 */
#define LSE_CONSTANTES_MAX  21845u   /* IMP-0104 */
#define LSE_PILE_MAX        9362u    /* IMP-0145 */
#define LSE_CASES_MAX       13107u   /* IMP-0179 */

/* T-08 : les réels sont rangés dans leur image native, petit-boutiste
   (IMP-0184) ; une cible gros-boutiste est exclue. */
_Static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__, "cible petit-boutiste exigee");

#endif
