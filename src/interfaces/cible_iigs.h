/* cible_iigs.h — cible Apple IIGS, ORCA/C 2.2.1
   EXI: —  VM: —  IV: —
   IMP: IMP-0286 (en-tête de cible, inventaire C-01 à C-03),
        IMP-0143 (profils de compilation dev et cible)
   Tests: Construction §11

   N'est inclus que par cible.h. LSE_PROFIL_DEV est défini par build/Makefile
   (cc=-dLSE_PROFIL_DEV=1) lorsque PROFIL=dev. Tout exécutable destiné à
   l'Apple IIGS ou à une livraison est construit avec le profil `cible`. */

#ifndef LSE_CIBLE_IIGS_H
#define LSE_CIBLE_IIGS_H

#ifdef LSE_PROFIL_DEV
#pragma debug 43   /* bits 0+1+3+5 : + débogage source-level (Golden Gate -g) */
#else
#pragma debug 1    /* bit 0 : contrôle du débordement de pile */
#pragma optimize 7 /* bits 0+1+2 : code intermédiaire, judas 65816, registres */
#endif

/* Extensions d'ORCA/C (bit 0 de #pragma extensions, mis par défaut) ;
   vérifiées le 2026-11-26 : _Pragma("noroot") ne produit aucun .root, et un
   segment désigné par la macro figure dans l'objet. */
#define LSE_NOROOT        _Pragma("noroot")
#define LSE_SEGMENT(nom)  segment nom;

/* ORCA/C n'insère aucun bourrage dans une structure (RCI-M §2). */
#define LSE_PACKE

#define LSE_CIBLE_IIGS    1

/* Réel intermédiaire des opérations entre réels (IMP-0286, inventaire R-02) :
   le format étendu de SANE, 64 bits de mantisse. */
typedef long double ReelLarge;
#define LSE_REEL_LARGE_SANE 1

/* Plafonds physiques des tables du noyau (IMP-0286, inventaire L-10, L-11) :
   les mêmes sur les deux cibles, pour un même comportement (C 108, EX 03) et
   des fichiers-programmes échangeables. Sur l'Apple IIGS, chaque table tient
   dans les 64 Kio d'un tableau en modèle small (vérifié par les modules). */
#define LSE_SYMBOLES_MAX    6553u    /* entrées de 10 octets (IMP-0104) */
#define LSE_CONSTANTES_MAX  21845u   /* entrées de 3 octets (IMP-0104) */
#define LSE_PILE_MAX        9362u    /* éléments de 7 octets (IMP-0145) */
#define LSE_CASES_MAX       13107u   /* cases de 5 octets (IMP-0179) */

#endif
