/* fichiers_posix.c — bibliothèque et fichiers sur un système POSIX
   EXI: EXI-0009, EXI-0053 à EXI-0057
   VM: VM-3401, VM-3404, VM-3405
   IMP: IMP-0245 (bibliothèque, -BIB), IMP-0249 (interface), IMP-0257
        (secteurs libres), IMP-0258 (unité amovible), IMP-0262 (ruban),
        IMP-0286 (cible POSIX ; inventaire de portabilité L-00)
   Tests: tests/plateforme/plateforme_fichiers.c et les suites qui passent par
          le bibliothécaire, compilées pour l'hôte
   Même contrat que src/plateforme/iigs/fichiers_iigs.c : la bibliothèque est
   un répertoire de l'hôte, avec les sous-répertoires PROGRAMMES, DONNEES et
   TEMPORAIRES ; les fichiers ont le même contenu, octet pour octet, que sur
   l'Apple IIGS (L-00). Chemins : préfixe, sous-répertoire, nom, séparés par
   « / ». Les noms d'un répertoire sont rendus dans l'ordre alphabétique,
   l'ordre d'un répertoire n'étant pas défini sous POSIX ; les noms cachés
   (« . » en tête) sont ignorés. */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include "fichiers_posix.h"

#define LONGUEUR_CHEMIN 1024
/* Au-delà du préfixe ou de l'unité : « / », TEMPORAIRES, « / », un nom de
   15 caractères au plus (plateforme_fichier_lister) et le zéro final. */
#define MARGE_CHEMIN 29

/* Bibliothèque par défaut : ~/LSE, le répertoire LSE du dossier personnel,
   comme @:LSE sur l'Apple IIGS (IMP-0245 ; IMP-0286, étape 4, point P4). */
static char prefixe[LONGUEUR_CHEMIN] = "";
static char unite[LONGUEUR_CHEMIN] = "";
static char ruban[LONGUEUR_CHEMIN] = "";     /* vide : RUBAN dans la bibliothèque */
static const char *const sous_repertoire[8] = { "", "PROGRAMMES", "DONNEES", "TEMPORAIRES",
                                                "PROGRAMMES", "DONNEES", "", "" };
static int disponible = 1;                    /* IMP-0250 : bibliothèque ouverte au lancement */
static int volume_permis = 0;

/* Chemin de l'espace e (nom NULL) ou d'un fichier de cet espace. */
static void composer(char *sortie, EspaceFichier e, const char *nom)
{
    if (e == ESPACE_RUBAN) {                          /* IMP-0262 */
        if (ruban[0] != '\0') {
            strcpy(sortie, ruban);
        } else {
            strcpy(sortie, prefixe);
            strcat(sortie, "/RUBAN");
        }
        return;
    }
    strcpy(sortie, e >= ESPACE_UNITE_PROGRAMMES ? unite : prefixe);
    if (sous_repertoire[e][0] != '\0') {
        strcat(sortie, "/");
        strcat(sortie, sous_repertoire[e]);
    }
    if (nom != NULL) {
        strcat(sortie, "/");
        strcat(sortie, nom);
    }
}

static void creer_repertoire(const char *c)
{
    (void) mkdir(c, 0777);                            /* déjà existant : sans effet */
}

int plateforme_bibliotheque_disponible(void)
{
    return disponible;
}

int plateforme_bibliotheque_ouvrir(const char *chemin)
{
    char c[LONGUEUR_CHEMIN];
    struct stat st;
    EspaceFichier e;

    if (chemin == NULL && prefixe[0] == '\0') {
        chemin = getenv("HOME");
        if (chemin == NULL || strlen(chemin) + 4 + MARGE_CHEMIN > LONGUEUR_CHEMIN) chemin = ".";
        strcpy(prefixe, chemin);
        strcat(prefixe, "/LSE");
    } else if (chemin != NULL) {
        if (strlen(chemin) + MARGE_CHEMIN > LONGUEUR_CHEMIN) { disponible = 0; return PLAT_ERREUR; }
        strcpy(prefixe, chemin);
    }
    creer_repertoire(prefixe);
    for (e = ESPACE_PROGRAMMES; e <= ESPACE_TEMPORAIRES; e++) {
        composer(c, e, NULL);
        creer_repertoire(c);
    }
    if (stat(prefixe, &st) != 0 || !S_ISDIR(st.st_mode)) { disponible = 0; return PLAT_ERREUR; }
    disponible = 1;
    return PLAT_OK;
}

/* Cause d'un échec d'ouverture ou de suppression : fichier ou répertoire
   absent, sinon erreur (fichier présent mais refusé, IMP-0249). */
static int cause(const char *c)
{
    struct stat st;
    if (stat(c, &st) != 0 && (errno == ENOENT || errno == ENOTDIR)) return PLAT_INEXISTANT;
    return PLAT_ERREUR;
}

int plateforme_fichier_ouvrir(EspaceFichier e, const char *nom, ModeFichier m, FichierPlateforme *f)
{
    char c[LONGUEUR_CHEMIN];
    FILE *x;

    if (e >= ESPACE_UNITE_PROGRAMMES && e <= ESPACE_UNITE_RACINE && m == FICHIER_CREATION) {   /* IMP-0258 */
        creer_repertoire(unite);
        composer(c, e, NULL);
        creer_repertoire(c);
    }
    composer(c, e, nom);
    x = fopen(c, m == FICHIER_LECTURE ? "rb" : m == FICHIER_MISE_A_JOUR ? "r+b" : "w+b");
    *f = (FichierPlateforme) x;
    if (x != NULL) return PLAT_OK;
    return m == FICHIER_CREATION ? PLAT_ERREUR : cause(c);
}

int plateforme_fichier_lire(FichierPlateforme f, unsigned long position, void *dest, unsigned int n)
{
    if (fseek((FILE *) f, (long) position, SEEK_SET) != 0) return PLAT_ERREUR;
    if (n > 0 && fread(dest, 1, n, (FILE *) f) != n) return PLAT_ERREUR;
    return PLAT_OK;
}

/* Tout échec d'écriture vaut support plein, comme sur l'Apple IIGS
   (IMP-0249). */
int plateforme_fichier_ecrire(FichierPlateforme f, unsigned long position, const void *src,
                              unsigned int n)
{
    if (fseek((FILE *) f, (long) position, SEEK_SET) != 0) return PLAT_ERREUR;
    if (n > 0 && fwrite(src, 1, n, (FILE *) f) != n) return PLAT_PLEIN;
    if (fflush((FILE *) f) != 0) return PLAT_PLEIN;
    return PLAT_OK;
}

unsigned long plateforme_fichier_taille(FichierPlateforme f)
{
    long t;
    if (fseek((FILE *) f, 0L, SEEK_END) != 0) return 0;
    t = ftell((FILE *) f);
    return t < 0 ? 0 : (unsigned long) t;
}

void plateforme_fichier_fermer(FichierPlateforme f)
{
    if (f != NULL) fclose((FILE *) f);
}

int plateforme_fichier_existe(EspaceFichier e, const char *nom)
{
    FichierPlateforme f;
    if (plateforme_fichier_ouvrir(e, nom, FICHIER_LECTURE, &f) != PLAT_OK) return 0;
    plateforme_fichier_fermer(f);
    return 1;
}

int plateforme_fichier_supprimer(EspaceFichier e, const char *nom)
{
    char c[LONGUEUR_CHEMIN];
    composer(c, e, nom);
    return remove(c) == 0 ? PLAT_OK : cause(c);
}

int plateforme_fichier_renommer(EspaceFichier e1, const char *nom1, EspaceFichier e2,
                                const char *nom2)
{
    char c1[LONGUEUR_CHEMIN];
    char c2[LONGUEUR_CHEMIN];
    composer(c1, e1, nom1);
    composer(c2, e2, nom2);
    return rename(c1, c2) == 0 ? PLAT_OK : PLAT_ERREUR;
}

/* --- noms d'un répertoire, triés ------------------------------------------- */

typedef struct {
    char (*noms)[16];
    unsigned int nombre;
} ListeNoms;

static int comparer_noms(const void *a, const void *b)
{
    return strcmp((const char *) a, (const char *) b);
}

/* Noms de l'espace e, tronqués à 15 caractères comme sur l'Apple IIGS,
   dans l'ordre alphabétique ; 0 si le répertoire ne peut être ouvert. */
static int lire_noms(EspaceFichier e, ListeNoms *l)
{
    char c[LONGUEUR_CHEMIN];
    DIR *d;
    struct dirent *de;
    unsigned int capacite = 0;
    char (*t)[16];
    size_t n;

    l->noms = NULL;
    l->nombre = 0;
    composer(c, e, NULL);
    if ((d = opendir(c)) == NULL) return 0;
    while ((de = readdir(d)) != NULL) {
        if (de->d_name[0] == '.') continue;
        if (l->nombre == capacite) {
            capacite = capacite == 0 ? 32u : capacite * 2u;
            t = realloc(l->noms, (size_t) capacite * sizeof l->noms[0]);
            if (t == NULL) break;
            l->noms = t;
        }
        n = strlen(de->d_name);
        if (n > 15) n = 15;
        memcpy(l->noms[l->nombre], de->d_name, n);
        l->noms[l->nombre][n] = '\0';
        l->nombre++;
    }
    closedir(d);
    if (l->nombre > 1) qsort(l->noms, l->nombre, sizeof l->noms[0], comparer_noms);
    return 1;
}

int plateforme_fichier_lister(EspaceFichier e, unsigned int rang, char *nom)
{
    ListeNoms l;
    int trouve;

    if (!lire_noms(e, &l)) return 0;
    trouve = rang < l.nombre;
    if (trouve) strcpy(nom, l.noms[rang]);
    free(l.noms);
    return trouve;
}

int plateforme_espace_parcourir(EspaceFichier e, void (*f)(const char *nom, void *contexte),
                                void *contexte)
{
    ListeNoms l;
    unsigned int i;

    if (!lire_noms(e, &l)) return 0;
    for (i = 0; i < l.nombre; i++) f(l.noms[i], contexte);
    free(l.noms);
    return 1;
}

void plateforme_unite_designer(const char *chemin)
{
    if (chemin == NULL || strlen(chemin) + MARGE_CHEMIN > LONGUEUR_CHEMIN) unite[0] = '\0';
    else strcpy(unite, chemin);
}

void plateforme_ruban_designer(const char *chemin)
{
    if (chemin == NULL || strlen(chemin) >= LONGUEUR_CHEMIN) ruban[0] = '\0';
    else strcpy(ruban, chemin);
}

int plateforme_fichier_creer_texte(EspaceFichier e, const char *nom)
{
    char c[LONGUEUR_CHEMIN];
    int d;

    composer(c, e, nom);
    d = open(c, O_WRONLY | O_CREAT, 0666);           /* existant : laissé tel quel */
    if (d < 0) return PLAT_ERREUR;
    close(d);
    return PLAT_OK;
}

int plateforme_unite_disponible(void)
{
    return unite[0] != '\0';
}

void plateforme_volume_permettre(int vrai)
{
    volume_permis = vrai != 0;
}

/* Secteurs de 256 octets libres sur le système de fichiers de la
   bibliothèque (IMP-0257). */
unsigned long plateforme_secteurs_libres(void)
{
    struct statvfs sv;

    if (!volume_permis || statvfs(prefixe, &sv) != 0) return 0;
    return (unsigned long) ((unsigned long long) sv.f_bavail * sv.f_frsize / 256u);
}

int plateforme_espace_vider(EspaceFichier e)
{
    char nom[16];
    while (plateforme_fichier_lister(e, 0, nom))
        if (plateforme_fichier_supprimer(e, nom) != PLAT_OK) return PLAT_ERREUR;
    return PLAT_OK;
}
