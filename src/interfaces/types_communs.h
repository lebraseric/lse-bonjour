/* types_communs.h — types partagés entre src/noyau/ et src/plateforme/
   EXI: —  VM: —  IV: —
   IMP: IMP-0136 (séparation noyau / plateforme / interfaces), IMP-0180,
        IMP-0196 (configuration de session), IMP-0276 (profil F4)
   Tests: tests/representation/types_plateforme.c

   Contrat partagé uniquement : aucune implémentation, aucun appel système
   (Organisation du dépôt §2). Un type n'est placé ici que s'il est employé
   à la fois par le noyau et par la couche plateforme ; les types propres à
   un module sont déclarés dans l'en-tête de ce module (par exemple
   HandleObjet dans objets.h, Gestionnaire d'objets §4).

   Hypothèses dont dépend le noyau sur toute cible (IMP-0286), vérifiées à
   la compilation par cible.h : char non signé ; float IEEE simple précision
   de 4 octets ; octet de poids faible en tête (IMP-0184). Une grandeur dont
   la largeur compte est déclarée par un type de <stdint.h>.
   Hypothèses propres à l'Apple IIGS (ORCA/C), vérifiées par
   tests/representation/types_plateforme.c : short et int 2 octets ; long et
   pointeur 4 octets ; aucun bourrage dans les structures. ORCA/C conserve un
   paramètre float au format SANE extended (10 octets) : un réel ne franchit
   donc jamais une interface du noyau par valeur, mais par adresse
   (const float *, float * ; IMP-0286, inventaire R-01 et R-07). */

#ifndef LSE_TYPES_COMMUNS_H
#define LSE_TYPES_COMMUNS_H

/* Profil d'implantation (Compilateur §8 bis, IMP-0180, IMP-0276). Les valeurs
   sont rangées dans les fichiers-programmes (RCI-S). */
typedef unsigned char ProfilImplantation;
#define PROFIL_MITRA15_V8  0
#define PROFIL_T1600_V4    1
#define PROFIL_T1600_F4    2   /* profil par défaut : LSE F4, Victor Duruy */

/* Vrai pour les deux versions du T1600 : F4 reprend tout ce qui vaut pour V4,
   sauf différence attestée, testée sur PROFIL_T1600_F4. */
#define PROFIL_EST_T1600(p) ((p) != PROFIL_MITRA15_V8)

/* Configuration de session (IMP-0196) : remplie une fois au lancement par
   src/plateforme/iigs/main.c, puis seulement lue par le noyau. */
typedef struct {
    ProfilImplantation profil;
    unsigned char      libelles;   /* 1 : libellé après le code d'erreur (IMP-0186) */
    unsigned char      teletype;   /* 1 : console télétype, option -TTY (IMP-0284) */
} ConfigurationSession;

extern ConfigurationSession configuration_session;

#endif
