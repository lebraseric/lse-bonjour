# lse-bonjour

Reconstruction historique du **Langage Symbolique d'Enseignement (L.S.E.)**, en deux réalisations construites sur le même noyau :

- **LSE-IIGS**, sur Apple IIGS (65816, 4 Mio RAM, 32 Mio disque) avec ORCA/C 2.2.1, en application texte lancée depuis le shell ORCA ;
- **LSE-POSIX**, sur un ordinateur moderne (macOS, Linux), en application texte lancée dans un terminal.

Les deux réalisations parlent le même LSE, avec les mêmes commandes et les mêmes messages, et calculent à l'identique sur tout ce qui a été confronté. Leurs fichiers sont échangeables : un programme rangé sur l'une se rappelle sur l'autre.

Elles reproduisent trois systèmes LSE de l'époque, choisis au lancement :

| Profil | Système reproduit | Option |
|---|---|---|
| **LSE F4** | LSE du T1600 du lycée Victor Duruy (Paris), début des années 1980 | `-F4` (par défaut) |
| **T1600 version 4** | LSE du T1600 de Télémécanique, version 4 (1974-1975) | `-T1600` |
| **MITRA 15 version 8** | LSE du MITRA 15, version 8 | `-MITRA15` |

## Aperçu

Un programme rappelé, listé puis exécuté à l'écran de l'Apple IIGS (ici sous l'émulateur GSSquared) :

![Le programme NOEL listé et exécuté à l'écran de l'Apple IIGS](06-MANUEL/images/ecran-iigs-noel.png)

Une session `LSE F4` conduite depuis une télétype ASR-33 émulée ([asr33emu](https://github.com/progs-n-things/asr33emu)) sur un Mac, reliée par un câble série au port modem d'un vrai Apple IIGS, à 300 bauds : démarrage, bannière, puis une ligne en mode machine de bureau :

![Session LSE F4 sur une télétype ASR-33 émulée](06-MANUEL/images/teletype-asr33.png)

Une session dans le terminal d'un Mac, avec LSE-POSIX (extrait : les lignes blanches qui suivent la bannière sont réduites à une ; chaque saisie est terminée par Ctrl-S, la touche X-OFF des consoles d'origine) :

```text
LSE-POSIX 1.3

LSE F4

DATE HEURES MINUTES : 
EN LIGNE....
BONJOUR 26/11/26 19:23:47
CONSOLE NO. 01.
LSE F4
RUB-OUT REMPLACE CTRL X-OFF
VOUS ETES SOUS ID 1

10 FAIRE 20 POUR I←1 JUSQUA 5
20 AFFICHER[F2.0,' AU CARRE :',F4.0,/]I,I↑2
30 TERMINER
EXECUTER A PARTIR DE 10
 1 AU CARRE :   1
 2 AU CARRE :   4
 3 AU CARRE :   9
 4 AU CARRE :  16
 5 AU CARRE :  25
TERMINE EN LIGNE 030
AU REVOIR 26/11/26 19:23:51
```

## Organisation

```text
01-NORMATIF/         Référentiel normatif (EXI), Tomes I, II, III, IV
02-HISTORIQUE/       Transcriptions de Victor Duruy, relevés, reconstitution de PERFO et CHARG, grammaire reconstruite
03-APPLE-IIGS/       Documentation de plateforme (non publiée) et outils (AppleCommander, téléchargé)
04-ORCA-C/           Documentation ORCA/C 2.2.1 (non publiée)
05-IMPLEMENTATION/
    contraintes/         Conditionnement (instructions de mission)
    decisions/           Registre des décisions IMP-*
    tome-v/              Tome V : spécification détaillée d'implémentation (15 chapitres)
    references/          Fiche de référence de codage RCI-M
    matrice-tracabilite/ EXI → VM → IV → IMP → code → test
    audits/              Audits, inventaires, mesures et essais sur l'Apple IIGS
    exemples/            Programmes LSE d'exemple
06-MANUEL/           Manuel de l'utilisateur (version 1.3)
src/
    noyau/               Machine virtuelle, commune aux deux réalisations
    interfaces/          Contrats noyau ↔ plateforme, en-têtes de cible, version
    plateforme/iigs/     Couche d'adaptation Apple IIGS / GS/OS / ORCA
    plateforme/posix/    Couche d'adaptation POSIX (terminal, fichiers, horloge)
tests/                   Suites de tests (composants, historiques, plateforme) et bouchons
build/                   Makefile ORCA/C, produits de construction, images disque
build/posix/             Makefile du compilateur de l'hôte (LSE-POSIX et ses suites)
scripts/                 Images disque, rubans, catalogue d'erreurs, extraction du corpus, confrontation
```

## Sources

Les manuels historiques (INRDP 1975, LSE 15 de 1978, etc.) et la documentation Apple et ORCA/C appartiennent à des tiers et ne sont pas publiés ici. `SOURCES.md` en donne les références complètes et indique où se les procurer. Les spécifications les citent par sigle.

## Construction

**LSE-POSIX.** Il suffit d'un compilateur C17 (Clang ou GCC) et de `make`. Depuis `build/posix/` :

- `make` : construit le programme `build/posix/lse`, puis construit et exécute les suites de tests ;
- `./lse` : lance LSE dans le terminal ; la bibliothèque (programmes et fichiers) est par défaut `~/LSE`.

**LSE-IIGS.** La construction emploie ORCA/C 2.2.1 sous Golden Gate (`iix`) ; AppleCommander (Java 11 ou plus) fabrique les images ProDOS. Depuis `build/` :

- `make tests` (ou `make tests PROFIL=cible`) : construit et exécute toutes les suites ;
- `make PROFIL=cible` : construit `LSE` et l'image de distribution `build/LSE.po`, la seule à employer sur un Apple IIGS.

Détails : `build/README.md` et `05-IMPLEMENTATION/tome-v/Construction_LSE-IIGS.md` (§7 quater pour LSE-POSIX). Mode d'emploi du système LSE : `06-MANUEL/Manuel_utilisateur_LSE-IIGS.md`.

## Statut

**Version 1.3 du logiciel** (novembre 2026). La version 1.3 ajoute LSE-POSIX : le même LSE, sur le même noyau, dans un terminal de macOS ou de Linux. La version 1.1 avait ajouté le terminal série (`LSE -SERIE`) et la version 1.2 la télétype (`LSE -TTY`), avec lecteur et perforateur de ruban. Au lancement, l'écran de l'Apple IIGS affiche `LSE-IIGS 1.3`, le terminal `LSE-POSIX 1.3`.

- Tous les chapitres du Tome V sont rédigés ; les décisions d'implémentation vont d'IMP-0101 à IMP-0287 (`05-IMPLEMENTATION/decisions/REGISTRE.md`).
- Le système est complet : compilation ligne par ligne, décompilation, interpréteur, dialogue conversationnel, fichiers-programmes et fichiers-données, identifications, ENCODER/DECODER, ruban (PERFORER, RUBAN), procédures et fonctions, éditeur de ligne, terminal série, télétype avec lecteur et perforateur de ruban.
- LSE-IIGS : 30 suites de tests, 1 899 contrôles, réussies dans les profils de construction `dev` et `cible` sous Golden Gate. LSE-POSIX : 27 suites, 1 852 contrôles. Aller-retour compilation/décompilation à l'octet près sur le corpus d'INRDP75 et de LSE15.
- Programmes et exécutions imprimés au lycée Victor Duruy (1978-1983) transcrits et rejoués à l'identique, à quelques écarts près, consignés ; les deux vérificateurs d'exécutions passent avec LSE-IIGS comme avec LSE-POSIX.
- Le calcul réel a été confronté entre un vrai Apple IIGS et LSE-POSIX : 9 600 opérations, 827 conversions décimales, 1 500 valeurs de fonctions et 647 nombres écrits de cinq façons donnent exactement le même résultat.
- Un audit de code (2026-10-29, 53 points) a été entièrement traité.
- LSE-IIGS essayé sur Apple IIGS ROM 01, 4 Mo, MicroDrive Turbo, TransWarp GS, GS/OS 6.0.4, ORCA/Shell 2.0.6. LSE-POSIX essayé sous macOS (Apple Silicon, Apple Clang) ; il n'a pas encore été essayé sous Linux.

Le journal détaillé du chantier figure dans `CLAUDE.md` (« État du chantier »).

## Licences

© 2026 Éric Le Bras.

- **Code** : licence [CeCILL v2.1](LICENSE), compatible avec la GNU GPL. Elle couvre `src/`, `tests/`, `scripts/`, `build/Makefile`, `build/posix/Makefile` et les scripts Python de `02-HISTORIQUE/`.
- **Documentation** : licence [Creative Commons Attribution - Partage dans les mêmes conditions 4.0 International (CC BY-SA 4.0)](LICENSE-DOC). Elle couvre `01-NORMATIF/`, `05-IMPLEMENTATION/`, `06-MANUEL/`, les transcriptions, relevés et programmes LSE de `02-HISTORIQUE/`, la grammaire reconstruite `02-HISTORIQUE/LSE15Mitra.g4`, et les fichiers Markdown de la racine.

Les citations de sources historiques et les lignes de programmes extraites d'INRDP75 et de LSE15 (`tests/historiques/corpus/`) restent la propriété de leurs auteurs ; elles sont reproduites à titre de courte citation (voir `SOURCES.md`).
