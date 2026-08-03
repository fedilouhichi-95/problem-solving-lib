# Contribuer à psl

Merci de vouloir contribuer ! Ce document explique comment proposer un nouveau module, corriger un bug, ou améliorer la documentation.

## Avant de commencer

Pour un ajout **majeur** (nouveau module, nouvel algorithme), ouvre d'abord une [issue](https://github.com/fedilouhichi-95/problem-solving-lib/issues/new/choose) pour discuter de l'approche avant d'écrire du code — ça évite le travail perdu si l'implémentation ou l'API doit changer.

Pour une correction de bug, une typo, ou un test manquant, tu peux directement ouvrir une pull request.

## Mise en place de l'environnement

```bash
git clone https://github.com/fedilouhichi-95/problem-solving-lib.git
cd problem-solving-lib
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Conventions de code

- **Namespace** : tout le code public vit dans `psl::`.
- **Fichiers** : un `#pragma once` en première ligne de chaque header.
- **Nommage** : `PascalCase` pour les classes/structs, `snake_case` pour les fonctions, variables et fichiers.
- **Style** : le projet fournit un [`.clang-format`](.clang-format) — lance `clang-format -i` sur tes fichiers avant de committer.
- **Documentation** : chaque classe et fonction publique doit avoir un commentaire Doxygen (`///` ou `/** */`) décrivant les paramètres, la valeur de retour et la **complexité**.
- **C++17** : pas de dépendance externe, pas d'allocation manuelle (`new`/`delete`), préfère les conteneurs standards.

## Tests

Toute nouvelle fonctionnalité doit être accompagnée de tests Catch2 dans `tests/`, avec :
- au moins un cas nominal,
- au moins un cas limite (tableau vide, valeur unique, graphe déconnecté, etc.).

La CI doit passer sur Linux **et** Windows avant qu'une PR puisse être fusionnée.

## Convention de commit

Le projet suit [Conventional Commits](https://www.conventionalcommits.org/) :

```
feat(graph): ajoute l'algorithme de Bellman-Ford
fix(segment-tree): corrige l'update sur intervalle vide
docs(readme): met à jour la table de complexité
test(math): ajoute des cas limites pour modpow
```

## Checklist avant d'ouvrir une pull request

- [ ] Le code compile sans warning (`-Wall -Wextra`)
- [ ] `ctest` passe entièrement en local
- [ ] Les nouvelles fonctions/classes ont des commentaires Doxygen
- [ ] Le README (table de référence API) est mis à jour si l'API publique change
- [ ] Le code est formaté avec `clang-format`

## Code de conduite

Ce projet suit le [Code de Conduite](CODE_OF_CONDUCT.md). En participant, tu acceptes de le respecter.
