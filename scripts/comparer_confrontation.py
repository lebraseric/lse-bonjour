#!/usr/bin/env python3
"""Compare deux sorties de tests/plateforme/sonde_confrontation.c (IMP-0286,
inventaire de portabilité R-03 à R-06) : celle de l'Apple IIGS (CONFR, fins de
ligne CR) et celle de l'hôte (build/posix/HOTE.OUT).

Emploi : python3 -I scripts/comparer_confrontation.py IIGS.OUT HOTE.OUT [n]

Pour chaque section, le nombre de lignes identiques et différentes ; pour R-03,
les champs qui diffèrent (opération et profil) ; les n premières différences
de chaque section (10 par défaut). Code de retour : 0 si R-03 à R-05 sont
identiques, 1 sinon (R-06 est une information : l'écart y est admis).
"""

import sys

OPERATIONS = ["+", "-", "*", "/"]


def lire(chemin):
    with open(chemin, "rb") as f:
        texte = f.read().decode("latin-1")
    lignes = texte.replace("\r\n", "\n").replace("\r", "\n").split("\n")
    sections = {}
    courante = None
    for ligne in lignes:
        if ligne in ("R-03", "R-04", "R-05", "R-06", "FIN"):
            courante = ligne
            sections.setdefault(courante, {})
            continue
        if courante is None or not ligne:
            continue
        cle = ligne.split(" ", 1)[0]
        sections[courante][cle] = ligne
    return sections


def champs_r03(ligne):
    gauche, droite = ligne.split(" |")
    return gauche.split()[1:] + droite.split()


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    n_max = int(sys.argv[3]) if len(sys.argv) > 3 else 10
    a = lire(sys.argv[1])
    b = lire(sys.argv[2])
    echec = False
    for section in ("R-03", "R-04", "R-05", "R-06"):
        sa = a.get(section, {})
        sb = b.get(section, {})
        cles = [c for c in sa if c in sb]
        absentes = len(set(sa) ^ set(sb))
        diff = [c for c in cles if sa[c] != sb[c]]
        print(f"{section} : {len(cles) - len(diff)} lignes identiques, {len(diff)} différentes"
              + (f", {absentes} présentes d'un seul côté" if absentes else ""))
        if section == "R-03" and diff:
            compte = {}
            for c in diff:
                for k, (x, y) in enumerate(zip(champs_r03(sa[c]), champs_r03(sb[c]))):
                    if x != y:
                        cle = ("MITRA 15 " if k < 4 else "F4 ") + OPERATIONS[k % 4]
                        compte[cle] = compte.get(cle, 0) + 1
            for cle in sorted(compte):
                print(f"    {cle} : {compte[cle]}")
        for c in diff[:n_max]:
            print(f"  IIGS : {sa[c]}")
            print(f"  hôte : {sb[c]}")
        if section != "R-06" and (diff or absentes):
            echec = True
    return 1 if echec else 0


if __name__ == "__main__":
    sys.exit(main())
