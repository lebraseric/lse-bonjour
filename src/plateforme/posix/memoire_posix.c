/* memoire_posix.c — mémoire du gestionnaire d'objets sur un système POSIX
   EXI: EXI-0050  VM: VM-1601, VM-1602  IV: ANN-K
   IMP: IMP-0132 (allocation), IMP-0134 (mémoire disponible), IMP-0286
        (cible POSIX ; inventaire de portabilité L-12)
   Tests: tests/composants/composants_objets.c (compilée pour l'hôte)
   Un bloc est alloué par malloc et ne se déplace jamais : le verrouillage est
   sans effet, et l'adresse du bloc est celle de l'allocation. */

#include <stdlib.h>
#include "../../interfaces/interface_memoire.h"

HandlePlateforme plateforme_bloc_allouer(unsigned long taille_octets)
{
    return (HandlePlateforme) malloc(taille_octets > 0 ? (size_t) taille_octets : 1u);
}

void plateforme_bloc_liberer(HandlePlateforme h)
{
    free(h);
}

unsigned char *plateforme_bloc_verrouiller(HandlePlateforme h)
{
    return (unsigned char *) h;
}

void plateforme_bloc_deverrouiller(HandlePlateforme h)
{
    (void) h;
}

unsigned char *plateforme_bloc_adresse(HandlePlateforme h)
{
    return (unsigned char *) h;
}

/* IMP-0134 : indicative, seul l'échec d'une allocation fait foi. Un système
   POSIX ne donne pas de mesure sûre de la mémoire libre d'un processus : la
   valeur rendue est un plafond nominal, à fixer à l'étape 4 d'IMP-0286. */
unsigned long plateforme_memoire_disponible(void)
{
    return 0xFFFFFFFFul;
}
