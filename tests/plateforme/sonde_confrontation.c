/* sonde_confrontation.c — calcul réel : confrontation de l'Apple IIGS et de
   l'hôte (IMP-0286, inventaire de portabilité R-03 à R-06)
   Niveau : sur cible et sur l'hôte. La même sonde, compilée pour les deux
   cibles, calcule une même batterie de cas et écrit chaque résultat, en
   hexadécimal ou en texte ; les deux sorties sont comparées ligne à ligne par
   scripts/comparer_confrontation.py. Les entrées sont des motifs binaires
   tirés par un générateur sur des entiers de 32 bits (xorshift), identique
   sur les deux cibles ; aucune entrée ne dépend d'un calcul réel.
     R-03 : + - * / sous MITRA 15 (24 bits) et sous LSE F4 (23 bits, opérandes
            eux-mêmes arrondis à 23 bits), donnees_operation_etendue ;
     R-04 : écriture des nombres (U, F6.2, F40.0, E3.6) et décompilation ;
     R-05 : strtod (double obtenu), puis réel rangé à 24 et à 23 bits ;
     R-06 : fonctions mathématiques, pour chiffrer l'écart admis (information).
   Sur l'Apple IIGS : CONFR > IIGS.OUT (image build/CONFR.po). */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include "../../src/interfaces/cible.h"
#include "../../src/interfaces/types_communs.h"
#include "../../src/noyau/donnees.h"
#include "../../src/noyau/decompilateur.h"
#include "../../src/noyau/rcim.h"

ConfigurationSession configuration_session = { PROFIL_MITRA15_V8, 0, 0 };

typedef union {
    float    f;
    uint32_t u;
} Bits;

static uint32_t graine = 0x2F6B4E1Dul;

static uint32_t alea(void)
{
    uint32_t x = graine;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    graine = x;
    return x;
}

/* Réel de signe tiré, d'exposant biaisé dans [emin, emax], de mantisse tirée. */
static float reel_tire(unsigned int emin, unsigned int emax)
{
    Bits b;
    uint32_t signe = alea() & 0x80000000ul;
    uint32_t mantisse = alea() & 0x7FFFFFul;
    uint32_t e = (uint32_t) emin + alea() % (uint32_t) (emax - emin + 1u);
    b.u = signe | (e << 23) | mantisse;
    return b.f;
}

static float de_bits(uint32_t u)
{
    Bits b;
    b.u = u;
    return b.f;
}

static void hex32(uint32_t u)
{
    static const char chiffres[] = "0123456789ABCDEF";
    char t[9];
    int i;
    for (i = 7; i >= 0; i--) {
        t[i] = chiffres[u & 15u];
        u >>= 4;
    }
    t[8] = '\0';
    fputs(t, stdout);
}

static void hex_reel(const float *f)
{
    Bits b;
    b.f = *f;
    hex32(b.u);
}

static void hex_double(const double *d)
{
    uint32_t m[2];
    memcpy(m, d, 8);                        /* petit-boutiste sur les deux cibles */
    hex32(m[1]);
    hex32(m[0]);
}

/* Réel arrondi à 23 bits, comme le range le profil T1600 (IMP-0280). */
static float arrondi_23(float f)
{
    ReelLarge z = f;
    rcim_arrondir_23(&z);
    return (float) z;
}

static void resultat(NatureErreur n, const float *r)
{
    putchar(' ');
    if (n != ERR_AUCUNE) printf("E%u", (unsigned int) n);
    else hex_reel(r);
}

/* --- R-03 ------------------------------------------------------------------- */

/* Les réels sont reçus par adresse : sous ORCA/C, l'adresse d'un paramètre
   float n'est pas un float * (RCI-M §2). */
static void operations(const char *nom, unsigned int i, const float *pa, const float *pb)
{
    static const char ops[4] = { '+', '-', '*', '/' };
    float a = *pa;
    float b = *pb;
    float a23;
    float b23;
    float r;
    unsigned int k;
    NatureErreur n;

    printf("%s%u", nom, i);
    configuration_session.profil = PROFIL_MITRA15_V8;
    for (k = 0; k < 4; k++) {
        r = 0.0f;
        n = donnees_operation_etendue(ops[k], &a, &b, &r);
        resultat(n, &r);
    }
    fputs(" |", stdout);
    configuration_session.profil = PROFIL_T1600_F4;
    a23 = arrondi_23(a);
    b23 = arrondi_23(b);
    for (k = 0; k < 4; k++) {
        r = 0.0f;
        n = donnees_operation_etendue(ops[k], &a23, &b23, &r);
        resultat(n, &r);
    }
    putchar('\n');
    configuration_session.profil = PROFIL_MITRA15_V8;
}

static void r03(void)
{
    unsigned int i;
    unsigned int ea;
    unsigned int ecart;
    float a;
    float b;

    puts("R-03");
    for (i = 0; i < 600; i++) {                       /* exposants voisins */
        a = reel_tire(107, 147);
        b = reel_tire(107, 147);
        operations("A", i, &a, &b);
    }
    for (i = 0; i < 300; i++) {                       /* exposants très éloignés */
        ea = 100u + alea() % 55u;
        ecart = 20u + alea() % 41u;
        a = reel_tire(ea, ea);
        b = reel_tire(ea - ecart, ea - ecart);
        operations("B", i, &a, &b);
    }
    for (i = 0; i < 150; i++) {                       /* voisinage de FLT_MAX */
        a = reel_tire(245, 254);
        b = reel_tire(245, 254);
        operations("C", i, &a, &b);
    }
    for (i = 0; i < 150; i++) {                       /* très petits nombres */
        a = reel_tire(1, 30);
        b = reel_tire(100, 140);
        operations("D", i, &a, &b);
    }
}

/* --- R-04 ------------------------------------------------------------------- */

static const uint32_t puissances_dix[77] = {          /* float(10^k), k = -38 à 38 */
    0x006CE3EEul, 0x02081CEAul, 0x03AA2425ul, 0x0554AD2Eul, 0x0704EC3Dul, 0x08A6274Cul,
    0x0A4FB11Ful, 0x0C01CEB3ul, 0x0DA24260ul, 0x0F4AD2F8ul, 0x10FD87B6ul, 0x129E74D2ul,
    0x14461206ul, 0x15F79688ul, 0x179ABE15ul, 0x19416D9Aul, 0x1AF1C901ul, 0x1C971DA0ul,
    0x1E3CE508ul, 0x1FEC1E4Aul, 0x219392EFul, 0x233877AAul, 0x24E69595ul, 0x26901D7Dul,
    0x283424DCul, 0x29E12E13ul, 0x2B8CBCCCul, 0x2D2FEBFFul, 0x2EDBE6FFul, 0x3089705Ful,
    0x322BCC77ul, 0x33D6BF95ul, 0x358637BDul, 0x3727C5ACul, 0x38D1B717ul, 0x3A83126Ful,
    0x3C23D70Aul, 0x3DCCCCCDul, 0x3F800000ul, 0x41200000ul, 0x42C80000ul, 0x447A0000ul,
    0x461C4000ul, 0x47C35000ul, 0x49742400ul, 0x4B189680ul, 0x4CBEBC20ul, 0x4E6E6B28ul,
    0x501502F9ul, 0x51BA43B7ul, 0x5368D4A5ul, 0x551184E7ul, 0x56B5E621ul, 0x58635FA9ul,
    0x5A0E1BCAul, 0x5BB1A2BCul, 0x5D5E0B6Bul, 0x5F0AC723ul, 0x60AD78ECul, 0x6258D727ul,
    0x64078678ul, 0x65A96816ul, 0x6753C21Cul, 0x69045951ul, 0x6AA56FA6ul, 0x6C4ECB8Ful,
    0x6E013F39ul, 0x6FA18F08ul, 0x7149F2CAul, 0x72FC6F7Cul, 0x749DC5AEul, 0x76453719ul,
    0x77F684DFul, 0x799A130Cul, 0x7B4097CEul, 0x7CF0BDC2ul, 0x7E967699ul
};

static const uint32_t particuliers[16] = {
    0x00000000ul, 0x80000000ul, 0x7F7FFFFFul, 0xFF7FFFFFul,    /* 0, -0, ±FLT_MAX */
    0x00800000ul, 0x3EAAAAABul, 0x3F2AAAABul, 0x4AFFFFFEul,    /* FLT_MIN, 1/3, 2/3, 8388607 */
    0x4B000000ul, 0x4B000001ul, 0x4B7FFFFFul, 0x4B800000ul,    /* 2^23, 2^23+1, 2^24-1, 2^24 */
    0x47F12065ul, 0x4B18967Ful, 0x3F000000ul, 0x3FC00000ul     /* 123456.8, 9999999, 0.5, 1.5 */
};

static void ecriture(const char *nom, unsigned int i, float v)
{
    float f = v;                            /* copie : l'adresse de v n'est pas un float * */
    char s[320];
    unsigned int n;

    printf("%s%u ", nom, i);
    hex_reel(&f);
    n = donnees_ecrire_nombre(&f, RCIM_DESC_U, 0, 0, s);
    s[n] = '\0';
    printf(" [%s]", s);
    n = donnees_ecrire_nombre(&f, RCIM_DESC_F, 6, 2, s);
    s[n] = '\0';
    printf(" [%s]", s);
    n = donnees_ecrire_nombre(&f, RCIM_DESC_F, 40, 0, s);
    s[n] = '\0';
    printf(" [%s]", s);
    n = donnees_ecrire_nombre(&f, RCIM_DESC_E, 3, 6, s);
    s[n] = '\0';
    printf(" [%s]", s);
    n = decompilateur_ecrire_reel(&f, s);
    s[n] = '\0';
    printf(" [%s]\n", s);
}

static void r04(void)
{
    unsigned int i;
    Bits b;

    puts("R-04");
    configuration_session.profil = PROFIL_MITRA15_V8;
    for (i = 1; i < 255; i++) {
        b.u = (uint32_t) i << 23;
        ecriture("P2_", i, b.f);
    }
    for (i = 0; i < 77; i++) ecriture("P10_", i, de_bits(puissances_dix[i]));
    for (i = 0; i < 16; i++) ecriture("S", i, de_bits(particuliers[i]));
    for (i = 0; i < 300; i++) ecriture("T", i, reel_tire(1, 254));
}

/* --- R-05 ------------------------------------------------------------------- */

static const char *const textes[] = {
    "0.1", "0.2", "0.3", "3.14159", "2.718282", "1E-38", "1.17549435E-38", "3.4E38",
    "3.40282347E38", "3.4028236E38", "1E-45", "1.4E-45", "8388609", "16777217", "0.000001",
    "123456789", "9.999999E-01", "1.000001", "4.9999995", "0.1E1", "65535", "32767.5",
    "1E30", "1E+30", "7.0E-10", "0.30000001", "100000000000", NULL
};

static void conversion(const char *nom, unsigned int i, const char *t)
{
    double v = strtod(t, NULL);
    float r;
    NatureErreur n;

    printf("%s%u %s ", nom, i, t);
    hex_double(&v);
    configuration_session.profil = PROFIL_MITRA15_V8;
    r = 0.0f;
    n = donnees_ranger_reel(v, &r);
    resultat(n, &r);
    configuration_session.profil = PROFIL_T1600_F4;
    r = 0.0f;
    n = donnees_ranger_reel(v, &r);
    resultat(n, &r);
    configuration_session.profil = PROFIL_MITRA15_V8;
    putchar('\n');
}

static void r05(void)
{
    char t[40];
    unsigned int i;
    unsigned int chiffres;
    unsigned int point;
    unsigned int k;
    int exposant;
    unsigned int p;

    puts("R-05");
    for (i = 0; textes[i] != NULL; i++) conversion("L", i, textes[i]);
    for (i = 0; i < 800; i++) {
        chiffres = 1u + alea() % 9u;
        point = alea() % (chiffres + 1u);
        exposant = (int) (alea() % 86u) - 45;
        p = 0;
        for (k = 0; k < chiffres; k++) {
            if (k == point && k > 0) t[p++] = '.';
            t[p++] = (char) ('0' + (k == 0 ? 1u + alea() % 9u : alea() % 10u));
        }
        sprintf(t + p, "E%d", exposant);
        conversion("G", i, t);
    }
}

/* --- R-06 (information) ----------------------------------------------------- */

static void fonction(const char *nom, unsigned int i, double r)
{
    float f = 0.0f;
    NatureErreur n;

    configuration_session.profil = PROFIL_MITRA15_V8;
    n = donnees_ranger_reel(r, &f);
    printf("%s%u", nom, i);
    resultat(n, &f);
    putchar('\n');
}

static void r06(void)
{
    unsigned int i;
    float x;
    float y;
    double d;

    puts("R-06");
    for (i = 0; i < 150; i++) {
        x = reel_tire(118, 133);                      /* environ 2^-9 à 2^6 */
        d = x;
        fonction("SIN", i, sin(d));
        fonction("COS", i, cos(d));
        fonction("ATG", i, atan(d));
        fonction("TH", i, tanh(d));
        fonction("EXP", i, exp(d));
        fonction("SH", i, sinh(d));
        fonction("CH", i, cosh(d));
        fonction("LGN", i, log(fabs(d)));
        fonction("RAC", i, sqrt(fabs(d)));
        y = reel_tire(124, 130);                      /* environ 1/8 à 8 */
        fonction("PUIS", i, pow(fabs(d), (double) y));
    }
}

int main(void)
{
    r03();
    r04();
    r05();
    r06();
    puts("FIN");
    return 0;
}
