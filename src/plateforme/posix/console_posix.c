/* console_posix.c — console d'un système POSIX : terminal en mode brut, ou
   entrée par un tube
   EXI: EXI-0045, EXI-0046  VM: services d'entrée-sortie (Tome III)
   IMP: IMP-0220 (console), IMP-0238 (touches de fin, RUB-OUT), IMP-0239
        (ESC), IMP-0240 (repli sur stdio), IMP-0263 (X-ON), IMP-0281 (flèches
        à l'écran), IMP-0284 (télétype), IMP-0286 (cible POSIX ; étape 4,
        points P1 à P3)
   Tests: suites compilées pour l'hôte (bouchon de console) ; essais de
          build/posix/lse
   Même contrat et même logique que src/plateforme/iigs/console_iigs.c : la
   lecture brute du pilote .CONSOLE y devient le mode brut de termios, et le
   repli sur stdio de Golden Gate le mode tube. */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <poll.h>
#include <termios.h>
#include "console_posix.h"
#include "../../interfaces/interface_console.h"

#define CAR_BEL    0x07
#define CAR_LF     0x0A
#define CAR_CR     0x0D
#define CAR_XON    0x11
#define CAR_XOFF   0x13
#define CAR_ESC    0x1B
#define CAR_RUBOUT 0x7F

static int terminal = 0;                 /* 1 : terminal en mode brut (P1) */
static int brut = 0;                     /* état du terminal modifié */
static struct termios origine;
static int epuisee = 0;                  /* fin de l'entrée en mode tube */
static int echo = 1;
static int echo_retour = 1;
static int rubout = 0;
static int apres_cr = 0;                 /* dernier octet écrit : CR */
static char avance[64];                  /* frappe d'avance (IMP-0239) */
static unsigned int nb_avance = 0;

int console_terminal(void)
{
    return terminal;
}

int console_fin_entree(void)
{
    return epuisee;
}

void console_echo(int vrai)
{
    echo = vrai != 0;
}

void console_echo_retour(int vrai)
{
    echo_retour = vrai != 0;
}

void console_rubout(int vrai)
{
    rubout = vrai != 0;
}

/* --- terminal ---------------------------------------------------------------- */

static void rendre_terminal(void)
{
    if (brut) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &origine);
        brut = 0;
    }
}

/* Ctrl-C (et fin du terminal) : sortie de secours, le terminal rendu (P2). */
static void sortie_de_secours(int signal_recu)
{
    static const char fin[2] = { CAR_CR, CAR_LF };
    (void) signal_recu;
    if (brut) tcsetattr(STDIN_FILENO, TCSAFLUSH, &origine);
    (void) !write(STDOUT_FILENO, fin, 2);
    _exit(130);
}

void console_ouvrir(void)
{
    struct termios t;
    struct sigaction sa;

    terminal = isatty(STDIN_FILENO) && isatty(STDOUT_FILENO);
    if (!terminal || tcgetattr(STDIN_FILENO, &origine) != 0) {
        terminal = 0;
        return;
    }
    t = origine;
    t.c_iflag &= (tcflag_t) ~(IXON | IXOFF | ICRNL | INLCR | IGNCR | ISTRIP | BRKINT | INPCK);
    t.c_oflag &= (tcflag_t) ~OPOST;                 /* CR et LF écrits tels quels */
    t.c_lflag &= (tcflag_t) ~(ECHO | ICANON | IEXTEN);
    t.c_lflag |= ISIG;                              /* Ctrl-C */
    t.c_cflag |= CS8;
    t.c_cc[VMIN] = 1;
    t.c_cc[VTIME] = 0;
#ifdef _POSIX_VDISABLE
    t.c_cc[VSUSP] = _POSIX_VDISABLE;                /* Ctrl-Z sans effet (P2) */
    t.c_cc[VQUIT] = _POSIX_VDISABLE;
#endif
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &t) != 0) {
        terminal = 0;
        return;
    }
    brut = 1;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = sortie_de_secours;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGHUP, &sa, NULL);
}

void console_fermer(void)
{
    fflush(stdout);
    rendre_terminal();
}

/* --- écriture ---------------------------------------------------------------- */

static void ecrire_brut(const char *t, unsigned int n)
{
    if (n == 0) return;
    fwrite(t, 1, n, stdout);
    apres_cr = t[n - 1] == CAR_CR;
}

/* Flèches (IMP-0281, P3) : au terminal, `_` s'affiche `←` et `^` `↑`. */
static void ecrire_ecran(const char *t, unsigned int n)
{
    unsigned int i;
    unsigned int debut = 0;

    if (!terminal) {
        ecrire_brut(t, n);
        return;
    }
    for (i = 0; i < n; i++) {
        if (t[i] == '_' || t[i] == '^') {
            ecrire_brut(t + debut, i - debut);
            fputs(t[i] == '_' ? "\xE2\x86\x90" : "\xE2\x86\x91", stdout);
            apres_cr = 0;
            debut = i + 1;
        }
    }
    ecrire_brut(t + debut, n - debut);
}

void console_ecrire(const char *texte, unsigned int n)
{
    ecrire_ecran(texte, n);
}

void console_retour_chariot(void)
{
    static const char cr[1] = { CAR_CR };
    if (!terminal) return;               /* tube : l'interligne suit (IMP-0240) */
    ecrire_brut(cr, 1);
}

/* CR LF ; juste après un CR, LF suffit (IMP-0283). */
void console_interligne(void)
{
    static const char crlf[2] = { CAR_CR, CAR_LF };
    if (!terminal) {
        ecrire_brut("\n", 1);
        return;
    }
    if (apres_cr) ecrire_brut(crlf + 1, 1);
    else ecrire_brut(crlf, 2);
}

void console_bip(void)
{
    static const char bel[1] = { CAR_BEL };
    ecrire_brut(bel, 1);
}

/* --- lecture ----------------------------------------------------------------- */

/* Fin de l'entrée : rendue comme ESC ; le moniteur clôt ensuite la session
   (IMP-0240). */
static int fin_entree(void)
{
    epuisee = 1;
    return CAR_ESC;
}

/* Un octet du clavier ou du tube ; -1 si attendre est faux et que rien
   n'attend. En mode tube, la lecture attend toujours. */
static int lire_clavier(int attendre)
{
    unsigned char c;
    struct pollfd p;
    int x;

    fflush(stdout);
    if (!terminal) {
        if (!attendre) return -1;
        if (epuisee) return CAR_ESC;
        x = getchar();
        if (x == EOF) return fin_entree();
        return x == '\n' ? CAR_CR : x;
    }
    if (!attendre) {
        p.fd = STDIN_FILENO;
        p.events = POLLIN;
        p.revents = 0;
        if (poll(&p, 1, 0) <= 0 || (p.revents & POLLIN) == 0) return -1;
    }
    if (read(STDIN_FILENO, &c, 1) != 1) return attendre ? fin_entree() : -1;
    return c;
}

/* Un caractère : d'abord la frappe d'avance, puis le clavier. */
static int lire_car(int attendre)
{
    unsigned int i;
    int x;

    if (nb_avance > 0) {
        x = (unsigned char) avance[0];
        for (i = 1; i < nb_avance; i++) avance[i - 1] = avance[i];
        nb_avance--;
        return x;
    }
    return lire_clavier(attendre);
}

unsigned int console_lire_ligne(char *tampon, unsigned int max, unsigned char *fin)
{
    unsigned int n = 0;
    int c;
    char e;

    for (;;) {
        c = lire_car(1);
        if (c == CAR_RUBOUT && rubout) c = CAR_XOFF;
        if (c == CAR_CR || c == CAR_XOFF || c == CAR_ESC) {
            *fin = c == CAR_CR ? SAISIE_RETURN : c == CAR_XOFF ? SAISIE_XOFF : SAISIE_ESC;
            if (c == CAR_CR && terminal && echo_retour)
                console_interligne();                    /* écho de RETURN */
            fflush(stdout);
            return n;
        }
        if (c == CAR_XON && n == 0) {                    /* lecteur de ruban (IMP-0263) */
            *fin = SAISIE_XON;
            return 0;
        }
        if (c < 0x20 || c > 0x7E) continue;              /* aucune touche d'édition */
        if (n >= max) { console_bip(); continue; }
        tampon[n] = (char) c;
        n++;
        if (terminal && echo) {                          /* écho ; tube : aucun */
            e = (char) c;
            ecrire_ecran(&e, 1);
            fflush(stdout);
        }
    }
}

/* ESC frappée depuis la dernière consultation (IMP-0239) : les autres
   caractères sont gardés pour la saisie suivante ; ESC abandonne la frappe
   d'avance. En mode tube, jamais. */
int console_interruption(void)
{
    int c;

    if (!terminal) return 0;
    while ((c = lire_clavier(0)) >= 0) {
        if (c == CAR_ESC) {
            nb_avance = 0;
            return 1;
        }
        if (nb_avance < sizeof avance) avance[nb_avance++] = (char) c;
    }
    return 0;
}
