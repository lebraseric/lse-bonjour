# Inventaire de portabilité du noyau et des limites — 2026-11-26

**Objet :** première étape d'IMP-0286 (Architecture physique §3 bis). L'inventaire recense ce qui, dans le noyau commun (`src/noyau/`, `src/interfaces/`) et dans les suites, dépend d'ORCA/C ou de l'Apple IIGS. Il classe aussi chaque limite du noyau : normative ou historique, de format, ou physique. Chaque point est arbitré par Éric avant toute modification du code.

**Statut :** arbitré le 2026-11-26 (§G) ; restent les essais de R-03, R-04 et R-05, à faire pendant l'étape 2 d'IMP-0286.

**Réalisation :** étape 2a (C-01 à C-04, T-07, B-01) le 2026-11-26. Étape 2b (T-01, T-02, T-04, T-08 ; T-05 et T-06 pour `HandleObjet` et `BitsNombre`, les cas restants étant cherchés à l'étape 3 par `-Wconversion`) le 2026-11-26. Étape 2c (R-01, R-02, R-07, T-03 ; `rcim_lire_s16`, cas T-05) le 2026-11-26 ; mesures `PERF` et `NOMBRES` sur l'Apple IIGS à faire (`Essais_IIGS_2026-11-26.md`). Étape 3 le 2026-11-26 : plateforme de l'Apple IIGS dans `src/plateforme/iigs/`, `src/plateforme/posix/` (mémoire, fichiers), `build/posix/Makefile` ; 27 suites sans échec sur l'hôte. Confrontation de l'Apple IIGS et de l'hôte le 2026-11-26 (`Essais_IIGS_2026-11-26.md`) : R-03, R-05 et R-06 identiques ; R-04 réalisé le 2026-11-26 (écriture exacte de F et E, Données IMP-0211 complétée), identique sous Golden Gate, sur l'hôte et sur l'Apple IIGS (essai 7). L'inventaire est entièrement réalisé.

**Méthode :** relevé par recherche textuelle sur l'état du commit `23c87fe` (branche `seconde-cible-posix`) ; lecture des passages trouvés ; rattachement de chaque limite à la décision IMP qui la fixe. Le noyau compte 14 243 lignes (`.c` et `.h` de `src/noyau/` et `src/interfaces/`).

**Sources :**
- IMP-0286 et le Conditionnement amendé le 2026-11-26 ;
- notes de version d'ORCA/C 2.2.1 (`04-ORCA-C/notes/cc.notes.txt`), en-têtes d'ORCA/C (`/Library/GoldenGate/Libraries/ORCACDefs/`) ;
- chapitres du Tome V cités point par point.

**Classes de limites :**
- **N** — limite normative ou historique : la même pour les deux cibles ;
- **F** — limite de format : fixée par un format rangé sur disque (RCI-S, fichiers-données, identifications, ruban) ; la même pour les deux cibles si les fichiers restent échangeables (point L-00) ;
- **P** — limite physique : propre à chaque cible, déclarée par son en-tête de cible.

**Constat d'ensemble.** Le noyau n'emploie que `<stdlib.h>`, `<string.h>`, `<math.h>` et `<float.h>`, et aucun appel système. Il dépend d'ORCA/C par cinq voies : les directives `segment` et `#pragma`, les tailles des types (`int` de 16 bits, `long` et pointeurs de 32 bits, structures sans bourrage), le format étendu de SANE (`long double`), le passage des paramètres `float` au format étendu, et le type `char` non signé.

---

## A. Constructions propres à ORCA/C

| Point | Constat | Proposition |
|---|---|---|
| **C-01** | `segment "…";` : 18 déclarations dans 16 fichiers du noyau (`codage`, `contexte`, `bibliothe`, `compilateur`, `compil_ins`, `donnees`, `fichiers`, `decompil`, `interprete`, `interp_es`, `moniteur`, `objets`, `rcim`, `programme`), et 5 fichiers de tests (`segment "suite"`). `segment` n'est un mot réservé que si le bit 0 de `#pragma extensions` est mis (cc.notes l. 813). **Tranché le 2026-11-26 (Éric) :** macro `LSE_SEGMENT(nom)` de l'en-tête de cible, `segment nom;` pour l'Apple IIGS, vide pour POSIX. Vérifié sous ORCA/C le 2026-11-26 : le nom du segment figure dans l'objet. |
| **C-02** | `#pragma noroot` dans 18 fichiers du noyau et 2 bouchons. Un compilateur de l'hôte ignore une directive inconnue (C17 §6.10.6), mais l'avertit en `-Wall`. **Tranché le 2026-11-26 (Éric) :** macro `LSE_NOROOT`, `_Pragma("noroot")` pour l'Apple IIGS (cc.notes l. 619), vide pour POSIX. Vérifié sous ORCA/C le 2026-11-26 : aucun `.root` produit. |
| **C-03** | `src/interfaces/profil.h` porte `#pragma debug` et `#pragma optimize`, selon `LSE_PROFIL_DEV` ; il est inclus par les modules du noyau. Il est donc propre à l'Apple IIGS tout en étant rangé parmi les interfaces communes. **Tranché le 2026-11-26 (Éric) :** `src/interfaces/cible.h`, commun, choisit par `#ifdef __ORCAC__` entre `src/interfaces/cible_iigs.h` (contenu de `profil.h`, macros, limites physiques de l'Apple IIGS) et `src/interfaces/cible_posix.h`, et porte les gardes `_Static_assert` du noyau. Les en-têtes de cible ne sont que des déclarations : ils restent dans `interfaces/`, et le noyau n'inclut rien de `plateforme/` ; aucune option de chemin d'inclusion n'est nécessaire (Construction §6). Le profil de construction garde son nom (« profil `cible` »). |
| **C-04** | Le mode de langage d'ORCA/C n'est pas désigné : le dépôt est compilé en `c17compat` parce que c'est le mode par défaut « actuel » (cc.notes l. 841). | Ajouter `-s c17compat` au `cc=` du Makefile de l'Apple IIGS (IMP-0286). |

## B. Hypothèses de taille et de représentation

| Point | Constat | Proposition |
|---|---|---|
| **T-01** | `types_communs.h` énonce les hypothèses de RCI-M (§2) : `int` et `short` de 2 octets, `long` et pointeur de 4, structures sans bourrage, petit-boutiste. `tests/representation/types_plateforme.c` les vérifie. Sous macOS et Linux (modèle LP64) : `int` de 4 octets, `long` et pointeur de 8, bourrage d'alignement. | Le noyau ne s'appuie plus sur ces tailles (points suivants). `types_plateforme` devient propre à chaque cible ; le noyau vérifie par `_Static_assert` ce dont il dépend réellement (`float` IEEE de 4 octets, petit-boutiste). |
| **T-02** | Union `BitsNombre` (`donnees.c:686`) : `float` et `unsigned long`. Sous LP64, `unsigned long` a 8 octets : les comparaisons « par les bits » d'IMP-0244 et le dépassement d'IMP-0280 (`ranger_23`) liraient 4 octets indéterminés. **Défaut certain sur POSIX.** | `uint32_t`. |
| **T-03** | Union `EtenduRCIM` (`rcim.c:93`) : `long double` vu comme `unsigned int w[5]`. Elle suppose le format étendu de SANE et un `int` de 16 bits ; la détection de retenue `m < e->w[2]` repose sur le rebouclage à 65 536. | Voir R-02 et R-03. |
| **T-04** | Tailles de structures vérifiées à la compilation : `EnTeteBlocMaitre` = 263 octets (`objets.c:40`, `GESTOBJ_TAILLE_ENTETE`), `EntreeSymbole` = 10, `EntreeConstante` = 3 (`symboles.c:19-20`). Ces structures ne sont pas rangées sur disque ; l'en-tête de bloc occupe le début de chaque bloc de 4 096 octets et fixe la zone utile (`GESTOBJ_SEUIL_HORS_NORME`). Sous POSIX, les vérifications échouent (bourrage, `int` de 4 octets). | Champs en `uint8_t` et `uint16_t` ; tailles vérifiées par cible, ou calculées par `sizeof` là où seule la mémoire est en jeu (classe P). |
| **T-05** | `unsigned int` employé comme entier de 16 bits : `HandleObjet` (`objets.h:15`, nul = `0xFFFF`), `CASE_AUCUNE` (`0xFFFFu`), indices de symboles, longueurs lues par `lire_u16`. Correct tant que le code masque ou compare sans compter sur le rebouclage ; aucun relevé exhaustif des rebouclages n'est possible par recherche textuelle. | Types explicites (`uint16_t` pour les identifiants et sentinelles de 16 bits) ; compilation sur l'hôte avec `-Wconversion -Wsign-conversion` pour trouver les cas restants ; les suites font foi. |
| **T-06** | `long` employé comme entier de 32 bits (environ 260 occurrences). Les usages relevés sont masqués (ALE `& 0xFFFFFF`, somme de contrôle RCI-S `& 0xFFFF`) ou bornés ; la table des décalages de `donnees.c:742` et les conversions de `donnees.c:761-788` supposent 32 bits sans en dépendre. | `int32_t` et `uint32_t` là où 32 bits sont voulus ; même vérification qu'en T-05. |
| **T-07** | `char` est **non signé** sous ORCA/C (`limits.h` : `CHAR_MIN` = 0), **signé** sous macOS (x86-64 et arm64), non signé sous Linux arm64. Les octets de `$80` à `$FF` (`EQC(200)`, IMP-0282) passent par des `char` dans le noyau. **Tranché le 2026-11-26 (Éric), option (c) :** l'hôte compile avec `-funsigned-char` (`/J` sous MSVC, plus tard) ; l'en-tête commun du noyau porte `_Static_assert(CHAR_MIN == 0, …)`, de sorte qu'une compilation sans l'option échoue ; les 302 usages de `char` du noyau (13 dans les interfaces) restent tels quels ; le code nouveau écrit `unsigned char` pour un octet. Option (b) seule (revue des 302 usages) écartée : longue et risquée pour un code vérifié sur l'Apple IIGS. |
| **T-08** | Ordre des octets : IMP-0184 fixe le petit-boutiste, ordre natif du 65816 ; les réels sont copiés par `memcpy` de leur image native (`rcim_ecrire_reel`, `donnees.c:679`, `interprete.c:976`). x86-64 et arm64 sont petit-boutistes. | Garder l'image native ; une cible gros-boutiste est exclue par `_Static_assert` ou par une vérification au lancement. |

## C. Réels

| Point | Constat | Proposition |
|---|---|---|
| **R-01** | 19 interfaces du noyau reçoivent un `float` par valeur (`pile_empiler_nombre`, `contexte_affecter_nombre`, `donnees_ecrire_element`, `donnees_remplir`, `donnees_ecrire_nombre`, `donnees_eqc`, `donnees_cca`, `donnees_sch`, `donnees_grl`, `donnees_ptr`, `donnees_skp`, `donnees_pos`, `donnees_cnb`, `donnees_eqn`, `decompilateur_ecrire_reel`, `decompilateur_ecrire_reel_chiffres`, `rcim_ecrire_reel`…), avec une copie locale ou une variante `_exact`. | Passage par adresse partout (retenu par IMP-0286) ; suppression des copies et des doublons ; `PERF` avant et après. |
| **R-02** | `long double` (10 occurrences : `rcim.c`, `rcim.h`, `donnees.c`, `compilateur.c`) suppose le format étendu de SANE (64 bits de mantisse). Sous POSIX, `long double` a 64 bits (macOS arm64), 80 bits (x86-64) ou 128 bits émulés (Linux arm64). `donnees_operation_etendue` calcule `+ − × ÷` en format étendu ; le recalcul en `double` au voisinage de `FLT_MAX` dépend de ce format (attendus `±FLT_MAX ± 2⁸⁰`, IMP-0216). | (a) une seule réalisation en `double` pour les deux cibles, l'arrondi travaillant sur l'image de 64 bits du `double` (`uint64_t`) ; sur l'Apple IIGS, une conversion du format étendu au `double` de plus par opération, à mesurer par `PERF` ; (b) deux réalisations, choisies par l'en-tête de cible. **Tranché le 2026-11-26 (Éric), option (c)** : type intermédiaire `ReelLarge` défini par la cible, seule la manipulation des bits de `rcim_arrondir_23` en deux versions (voir §G). (a) écartée : deux conversions SANE de plus par opération sur l'Apple IIGS (+20 à +40 % estimés) ; (b) écartée : plus de code dupliqué que nécessaire. |
| **R-03** | Arrondi à 23 bits (IMP-0280) : appliqué sur l'intermédiaire de 64 bits de SANE ; sous POSIX, l'intermédiaire aurait 53 bits. Pour `+ − × ÷` entre réels d'au plus 24 bits, un double arrondi par un format d'au moins 2 × 24 + 2 bits est sans effet pour l'arrondi au plus près (Figueroa, 1995). L'arrondi d'IMP-0280 éloigne la demie de zéro ; la propriété est à établir pour cette règle. Même question pour une constante, `LIRE` et `CNB` (`strtod` rend un `double`). | Démonstration écrite, puis confrontation bit à bit des deux cibles, sur le modèle de `composants_nombres` (86 400 cas), complétée par les cas limites (demies, opérandes d'exposants très éloignés, voisinage de `FLT_MAX`). |
| **R-04** | Méthode d'évaluation : ORCA/C évalue toute expression flottante en format étendu (`FLT_EVAL_METHOD` = 2, cc.notes l. 684) ; les compilateurs de l'hôte, dans le type déclaré (0). L'écriture des nombres (`donnees_ecrire_nombre`, formats F et E ; `decompilateur_ecrire_reel_chiffres` ; table des puissances de dix d'IMP-0201) calcule en `double` avec des intermédiaires (`plancher(x / 10.0)`, `x - q * 10.0 + 0.5`) que l'Apple IIGS garde en format étendu. Les chiffres imprimés peuvent différer au-delà de 2⁵³. | (a) confronter les sorties des deux cibles sur un jeu étendu (puissances de 2 et de 10, bornes, tirage aléatoire) ; (b) réécrire l'écriture des nombres en arithmétique entière exacte, indépendante de la méthode d'évaluation. Recommandation : (a) d'abord ; (b) si un écart apparaît. |
| **R-05** | `strtod` (3 appels : constante, `LIRE`, `CNB`) : la bibliothèque de l'hôte arrondit correctement au `double` ; celle d'ORCA/C passe par SANE, dont l'exactitude de conversion n'est pas établie dans le dépôt. | Sonde sur l'Apple IIGS : conversion de toutes les constantes du corpus et d'un tirage, comparée bit à bit aux résultats de l'hôte. |
| **R-06** | Fonctions mathématiques : `pow`, `exp`, `log`, `sin`, `cos`, `atan`, `sinh`, `cosh`, `tanh` (`interprete.c:209-245`). SANE et la bibliothèque de l'hôte peuvent différer sur le dernier bit du `double`, donc parfois sur le dernier bit du réel rangé. `sqrt`, `floor` et `fabs` sont exacts ou correctement arrondis sur les deux cibles. | (a) écart admis et documenté, contrôlé à un ulp près par les suites ; (b) réalisations propres au noyau, identiques sur les deux cibles. Aucune source historique ne fixe le dernier bit de ces fonctions ; la session NBOR (point 15) n'en dépend pas. Recommandation : (a). |
| **R-07** | Bit 1 de `#pragma extensions` (paramètres `float` au format étendu) : réglage par défaut d'ORCA/C, gardé (IMP-0286, alternative 4). | Rien à faire une fois R-01 réalisé ; le commentaire de `types_communs.h` est alors réécrit. |

## D. Limites

**L-00 — Échange des fichiers entre les cibles.** RCI-S, fichiers-données, `IDENTIFICATIONS` et catalogue sont décrits octet par octet (`poser_u16`, `pu16`, entrées de 6, 12 et 16 octets) ; seul le ruban est un fichier texte, terminé par CR (IMP-0262), ce que Golden Gate convertit en LF. **Tranché le 2026-11-26 (Éric) :** formats identiques sur les deux cibles, un fichier rangé sur l'une se relisant sur l'autre ; les limites portées par ces formats sont de classe F, communes aux deux cibles. Le ruban garde des lignes terminées par CR sous POSIX comme sur l'Apple IIGS.

| Point | Limite | Valeur | Source | Classe proposée |
|---|---|---|---|---|
| L-01 | Numéro de ligne | 1 à 255 (T1600), 1 à 250 (MITRA 15) | INRDP75, IMP-0125 | N |
| L-02 | Lignes d'un programme | 255 (`PROGRAMME_CAPACITE`) | IMP-0204, conséquence de L-01 | N |
| L-03 | Longueur d'une ligne | 79 caractères, C 63 (`COMPILATEUR_LONGUEUR_MAX`) | INRDP75 (80 avec la fin de ligne), IMP-0191 | N |
| L-04 | Identificateur | 5 caractères, C 03 (`SYMBOLES_NOM_MAX`) | IMP-0124, attesté sur T1600 (`AFFICHEP`) | N |
| L-05 | Séquence compilée d'une ligne | 255 octets | IMP-0105, IMP-0165 | F |
| L-06 | Charges de RCI-M | immédiat ≤ 28, chaîne en ligne ≤ 127 octets, partage au-delà de 16 | RCI-M, IMP-0107, IMP-0181 | F |
| L-07 | Bornes dérivées de L-03 et L-05 | texte décompilé 255 (IMP-0198), pile du décompilateur 128, `FMT_MAX` 40, `DECL_MAX` 32, `ARITE_MAX` | IMP-0198, IMP-0199, Compilateur | N ou F (suivent L-03 et L-05) |
| L-08 | Chaîne | 65 535 caractères (longueur sur 2 octets) | IMP-0209 | F par décision (§G) : le fichier-données range la longueur sur 4 octets, mais la borne de l'objet est gardée commune pour l'échange des fichiers |
| L-09 | Tableau | 65 535 éléments, EX 45 | IMP-0210 | F (image de l'objet rangée dans le fichier-données) |
| L-10 | Tables des symboles et des constantes | 6 553 et 21 845 entrées, C 108 | AC-32, IMP-0104, IMP-0191 (tableau de 64 Kio au plus en modèle small) | P, bornée par la largeur des identifiants rangés dans RCI-M et RCI-S (F) |
| L-11 | Pile d'évaluation, réserve de cases | 9 362 éléments, 13 107 cases, EX 03 | IMP-0145, IMP-0179 (64 Kio) | P |
| L-12 | Gestionnaire d'objets | blocs de 4 096 octets, 64 emplacements, 255 blocs (16 320 petits objets), 255 objets hors norme ; `HandleObjet` de 16 bits | IMP-0101, IMP-0158, IMP-0161, IMP-0162 | P, mêmes valeurs sur les deux cibles (§G) |
| L-13 | Pile C | 16 384 octets, 38 niveaux de parenthèses | IMP-0272 | P |
| L-14 | Tableaux temporaires d'un appel | 125 entrées | IMP-0150 | F, conséquence de L-05 (§G) |
| L-15 | Fichier-données | secteurs de 256 octets, 65 535 secteurs (EX 52), enregistrements 1 à 32 767 (EX 50) | Bibliothécaire et fichiers §4, IMP-0247, IMP-0253, AC-20 | F |
| L-16 | Espace temporaire | 200 secteurs par défaut (`-TEMP`) | IMP-0253 | P (valeur par défaut de la cible) |
| L-17 | Identifications | 0 à 65 499 (`100 × clé + compte`) ; 9 en plus de 0 et 1 | LSE15 §9-3, MEMENTO82 §3.6.1 ; IMP-0254 | N (MEMENTO82 §3.6.2, remarque 2) et F (`IDENTIFICATIONS`) (§G) |
| L-18 | Chemins et noms de fichiers | chemins de 29 caractères (AC-24), noms ProDOS, bibliothèque `@:LSE` | IMP-0245, IMP-0249 | P |
| L-19 | Table de hachage de la vérification d'un fichier-programme | 32 768 positions de 2 octets (`VUES_MAX`, 64 Kio) | Bibliothécaire et fichiers, vérification (AC-32) | P |

## E. Construction et tests

| Point | Constat | Proposition |
|---|---|---|
| **B-01** | Les suites portent `segment "suite"` (5 fichiers), `#pragma noroot` (2 bouchons), `#pragma stacksize` (`plateforme_pile`). | Mêmes macros que C-01 et C-02. |
| **B-02** | Suites et sondes propres à l'Apple IIGS : `plateforme_fichiers`, `plateforme_horloge`, `plateforme_pile`, `sonde_*` (GS/OS, `toolerror`, `userid`). | Construites pour l'Apple IIGS seulement ; la cible POSIX reçoit ses propres suites `plateforme_*` à l'étape (4). |
| **B-03** | Attendus écrits d'après le format étendu de SANE : `composants_nombres` (`±FLT_MAX ± 2⁸⁰`, EX 44). | Revus avec R-02 : un attendu juste sur les deux cibles, ou une différence consignée. |
| **B-04** | Golden Gate fournit un `long double` de 53 bits seulement : la suite `NOMBRES` est passée sur l'Apple IIGS (IMP-0216). | La confrontation de R-03 compare l'Apple IIGS, et non Golden Gate, à l'hôte. |
| **B-05** | Options du compilateur de l'hôte non fixées au-delà de `-std=c17 -pedantic`. | `-Wall -Wextra -Wconversion -Wsign-conversion -funsigned-char` (T-07). |

## F. Ordre d'arbitrage proposé

1. **L-00** (échange des fichiers) : il fixe la classe de L-05, L-06, L-08, L-09, L-15.
2. **T-07** (`char`), **C-03** (en-tête de cible), **R-02** (réalisation des réels) : ils fixent la forme du code portable.
3. Les points à arbitrer de D (L-08, L-09, L-12, L-14, L-17).
4. **R-04**, **R-05**, **R-06** : ils demandent des essais sur l'Apple IIGS ; leur arbitrage peut suivre le début du travail sur le code.
5. Les autres points (C-01, C-02, C-04, T-01 à T-06, T-08, R-01, R-03, R-07, B-01 à B-05) suivent les propositions ci-dessus, sauf objection.

## G. Suivi des arbitrages

| Point | Arbitrage | Date |
|---|---|---|
| L-00 | Formats rangés identiques sur les deux cibles (RCI-S, fichiers-données, `IDENTIFICATIONS`, catalogue) ; limites de ces formats en classe F ; ruban terminé par CR sous POSIX | 2026-11-26 |
| T-07 | `char` non signé sur les deux cibles : `-funsigned-char` sur l'hôte, `_Static_assert(CHAR_MIN == 0, …)` dans l'en-tête commun du noyau ; code existant inchangé, `unsigned char` pour les octets dans le code nouveau | 2026-11-26 |
| C-01, C-02 | `segment` et `#pragma noroot` par les macros `LSE_SEGMENT(nom)` et `LSE_NOROOT` (`_Pragma("noroot")`), définies par l'en-tête de cible ; vides sous POSIX ; mécanismes vérifiés sous ORCA/C le 2026-11-26 (pas de `.root`, nom du segment dans l'objet) ; mêmes macros dans les suites et bouchons (B-01) | 2026-11-26 |
| C-03 | `src/interfaces/cible.h` commun (choix par `#ifdef __ORCAC__`, gardes `_Static_assert` du noyau) ; `src/interfaces/cible_iigs.h` (contenu de `profil.h`, macros, limites P de l'Apple IIGS) ; `src/interfaces/cible_posix.h` ; `profil.h` remplacé dans les 29 fichiers qui l'incluent. Vocabulaire, option (a) : `PROFIL=cible` garde son nom, écrit « profil `cible` », distinct de « cible Apple IIGS / POSIX » | 2026-11-26 |
| R-02 | Option (c) : type `ReelLarge` défini par l'en-tête de cible (`long double`, format étendu de SANE, pour l'Apple IIGS ; `double` pour POSIX) ; `donnees_operation_etendue`, `ranger_23` et les appels de `rcim_arrondir_23` écrits une fois avec `ReelLarge` ; seule la manipulation des bits de `rcim_arrondir_23` a deux versions dans `rcim.c` (mots du format étendu ; image `uint64_t` du `double`), choisies par la macro `LSE_REEL_LARGE_SANE` ; code et coût de l'Apple IIGS inchangés ; équivalence établie par R-03 | 2026-11-26 |
| L-08 | Option (a) : chaînes de 65 535 caractères au plus sur les deux cibles (objet chaîne identique, longueur sur 2 octets, IMP-0209) ; limite de classe F par décision, pour que tout fichier-données rangé sous POSIX se relise sur l'Apple IIGS. Option (b), borne relevée sous POSIX, écartée | 2026-11-26 |
| L-09 | Constat : l'image du tableau (IMP-0210, dimensions sur 2 octets) est rangée dans les fichiers-données ; 65 535 éléments, EX 45, limite F commune (L-00) | 2026-11-26 |
| L-12 | Option (a) : même gestionnaire d'objets et mêmes limites sur les deux cibles ; `HandleObjet` en `uint16_t` ; en-tête de bloc sans bourrage possible, 263 octets sur les deux cibles, seuil du hors norme 3 833 octets ; sous POSIX, `malloc` et verrouillage sans effet. Limites de classe P, de mêmes valeurs. Option (b), `HandleObjet` de 32 bits sous POSIX, écartée | 2026-11-26 |
| L-14 | Constat : 125 = (255 − 5) / 2, borne des paramètres et locaux d'un élément `0xCD` dans une séquence de 255 octets (IMP-0150, AP-09) ; conséquence de L-05, commune | 2026-11-26 |
| L-17 | Constat : plage 0 à 65 499 (LSE15 §9-3, MEMENTO82 §3.6.1) et 9 identifications en plus de 0 et 1 (MEMENTO82 §3.6.2, remarque 2 ; IMP-0254), rangées dans `IDENTIFICATIONS` (9 emplacements de 6 octets) : N et F, communes | 2026-11-26 |
| C-04, T-01 à T-06, T-08, R-01, R-03, R-07, B-01 à B-05 | Propositions de l'inventaire retenues en bloc ; T-03 réglé par R-02 ; T-04 : en-tête de bloc de 263 octets sur les deux cibles (L-12) ; B-05 : `-Wall -Wextra -Wconversion -Wsign-conversion -funsigned-char` | 2026-11-26 |
| R-04 | Confronter d'abord les sorties des deux cibles (puissances de 2 et de 10, bornes, tirage) ; en cas d'écart, écriture des nombres réécrite en arithmétique entière exacte | 2026-11-26 |
| R-05 | Sonde sur l'Apple IIGS : conversion des constantes du corpus et d'un tirage, comparée bit à bit à l'hôte ; un écart revient à l'arbitrage | 2026-11-26 |
| R-06 | Option (a) : écart sur le dernier bit des fonctions mathématiques admis et documenté (manuel), suites à un ulp près ; option (b), réalisations propres au noyau, écartée | 2026-11-26 |
| R-03, R-05, R-06 | Confrontation sur l'Apple IIGS (2026-11-26) : 9 600 opérations, 827 conversions et 1 500 valeurs de fonctions identiques à l'hôte, bit pour bit | 2026-11-26 |
| R-04 | Écart constaté au format F au-delà de 2^55 ; option (a) retenue par Éric : écriture exacte de F et E en arithmétique décimale (base 10 000), la même sur les deux cibles (Données IMP-0211, complément du 2026-11-26) | 2026-11-26 |
| L-10, L-11 | Option (a) : plafonds des tables écrits en nombres dans les deux en-têtes de cible, mêmes valeurs que l'Apple IIGS (6 553 symboles, 21 845 constantes, pile de 9 362 éléments, 13 107 cases) ; sur l'Apple IIGS, un `_Static_assert` vérifie que chaque table tient dans 64 Kio. Option (b), plafonds plus hauts sous POSIX, écartée : un programme rangé sous POSIX pourrait être refusé par l'Apple IIGS | 2026-11-26 |
