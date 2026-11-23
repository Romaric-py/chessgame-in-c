- Stocker l'état en échec ou pas de chaque roi dans la board ??

## A faire

### Core

Notes: Polyglot Opening Books, CAISSA Book Creator, EndGame TableBases

- Implémenter le protocole UCI (Universal Chess Interface) (WIP)
  - [x] Parser go depth N. 
  - Implémenter l'approfondissement itératif.
  - Ajouter stop avec un mécanisme d'interruption.
  - Ajouter go movetime
  - Ajouter go nodes.
  - Ajouter go infinite.
  - Ajouter searchmoves.
  - Ajouter go position

- Créer une branche git qui explore la représentation bitboard pour la board et les pièces (__builtin_ctzll, __builtin_popcountll)

- Enregistrer les parties dans un format lisible et conventionnel (PGN)

### Interface
- Améliorer la TUI pour afficher mettre le dernier mouvement en surbrillance
- Implémenter une GUI (plus nécessaire, si on implémente le UCI)

### Améliorations
- 
- Ajouter un moteur d'évaluation plus avancé (apprentissage automatique, heuristiques, etc.)


