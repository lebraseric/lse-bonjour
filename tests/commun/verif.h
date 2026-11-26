/* verif.h — macros de vérification des suites de tests
   IMP: IMP-0192 (suites sous Golden Gate ; nombre d'échecs = code de sortie)

   Emploi, dans le seul fichier d'une suite (celui qui contient main) :

       #include "../commun/verif.h"
       int main(void)
       {
           VERIF_DEBUT("nom de la suite");
           VERIFIER(expression);
           VERIFIER_EGAL(attendu, obtenu);
           VERIF_FIN();
       }

   stdio.h n'est employé que dans tests/, jamais dans src/noyau/.
   Les valeurs comparées par VERIFIER_EGAL sont converties en long. */

#ifndef LSE_VERIF_H
#define LSE_VERIF_H

#include <stdio.h>

static unsigned int verif_nb_controles = 0;
static unsigned int verif_nb_echecs = 0;
static const char *verif_nom_suite = "";

#define VERIF_DEBUT(nom)                                                   \
    do {                                                                   \
        verif_nom_suite = (nom);                                           \
        printf("SUITE %s\n", verif_nom_suite);                             \
    } while (0)

#define VERIFIER(expr)                                                     \
    do {                                                                   \
        verif_nb_controles++;                                              \
        if (!(expr)) {                                                     \
            verif_nb_echecs++;                                             \
            printf("  ECHEC %s:%d : %s\n", __FILE__, __LINE__, #expr);     \
        }                                                                  \
    } while (0)

#define VERIFIER_EGAL(attendu, obtenu)                                     \
    do {                                                                   \
        long verif_a = (long) (attendu);                                   \
        long verif_o = (long) (obtenu);                                    \
        verif_nb_controles++;                                              \
        if (verif_a != verif_o) {                                          \
            verif_nb_echecs++;                                             \
            printf("  ECHEC %s:%d : %s = %ld, attendu %ld\n",              \
                   __FILE__, __LINE__, #obtenu, verif_o, verif_a);         \
        }                                                                  \
    } while (0)

#define VERIF_FIN()                                                        \
    do {                                                                   \
        printf("SUITE %s : %u controle(s), %u echec(s)\n",                 \
               verif_nom_suite, verif_nb_controles, verif_nb_echecs);      \
        return (int) (verif_nb_echecs > 255 ? 255 : verif_nb_echecs);      \
    } while (0)

/* Bibliothèques d'essai des suites (IMP-0286) : chemin relatif au répertoire
   d'exécution des suites, build/ pour les deux cibles ; séparateur de la
   cible. LSE_ESSAIS LSE_SEP "BIBTEST" désigne build/tests/BIBTEST sous
   Golden Gate, build/posix/essais/BIBTEST sur l'hôte. */
#ifdef __ORCAC__
#define LSE_ESSAIS "tests"
#define LSE_SEP    ":"
#else
#define LSE_ESSAIS "posix/essais"
#define LSE_SEP    "/"
#endif

/* Réel passé par adresse aux interfaces du noyau (IMP-0286, inventaire R-01) :
   adresse d'une copie de x, prise dans une réserve tournante de 16 places, de
   sorte que plusieurs arguments d'un même appel restent distincts. Les suites
   n'emploient pas de littéral composé : sous ORCA/C 2.2.1, une fonction qui en
   contient plante à l'exécution dès que le bit 1 ou le bit 3 de #pragma debug
   est mis (profil dev ; constaté le 2026-11-26). */
static inline const float *reel_adr(float x)
{
    static float reserve[16];
    static unsigned int rang = 0;
    rang = (rang + 1u) & 15u;
    reserve[rang] = x;
    return &reserve[rang];
}

#endif
