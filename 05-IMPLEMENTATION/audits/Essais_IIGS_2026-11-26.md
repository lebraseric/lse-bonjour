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
| 1 | Avec `ESSAIS-2b.po` : `PERF > AVANT.OUT` | la sonde se termine | |
| 2 | Avec `ESSAIS.po` : `PERF > APRES.OUT` | la sonde se termine | |
| 3 | Comparer `AVANT.OUT` et `APRES.OUT` | primitives `pile_empiler_nombre`, `contexte_affecter_nombre`, `donnees_operation_etendue` égales ou plus rapides ; boucles (a), (b), (d), (e) égales ou plus rapides | |
| 4 | Avec `ESSAIS.po` : `NOMBRES` | `0 echec(s)` | |

**Lecture de l'essai 3.** Dans `AVANT.OUT`, la ligne `pile_empiler_nombre + pile_consommer` mesure l'ancien passage par valeur (conversion au format étendu) ; dans `APRES.OUT`, la même ligne mesure le passage par adresse, comme la ligne `pile_empiler_nombre (variable) + consommer`. Les boucles en LSE ne passaient déjà presque plus de réels par valeur (IMP-0244, AP-07) : un faible écart y est attendu. Les passages par valeur supprimés se trouvaient surtout dans AFFICHER (écriture des nombres), dans les fonctions de chaînes et dans la compilation des constantes réelles, que `PERF` ne mesure pas.

Merci de verser `AVANT.OUT` et `APRES.OUT` (ou leur contenu) dans `05-IMPLEMENTATION/audits/Essais_IIGS_2026-11-26/`.
