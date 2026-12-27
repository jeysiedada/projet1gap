# Décisions — AN1-35 : Le livreur des routes défoncées

## Semaine 3 (14 – 20 décembre 2026) — Gestion des tronçons de route en mémoire
- **Problème** : représenter et détruire plusieurs sortes de tronçons (`RouteSaine`, `NidDePoule`, `BonusRoute`) pendant la course sans fuite mémoire et sans dépendance à la fenêtre graphique (`NKWindow`, `NKCanvas`, `NKGui`).
- **Option A** : stocker des pointeurs bruts (`Troncon*`) et libérer manuellement avec `delete`.
- **Option B** : utiliser `std::vector<std::unique_ptr<Troncon>>` dans `regles/Route.hpp`.
- **Choix** : Option B (`std::vector<std::unique_ptr<Troncon>>`).
- **Raison** : la mémoire est libérée automatiquement à la destruction de l'objet `Course`, ce qui évite les fuites mémoire et reste plus simple à maintenir pour notre binôme.

## 26Q105 :
# Decisions

## Semaine 3 : une seule base de code
- **Probleme :** chacun avait ecrit son prototype dans son coin, et un fichier a ete completement modifier (Type.h).
- **Option A :** garder les deux versions et les fusionner plus tard.
- **Option B :** une seule base, en modules separes, avec un responsable par module.
- **Choix :** option B.
- **Raison :** deux versions en parallele font perdre du temps et provoquent des conflits. La separation en modules est aussi exigee par le cadre (logique separee de l'ecran).

## Semaine 3 : la contrainte des 90 secondes
- **Probleme :** la partie dure exactement 90 secondes, mais la logique ne doit pas dependre de l'ecran.
- **Option A :** la logique lit l'horloge du systeme.
- **Option B :** la logique recoit le temps ecoule (`dt`) de l'exterieur.
- **Choix :** option B.
- **Raison :** le test console peut rejouer 90 secondes en quelques millisecondes.
## Semaine 4 : format de la sauvegarde
- Problème : garder le meilleur score entre deux lancements.
- Option A : des valeurs dans un ordre fixe.
- Option B : une clé et une valeur par ligne.
- Choix : option B. Parceque le fichier est lisible et on peut ajouter une donnée simplement sans casser la lecture.