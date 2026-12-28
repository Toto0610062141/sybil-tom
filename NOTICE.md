# Provenance et licences

SYBIL TOM est publié sous **GNU GPL v3** (voir `LICENSE`). Voici, composant
par composant, d'où vient chaque partie et dans quelles conditions elle est
diffusée.

## Code du moteur (`*.tom`)

Code écrit pour ce projet, en langage TOM, dans la lignée des moteurs SYBIL
de l'auteur. Les idées de recherche venues d'autres moteurs (par exemple
ProbCut, lu dans Stockfish et Revolution) sont des **algorithmes** : elles
ont été réécrites en TOM, jamais copiées ; les commentaires du code
(`search.tom`) indiquent ces sources d'idées. La publication de l'ensemble
sous GPL v3 lève de toute façon toute ambiguïté.

## Ancien réseau (`nnue_sybil.txt`, inactif par défaut)

Poids de l'ancienne NNUE (option `UseNNUE`, à `false` par défaut : cette
évaluation a été mesurée perdante et n'est pas celle qui joue). Corpus
d'entraînement : parties de **Stockfish contre lui-même**, étiquetées par
Stockfish (profondeurs 8 puis 10 selon les générations du corpus) — les
protocoles complets sont décrits dans la documentation du projet
(génération, déduplication, calibration). Stockfish est sous GPL v3 ;
ses évaluations sont des scores, et les poids résultants sont diffusés ici
sous GPL v3 avec ce crédit.

## Nouveau réseau (`reseau_tom.bin`, celui qui joue)

Entraîné sur 155,8 millions de positions calmes tirées de la **base
d'évaluations de Lichess**, publiée en **CC0** (les évaluations proviennent
de Stockfish). Aucune restriction de diffusion sur ces données ; crédit à
Lichess pour la base et à Stockfish pour les évaluations.

## Livre d'ouvertures

Aucun livre binaire n'est distribué dans ce dépôt. Le module `livre.tom`
(code de l'auteur) sait lire au format Polyglot les livres que
l'utilisateur lui fournit.

## Tables de finales

Aucune table Syzygy n'est distribuée. Le module `kpk.tom` contient une
table roi-pion contre roi construite par le projet lui-même.

## Mesures

Stockfish 17.1 (GPL v3) a servi d'adversaire et d'étiqueteur pour les
mesures publiées dans le README ; il n'est ni inclus ni requis pour faire
fonctionner le moteur.
