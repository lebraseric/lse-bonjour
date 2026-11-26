/* console_posix.h — ouverture et fermeture de la console d'un système POSIX
   IMP: IMP-0240 (console, repli sur stdio), IMP-0286 (cible POSIX ; étape 4,
        points P1 à P3)
   Spécification : chapitre Moniteur et console §9 bis. */

#ifndef LSE_CONSOLE_POSIX_H
#define LSE_CONSOLE_POSIX_H

/* Si l'entrée est un terminal, le met en mode brut (P1, P2) : LSE fait
   l'écho ; Ctrl-S et Ctrl-Q lui parviennent ; Ctrl-C rend le terminal et
   arrête ; Ctrl-Z est sans effet. Sinon (tube, fichier), la console passe par
   stdio, comme le repli de Golden Gate : ni écho, ni flèches. */
void console_ouvrir(void);
/* Rend au terminal l'état trouvé à l'ouverture. */
void console_fermer(void);
/* Vrai si la console est un terminal (mode brut), faux en mode tube. */
int  console_terminal(void);
/* Vrai : RUB-OUT (DELETE, $7F) termine la saisie comme X-OFF, sous LSE F4
   (IMP-0238). */
void console_rubout(int vrai);

#endif
