#!/bin/bash
# creer_ruban_programme.sh — ruban de programmes L.S.E. qui se rangent eux-mêmes
# Emploi : scripts/creer_ruban_programme.sh SOURCE.lse NOM [SOURCE.lse NOM ...] RUBAN
#   SOURCE.lse : une ligne L.S.E. par ligne, fin de ligne LF, ← écrit _ ;
#   RUBAN      : fichier produit. Pour chaque programme, ses lignes terminées
#                par CR (IMP-0262), puis RA⊗NOM⊗EF⊗*⊗ (⊗ : X-OFF et deux
#                nuls), comme le ruban à rangement automatique d'INRDP75
#                (annexe II, l. 8582) ; les programmes se suivent sur le ruban.
# Lecture : LSE -RUBAN chemin, puis BO, X-ON (Ctrl-Q), AU ; chaque programme
# est rangé sous son NOM dans la bibliothèque, puis effacé du programme courant.
# Employé par build/Makefile pour les rubans CHARG et PERFO de LSE.po (IMP-0241)
# et pour le ruban PERF des sondes de performance (ESSAIS.po).
set -e

if [ $# -lt 3 ] || [ $(($# % 2)) -ne 1 ]; then
  echo "Emploi : $(basename "$0") SOURCE.lse NOM [SOURCE.lse NOM ...] RUBAN" >&2
  exit 1
fi

args=("$@")
ruban="${args[$# - 1]}"
{ for ((i = 0; i < $# - 1; i += 2)); do
    tr '\n' '\r' < "${args[i]}"
    printf 'RA\023\000\000%s\023\000\000EF\023\000\000*\023\000\000' "${args[i + 1]}"
  done
} > "$ruban.tmp"
mv "$ruban.tmp" "$ruban"
