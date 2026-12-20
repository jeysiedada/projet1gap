# Décisions — AN1-35 : Le livreur des routes défoncées

## Semaine 3 (14 – 20 décembre 2026) — Gestion des tronçons de route en mémoire
- **Problème** : représenter et détruire plusieurs sortes de tronçons (`RouteSaine`, `NidDePoule`, `BonusRoute`) pendant la course sans fuite mémoire et sans dépendance à la fenêtre graphique (`NKWindow`, `NKCanvas`, `NKGui`).
- **Option A** : stocker des pointeurs bruts (`Troncon*`) et libérer manuellement avec `delete`.
- **Option B** : utiliser `std::vector<std::unique_ptr<Troncon>>` dans `regles/Route.hpp`.
- **Choix** : Option B (`std::vector<std::unique_ptr<Troncon>>`).
- **Raison** : la mémoire est libérée automatiquement à la destruction de l'objet `Course`, ce qui évite les fuites mémoire et reste plus simple à maintenir pour notre binôme.