# build/posix/Makefile — construction de la cible POSIX (LSE-POSIX) et de ses suites
# Décisions appliquées : IMP-0286 (deux cibles, un seul noyau ; inventaire de
# portabilité B-05 : options du compilateur de l'hôte).
# À lancer depuis build/posix/ : « make tests » compile le noyau, la plateforme
# POSIX, les bouchons et les suites, puis exécute les suites depuis build/
# (même répertoire d'exécution que sous Golden Gate : le corpus est lu par
# ../tests/historiques/corpus/ ; les bibliothèques d'essai sont dans
# build/posix/essais/, LSE_ESSAIS de tests/commun/verif.h).
# Suites propres à l'Apple IIGS, non construites ici : types_plateforme,
# plateforme_horloge, plateforme_pile et les sondes.

CC      ?= cc
CFLAGS  := -std=c17 -pedantic -Wall -Wextra -Wconversion -Wsign-conversion -funsigned-char -O1 -g
LDLIBS  := -lm
# Suites : les en-têtes communs des tests définissent des aides que chaque suite
# n'emploie pas toutes.
CFLAGS_SUITES := $(CFLAGS) -Wno-unused-function -Wno-missing-field-initializers
RACINE  := ../..
SRC     := $(RACINE)/src
TST     := $(RACINE)/tests
OBJ     := obj
SUITES_BIN := suites

ENTETES := $(wildcard $(SRC)/interfaces/*.h $(SRC)/noyau/*.h $(SRC)/plateforme/posix/*.h \
                      $(TST)/commun/*.h $(TST)/composants/*.h)

NOYAU   := analyseur bibliotheque codage compilateur contexte_exec decompilateur donnees erreurs fichiers interprete moniteur objets pile programme rcim ruban symboles taches

.PHONY: all noyau tests clean confrontation

all: lse ruban_PERF tests

# Ruban PERF : programmes LSE des boucles et des fichiers de la sonde PERF,
# instrumentés par TEM (sources dans tests/plateforme/perf/). Lecture :
# « lse -RUBAN ruban_PERF », BO, X-ON (Ctrl-Q), AU.
PERFSRC   := $(TST)/plateforme/perf
PERFPROGS := PERFA PERFB PERFD PERFE PERF0 PERFF PERFG

ruban_PERF: $(addprefix $(PERFSRC)/,$(addsuffix .lse,$(PERFPROGS))) $(RACINE)/scripts/creer_ruban_programme.sh
	$(RACINE)/scripts/creer_ruban_programme.sh $(foreach p,$(PERFPROGS),$(PERFSRC)/$(p).lse $(p)) $@

# Le programme LSE-POSIX (IMP-0286, étape 4) : noyau et plateforme POSIX.
PLATEFORME := console_posix fichiers_posix horloge_posix memoire_posix main

lse: $(addprefix $(OBJ)/,$(addsuffix .o,$(NOYAU) $(PLATEFORME)))
	$(CC) $^ $(LDLIBS) -o $@

# Confrontation du calcul réel avec l'Apple IIGS (IMP-0286, inventaire R-03 à
# R-06) : « make confrontation » écrit build/posix/HOTE.OUT, à comparer à la
# sortie de CONFR sur l'Apple IIGS par scripts/comparer_confrontation.py.
CONFR_OBJ := $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o \
             $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o

$(SUITES_BIN)/sonde_confrontation: $(TST)/plateforme/sonde_confrontation.c $(CONFR_OBJ) $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/plateforme/sonde_confrontation.c $(CONFR_OBJ) $(LDLIBS) -o $@

confrontation: $(SUITES_BIN)/sonde_confrontation
	./$(SUITES_BIN)/sonde_confrontation > HOTE.OUT

noyau: $(addprefix $(OBJ)/,$(addsuffix .o,$(NOYAU)))

$(OBJ) $(SUITES_BIN) essais:
	mkdir -p $@

$(OBJ)/%.o: $(SRC)/noyau/%.c $(ENTETES) | $(OBJ)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ)/%.o: $(SRC)/plateforme/posix/%.c $(ENTETES) | $(OBJ)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ)/%.o: $(TST)/bouchons/%.c $(ENTETES) | $(OBJ)
	$(CC) $(CFLAGS) -c $< -o $@

$(SUITES_BIN)/composants_objets: $(TST)/composants/composants_objets.c $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_objets.c $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/representation_rcim: $(TST)/representation/representation_rcim.c $(OBJ)/rcim.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/representation/representation_rcim.c $(OBJ)/rcim.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_symboles: $(TST)/composants/composants_symboles.c $(OBJ)/symboles.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_symboles.c $(OBJ)/symboles.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_erreurs: $(TST)/composants/composants_erreurs.c $(OBJ)/erreurs.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_erreurs.c $(OBJ)/erreurs.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_compilateur_2a: $(TST)/composants/composants_compilateur_2a.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_compilateur_2a.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_compilateur_2b: $(TST)/composants/composants_compilateur_2b.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_compilateur_2b.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_compilateur_2c: $(TST)/composants/composants_compilateur_2c.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_compilateur_2c.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_compilateur_2d: $(TST)/composants/composants_compilateur_2d.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_compilateur_2d.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_compilateur_t1600: $(TST)/composants/composants_compilateur_t1600.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_compilateur_t1600.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_compilateur_limites: $(TST)/composants/composants_compilateur_limites.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_compilateur_limites.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/historiques_erreurs: $(TST)/historiques/historiques_erreurs.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/historiques/historiques_erreurs.c $(OBJ)/compilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_decompilateur: $(TST)/composants/composants_decompilateur.c $(OBJ)/compilateur.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_decompilateur.c $(OBJ)/compilateur.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/historiques_decompilation: $(TST)/historiques/historiques_decompilation.c $(OBJ)/compilateur.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/historiques/historiques_decompilation.c $(OBJ)/compilateur.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_programme: $(TST)/composants/composants_programme.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_programme.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_contexte: $(TST)/composants/composants_contexte.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_contexte.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_donnees: $(TST)/composants/composants_donnees.c $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_donnees.c $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_interprete: $(TST)/composants/composants_interprete.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_interprete.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_entrees_sorties: $(TST)/composants/composants_entrees_sorties.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_entrees_sorties.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_horloge: $(TST)/composants/composants_horloge.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_horloge.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_analyseur: $(TST)/composants/composants_analyseur.c $(OBJ)/analyseur.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_analyseur.c $(OBJ)/analyseur.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_moniteur: $(TST)/composants/composants_moniteur.c $(OBJ)/moniteur.o $(OBJ)/analyseur.o $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/codage.o $(OBJ)/ruban.o $(OBJ)/taches.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_moniteur.c $(OBJ)/moniteur.o $(OBJ)/analyseur.o $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/codage.o $(OBJ)/ruban.o $(OBJ)/taches.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_nombres: $(TST)/composants/composants_nombres.c $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_nombres.c $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/plateforme_fichiers: $(TST)/plateforme/plateforme_fichiers.c $(OBJ)/fichiers_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/plateforme/plateforme_fichiers.c $(OBJ)/fichiers_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_bibliotheque: $(TST)/composants/composants_bibliotheque.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_bibliotheque.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_fichiers: $(TST)/composants/composants_fichiers.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_fichiers.c $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/interprete.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/ruban.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/console_bouchon.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_codage: $(TST)/composants/composants_codage.c $(OBJ)/codage.o $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_codage.c $(OBJ)/codage.o $(OBJ)/compilateur.o $(OBJ)/programme.o $(OBJ)/bibliotheque.o $(OBJ)/fichiers.o $(OBJ)/fichiers_posix.o $(OBJ)/contexte_exec.o $(OBJ)/pile.o $(OBJ)/donnees.o $(OBJ)/decompilateur.o $(OBJ)/horloge_bouchon.o $(OBJ)/rcim.o $(OBJ)/symboles.o $(OBJ)/erreurs.o $(OBJ)/objets.o $(OBJ)/memoire_posix.o $(LDLIBS) -o $@

$(SUITES_BIN)/composants_taches: $(TST)/composants/composants_taches.c $(OBJ)/taches.o $(ENTETES) | $(SUITES_BIN)
	$(CC) $(CFLAGS_SUITES) $(TST)/composants/composants_taches.c $(OBJ)/taches.o $(LDLIBS) -o $@

SUITES := composants_objets representation_rcim composants_symboles composants_erreurs \
          composants_compilateur_2a composants_compilateur_2b composants_compilateur_2c composants_compilateur_2d \
          composants_compilateur_t1600 composants_compilateur_limites historiques_erreurs composants_decompilateur \
          historiques_decompilation composants_programme composants_contexte composants_donnees \
          composants_interprete composants_entrees_sorties composants_horloge composants_analyseur \
          composants_moniteur composants_nombres plateforme_fichiers composants_bibliotheque \
          composants_fichiers composants_codage composants_taches

tests: $(addprefix $(SUITES_BIN)/,$(SUITES)) | essais
	@echecs=0; \
	for s in $(SUITES); do \
	    (cd .. && ./posix/$(SUITES_BIN)/$$s) || echecs=$$((echecs + 1)); \
	done; \
	echo "BILAN : $(words $(SUITES)) suite(s), $$echecs suite(s) en echec"; \
	test $$echecs -eq 0

clean:
	rm -rf $(OBJ) $(SUITES_BIN) essais ruban_PERF
