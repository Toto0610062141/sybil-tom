# SYBIL TOM — version renforcée

Moteur d'échecs UCI écrit en **TOM** (langage maison, compilateur tomc 2.0.0).

Cette version conserve intégralement le moteur SYBIL TOM d'origine
(évaluation classique complète, recherche avec correction d'évaluation et
ProbCut, livre Polyglot, table KPK — le tout réactivable par l'option
`NoyauRapide = false`) et lui ajoute un **noyau rapide** qui joue par
défaut : position en plans de bits, recherche itérative et évaluation par
réseau de neurones.

## Le réseau

`reseau_tom.bin` — architecture 768 entrées × 4 seaux de roi → 256 × 2 →
8 sorties. Entraîné sur 155,8 millions de positions calmes tirées de la base
d'évaluations de Lichess (données CC0 ; les évaluations proviennent de
Stockfish). Le fichier doit se trouver dans le dossier courant au lancement
(les binaires des releases l'ont embarqué : aucun fichier à côté). Si le
réseau est absent, le moteur bascule sur son ancienne recherche et le
signale.

## Nouveautés de la v1.4 (1er janvier 2027)

- **Syzygy** : sondage des tables de finales à la racine (option UCI
  `SyzygyPath`, tables 3-4-5 pièces ; code Fathom sous licence MIT,
  voir `LICENSE-fathom.txt`). Les tables ne sont pas fournies.
- Protocole UCI durci : stop et quit réactifs dans tous les modes,
  conversion propre du ponder sur le chemin classique, positions
  illégales refusées à l'entrée.
- Table de transposition du noyau en 64 paquets : fini la copie
  intégrale de la table à chaque coup (à Hash 256, un `go depth 1`
  répété passe d'environ 0,55 s à 0,02 s).
- Clé Zobrist de la prise en passant alignée sur la convention
  Polyglot (mesuré : +34 Elo sur 192 parties, intervalle [−3 ; +73]).

Détails et mesures complètes : notes de la release v1.4.

## Construire

    TOM_CC=./cc-rapide.sh tomc build main.tom --link arret.c --link syzygy.c --link tbprobe.c -o sybil

Sans `TOM_CC`, la construction marche aussi, en plus lent. Le compagnon
`arret.c` (lié par `--link`) fournit le canal d'arrêt UCI : un fil lecteur
prend l'entrée standard, et la recherche s'interrompt dès qu'un `stop`
arrive (quelques millisecondes), au lieu d'attendre la fin de son budget.
Les compagnons `syzygy.c` et `tbprobe.c` (Fathom) fournissent le sondage
Syzygy. Pour Android (arm64, statique musl, réseau embarqué) :

    sh android/construire-android.sh <tomc> <sysroot-musl-arm64>

## Mesures (décembre 2026)

- Contre la version d'origine de SYBIL TOM : **+59 =0 −1 en 60 parties**
  (4 s + 0,04 s), soit environ +708 Elo — confirmé par une vérification
  indépendante, à la partie près.
- Contre Stockfish 17.1 réglé à `UCI_Elo 3000`, un fil, 10 s + 0,1 s :
  +70 Elo sur 120 parties sur la machine de développement ; −35 Elo sur
  40 parties (intervalle [−128 ; +53]) en vérification indépendante sur une
  machine plus lente.
- Sur téléphone Android : partie rapide nulle contre une version de
  développement récente de Stockfish.

L'échelle `UCI_Elo` de Stockfish est étalonnée à cadence plus lente : ce
n'est pas un classement CCRL.

## Plateformes

- Linux x86-64 (binaire dans les releases, réseau embarqué)
- Windows x86-64 (exécutable dans les releases ; garder `reseau_tom.bin`
  dans le même dossier que l'exécutable)
- Android arm64 (binaire statique musl dans les releases, pour DroidFish :
  copier le fichier dans `DroidFish/uci` et le choisir comme moteur)

## Licence

GNU GPL v3 — voir `LICENSE`, et `NOTICE.md` pour la provenance détaillée de
chaque composant (code, anciens et nouveaux poids, données d'entraînement).

Auteur : Thomas. Le langage TOM : https://github.com/Toto0610062141/TOM
