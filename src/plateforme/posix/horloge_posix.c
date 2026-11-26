/* horloge_posix.c — horloge d'un système POSIX, par la bibliothèque C
   IMP: IMP-0223, IMP-0279, IMP-0286 (cible POSIX)
   Tests: suites compilées pour l'hôte (bouchon d'horloge) ; essais de
          build/posix/lse
   Même réalisation que src/plateforme/iigs/horloge_iigs.c : time() et
   localtime() ; horloge_fixer fige la date et fait courir l'heure. */

#define _POSIX_C_SOURCE 200809L

#include <time.h>
#include "../../interfaces/interface_horloge.h"

static int            fixee = 0;
static InstantHorloge depart;
static time_t         origine;

void horloge_fixer(const InstantHorloge *instant)
{
    depart = *instant;
    origine = time(NULL);
    fixee = 1;
}

void horloge_lire(InstantHorloge *instant)
{
    time_t t;
    struct tm d;
    unsigned long s;

    t = time(NULL);
    if (fixee) {
        s = (unsigned long) (t - origine) + (unsigned long) depart.seconde
            + 60ul * depart.minute + 3600ul * depart.heure;
        *instant = depart;
        instant->heure   = (unsigned int) (s / 3600ul);
        instant->minute  = (unsigned char) (s / 60ul % 60ul);
        instant->seconde = (unsigned char) (s % 60ul);
        return;
    }
    localtime_r(&t, &d);
    instant->annee   = (unsigned int) d.tm_year + 1900u;
    instant->mois    = (unsigned char) (d.tm_mon + 1);
    instant->jour    = (unsigned char) d.tm_mday;
    instant->heure   = (unsigned int) d.tm_hour;
    instant->minute  = (unsigned char) d.tm_min;
    instant->seconde = (unsigned char) d.tm_sec;
}
