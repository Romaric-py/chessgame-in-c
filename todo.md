## A faire

### Core

Notes: Polyglot Opening Books, CAISSA Book Creator, EndGame TableBases

- Implémenter le protocole UCI (Universal Chess Interface) (WIP)

- Créer une branche git qui explore la représentation bitboard pour la board et les pièces (__builtin_ctzll, __builtin_popcountll)

- Enregistrer les parties dans un format lisible et conventionnel (PGN)

### Interface
- Améliorer la TUI pour afficher mettre le dernier mouvement en surbrillance
- Implémenter une GUI (plus nécessaire, si on implémente le UCI)

### Améliorations
- 
- Ajouter un moteur d'évaluation plus avancé (apprentissage automatique, heuristiques, etc.)

### WIP
- Protocol UCI
  - Mettre un compteur global de nombre de positions évaluées
  - Checker le temps restant après 1024 noeuds pour éviter de dépasser le temps alloué

