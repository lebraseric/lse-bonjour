/* fichiers_posix.h — compléments propres à la cible POSIX de l'interface des
   fichiers
   IMP: IMP-0257 (secteurs libres), IMP-0286 (cible POSIX) */

#ifndef LSE_FICHIERS_POSIX_H
#define LSE_FICHIERS_POSIX_H

#include "../../interfaces/interface_fichiers.h"

/* Permet le compte des secteurs libres (statvfs) ; sans cette permission,
   plateforme_secteurs_libres rend 0, comme sous Golden Gate, de sorte que les
   suites restent indépendantes du disque de l'hôte. */
void plateforme_volume_permettre(int vrai);

#endif
