# Ruban PERF

Programmes LSE des mesures de la sonde PERF (`tests/plateforme/sonde_performance.c`), réunis sur un seul ruban qui les range dans la bibliothèque. La sonde exécute ces boucles dans l'interpréteur, sans moniteur, ni console, ni horloge. Ces programmes les reprennent dans une vraie session et se chronomètrent eux-mêmes par `TEM()`.

| Programme | Sonde | Mesure |
|---|---|---|
| `PERFA` | (a) | `FAIRE` vide |
| `PERFB` | (b) | `FAIRE` et `X_1` |
| `PERFD` | (d) | `FAIRE` et `X_I+1` |
| `PERFE` | (e) | `FAIRE` et `X_I/3` |
| `PERF0` | (f0) | `TABLEAU T[20000]` seul (un passage) |
| `PERFF` | (f), (h), (i) | `GARER` d'un tableau de 80 Ko, N fois, dans le temporaire `PERFT` : le premier passage crée le fichier, les suivants le remplacent |
| `PERFG` | (g) | `CHARGER` de ce tableau, N fois |

Chaque programme, sauf `PERF0`, demande le nombre de tours N. Il affiche la durée totale en secondes et la durée par tour (en ms pour les boucles, en s pour les fichiers). `TEM()` compte en secondes entières : il faut choisir N pour que la mesure dure au moins une dizaine de secondes.

`PERFG` relit le fichier écrit par `PERFF`. Les deux doivent donc tourner dans la même session, car les temporaires sont vidés à `BONJOUR`. `PERFF` exige `-TEMP 1000`, comme la sonde, parce qu'un remplacement double un moment l'occupation du fichier.

`TEM` étant refusé sous `-T1600` (`C 103`), ces programmes ne se compilent que sous `LSE F4` et `-MITRA15`. Un programme rangé sous un profil est refusé sous un autre (`F 100`) : il faut lire le ruban une fois par profil, dans une bibliothèque propre à ce profil.

## Construction et lecture

Le ruban est produit par `scripts/creer_ruban_programme.sh`, qui accepte plusieurs couples `SOURCE NOM` :

- LSE-POSIX : `cd build/posix && make ruban_PERF` (compris dans `make`), puis `./lse -RUBAN ruban_PERF` ;
- LSE-IIGS : `build/ruban_PERF`, porté par `ESSAIS.po` sous le nom `PERF.RUBAN`, puis `LSE -RUBAN :ESSAIS:PERF.RUBAN`.

Dans la session : `BO`, X-ON (Ctrl-Q), puis `AU` quand la lecture s'est arrêtée. Pour mesurer, par exemple : `lse -TEMP 1000`, puis `AP PERFF`, `EX 1`, `AP PERFG`, `EX 1`.
