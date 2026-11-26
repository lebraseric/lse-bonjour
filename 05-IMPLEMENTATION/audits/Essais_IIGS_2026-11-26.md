# Essais — étape 2c d'IMP-0286, réels passés par adresse (préparés le 2026-11-26)

## Objet

L'étape 2c d'IMP-0286 (inventaire de portabilité, R-01, R-02, R-07) change la façon dont le noyau passe les réels. Aucune interface ne passe ni ne rend plus un `float` par valeur : un réel franchit une interface par adresse (`const float *`, `float *`). Sous ORCA/C, un `float` passé par valeur est converti au format étendu de SANE par l'appelant, puis reconverti par l'appelé ; ces deux conversions disparaissent. Le type `ReelLarge` (format étendu sur l'Apple IIGS) ne change rien au code produit.

Sous Golden Gate, les 30 suites passent dans les profils `dev` et `cible`, et les deux vérificateurs d'exécutions sont conformes. `LSE` passe de 250 535 à 249 649 octets.

Les essais sur l'Apple IIGS vérifient deux points :
- **le gain ou la perte de temps**, par `PERF`, avant et après, le même jour, sur la même machine ;
- **l'équivalence bit à bit des réels**, par `NOMBRES`.

## Images

| Image | Volume | Contenu |
|---|---|---|
| `build/ESSAIS-2b.po` | `/ESSAIS/` | sondes de l'état **avant** (étape 2b, commit `4eec175`), profil `cible` |
| `build/ESSAIS.po` | `/ESSAIS/` | sondes de l'état **après** (étape 2c), profil `cible` |

Les deux images portent le même nom de volume : n'en monter qu'une à la fois. Conformément aux mesures précédentes, lancer les sondes depuis le disque dur ou depuis l'image, mais de la même façon pour les deux.

## Essais

| N° | Action | Attendu | Résultat |
|---|---|---|---|
| 1 | Avec `ESSAIS-2b.po` : `PERF > AVANT.OUT` | la sonde se termine | OK |
| 2 | Avec `ESSAIS.po` : `PERF > APRES.OUT` | la sonde se termine | OK |
| 3 | Comparer `AVANT.OUT` et `APRES.OUT` | primitives `pile_empiler_nombre`, `contexte_affecter_nombre`, `donnees_operation_etendue` égales ou plus rapides ; boucles (a), (b), (d), (e) égales ou plus rapides | primitives OK ; boucles à ±5 %, voir ci-dessous |
| 4 | Avec `ESSAIS.po` : `NOMBRES` | `0 echec(s)` | OK |

**Lecture de l'essai 3.** Dans `AVANT.OUT`, la ligne `pile_empiler_nombre + pile_consommer` mesure l'ancien passage par valeur (conversion au format étendu) ; dans `APRES.OUT`, la même ligne mesure le passage par adresse, comme la ligne `pile_empiler_nombre (variable) + consommer`. Les boucles en LSE ne passaient déjà presque plus de réels par valeur (IMP-0244, AP-07) : un faible écart y est attendu. Les passages par valeur supprimés se trouvaient surtout dans AFFICHER (écriture des nombres), dans les fonctions de chaînes et dans la compilation des constantes réelles, que `PERF` ne mesure pas.

Merci de verser `AVANT.OUT` et `APRES.OUT` (ou leur contenu) dans `05-IMPLEMENTATION/audits/Essais_IIGS_2026-11-26/`.

## Résultats (passés par Éric sur l'Apple IIGS le 2026-11-26)

Sorties dans `Essais_IIGS_2026-11-26/` (`AVANT.OUT.txt`, `APRES.OUT.txt`, extraites de l'image, fins de ligne converties). Résolution : 1/60 s sur 500 opérations, soit 0,033 ms par primitive.

| Mesure | Avant (2b) | Après (2c) | Écart |
|---|---|---|---|
| `pile_empiler_nombre` d'une constante + consommer | 0,367 ms | 0,200 ms | −45 % |
| `contexte_affecter_nombre` d'une constante | 0,333 ms | 0,100 ms | −70 % |
| `donnees_operation_etendue` (1.5/3 ; 0.1+0.2) | 1,167 ; 0,967 | 1,167 ; 1,000 | une graduation |
| (a) FAIRE 10 vide, par tour | 2,667 | 2,417 | −9 % |
| (b) FAIRE 20, `X_1` | 5,083 | 5,250 | +3 % |
| (d) FAIRE 20, `X_I+1` | 6,917 | 7,000 | +1 % |
| (e) FAIRE 20, `X_I/3` (MITRA 15 ; F4) | 7,750 ; 7,833 | 8,167 ; 8,250 | +5 % |
| GARER 80 Ko ; CHARGER ; remplacement ; sans agrandir | 1 467 ; 817 ; 1 350 ; 1 150 | 1 567 ; 850 ; 1 383 ; 1 217 | +2 à +7 % |

Les primitives qui passaient un réel par valeur gagnent ce qu'on attendait : elles coûtent désormais ce que coûtaient les variantes `_exact` (0,167 à 0,200 ms). Les boucles en LSE et les opérations de fichier n'emploient aucune fonction modifiée par 2c (les boucles passaient déjà par les variantes par adresse, IMP-0244) ; leurs écarts vont dans les deux sens, de −9 % à +7 %, et sont attribués à la dispersion entre deux passages, sans que deux passages suffisent à l'établir. `NOMBRES` : `0 echec(s)`, l'équivalence bit à bit du calcul étendu reste vérifiée sur l'Apple IIGS.

## Confrontation du calcul réel (R-03 à R-06), préparée le 2026-11-26

La sonde `tests/plateforme/sonde_confrontation.c` est compilée pour les deux cibles. Elle calcule une même batterie de cas, tirés d'un générateur sur des entiers de 32 bits, sans aucun calcul réel dans les entrées :
- **R-03** : `+ − × ÷` par `donnees_operation_etendue`, sous MITRA 15 (24 bits) et sous LSE F4 (23 bits, opérandes arrondis à 23 bits) ; 600 couples d'exposants voisins, 300 d'exposants éloignés de 20 à 60, 150 au voisinage de `FLT_MAX`, 150 de très petits nombres ;
- **R-04** : écriture aux formats U, F6.2, F40.0, E3.6 et décompilation, sur les 254 puissances de 2, les 77 puissances de 10, 16 valeurs particulières et 300 réels tirés ;
- **R-05** : `strtod` sur 27 textes choisis et 800 textes tirés ; `double` obtenu, puis réel rangé à 24 et à 23 bits ;
- **R-06** (information, écart admis) : `SIN`, `COS`, `ATG`, `TH`, `EXP`, `SH`, `CH`, `LGN`, `RAC`, puissance, sur 150 valeurs.

Construction : `make PROFIL=cible confrontation` (image `build/CONFR.po`, volume `/CONFR/`, hors de `make all`) ; sur l'hôte, `cd build/posix && make confrontation` (`build/posix/HOTE.OUT`, 4 179 lignes). Comparaison : `python3 -I scripts/comparer_confrontation.py IIGS.OUT build/posix/HOTE.OUT`.

| N° | Action | Attendu | Résultat |
|---|---|---|---|
| 5 | Avec `CONFR.po` : `CONFR > IIGS.OUT` (quelques minutes ; environ 235 Ko écrits) | se termine par `FIN` | OK (234 988 octets, comme l'hôte) |
| 6 | Comparaison avec `HOTE.OUT` | R-03 et R-05 identiques ; R-04 : écarts attendus au-delà de 2⁵³ au format F ; R-06 : écarts au dernier bit admis | R-03, R-05, R-06 identiques ; R-04 : 149 écarts, format F seul, voir ci-dessous |

Sous Golden Gate (SANE à 53 bits, qui n'est pas l'Apple IIGS), la sonde donne déjà : R-03, R-05 et R-06 identiques à l'hôte ; R-04, 171 lignes sur 647 différentes, toutes au format F pour des nombres de plus de 17 chiffres (2⁵⁸ = 288 230 376 151 711 744 écrit `…780` sous Golden Gate, `…760` sur l'hôte, faux des deux côtés : l'écriture est inexacte au-delà de 2⁵³, Données §4).

### Résultats de la confrontation (passée par Éric sur l'Apple IIGS le 2026-11-26)

Sortie de l'Apple IIGS : `Essais_IIGS_2026-11-26/IIGS.OUT` (fins de ligne CR, telle qu'extraite de l'image).

- **R-03 : identique.** Les 1 200 couples (9 600 opérations à 24 et 23 bits) donnent les mêmes bits. Le calcul en `double` de la cible POSIX et le calcul en format étendu de SANE sont équivalents, y compris pour l'arrondi à 23 bits en s'éloignant de zéro, les exposants éloignés de 20 à 60 et le voisinage de `FLT_MAX`.
- **R-05 : identique.** Les 827 conversions `strtod` donnent le même `double`, puis le même réel à 24 et à 23 bits.
- **R-06 : identique.** Les 1 500 valeurs de fonctions sont les mêmes ; l'écart au dernier bit admis par R-06 ne se montre pas sur cet échantillon.
- **R-04 : 149 lignes sur 647 diffèrent**, toutes aux formats F6.2 et F40.0, et seulement pour |x| ≥ 2⁵⁵ ; U, E3.6 et la décompilation sont identiques partout. Au format F40.0, sur les puissances 2ᵉ (e de 0 à 127), l'Apple IIGS écrit les chiffres exacts jusqu'à 2⁵⁶, l'hôte jusqu'à 2⁵⁴ ; au-delà, chacune écrit ses propres chiffres faux (2⁶⁶ = 73 786 976 294 838 206 464 : `73786976294838208090` sur l'Apple IIGS, `73786976294838210090` sur l'hôte).

### Second passage de `PERF` (2026-11-26)

Sorties : `AVANT2.OUT.txt`, `APRES2.OUT.txt`.

| Mesure | Avant (1er ; 2e) | Après (1er ; 2e) |
|---|---|---|
| `pile_empiler_nombre` d'une constante | 0,367 ; 0,400 | 0,200 ; 0,167 |
| `contexte_affecter_nombre` d'une constante | 0,333 ; 0,333 | 0,100 ; 0,100 |
| (a) FAIRE 10 vide | 2,667 ; 2,667 | 2,417 ; 2,500 |
| (b) `X_1` | 5,083 ; 5,083 | 5,250 ; 5,250 |
| (d) `X_I+1` | 6,917 ; 6,833 | 7,000 ; 7,000 |
| (e) `X_I/3` (MITRA 15 ; F4) | 7,750 ; 7,750 / 7,833 ; 7,750 | 8,167 ; 8,083 / 8,250 ; 8,250 |
| GARER 80 Ko ; CHARGER | 1 467 ; 1 617 / 817 ; 833 | 1 567 ; 1 567 / 850 ; 833 |

Les écarts des boucles se reproduisent : (a) −6 à −9 %, (b) +3 %, (d) +1 à +2 %, (e) +4 à +6 %. Les opérations de fichier varient d'un passage à l'autre dans les deux sens (dispersion). Le code exécuté par ces boucles est le même avant et après (variantes par adresse depuis IMP-0244), seuls l'emplacement des fonctions et les noms ont changé.

### Troisième passage de `PERF`, sans TransWarp (2026-11-26)

Sorties : `AVANT3.OUT.txt`, `APRES3.OUT.txt` (Apple IIGS à sa vitesse propre, carte TransWarp GS désactivée).

| Mesure | Avant (2b) | Après (2c) |
|---|---|---|
| `pile_empiler_nombre` d'une constante | 1,333 | 0,533 (−60 %) |
| `contexte_affecter_nombre` d'une constante | 1,200 | 0,367 (−69 %) |
| (a) ; (b) ; (d) ; (e) ; (e) F4, par tour | 9,250 ; 18,000 ; 24,417 ; 26,833 ; 27,000 | 9,250 ; 18,000 ; 24,417 ; 26,833 ; 27,000 |

Sans TransWarp, les boucles durent exactement autant avant et après : les écarts de −9 % à +6 % mesurés avec la carte, reproduits d'un passage à l'autre, tiennent à l'emplacement du code dans son cache, que 2c a déplacé (886 octets de moins). L'étape 2c ne ralentit rien.

### Écriture exacte de F et E (R-04, 2026-11-26)

Réalisée après la confrontation (Données IMP-0211, complément du 2026-11-26). Sous Golden Gate et sur l'hôte, la sonde de confrontation donne désormais 647 lignes R-04 identiques sur 647 (2^58 écrit `288230376151711744`, `FLT_MAX` au format F0.0 `340282346638528859811704183484516925440`). `build/CONFR.po` est reconstruite avec cette écriture.

| N° | Action | Attendu | Résultat |
|---|---|---|---|
| 7 | Avec la nouvelle `CONFR.po` : `CONFR > IIGS2.OUT`, puis comparaison avec `HOTE.OUT` | R-03 à R-06 identiques, R-04 compris | OK : 1 200, 647, 827 et 1 500 lignes identiques (`IIGS2.OUT`) |
