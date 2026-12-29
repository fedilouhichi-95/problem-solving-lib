# Changelog

Tous les changements notables de `psl` sont documentés dans ce fichier.

Le format suit [Keep a Changelog](https://keepachangelog.com/fr/1.1.0/) et le projet adhère au
[Versionnage sémantique](https://semver.org/lang/fr/).

## [Unreleased]

## [0.2.0] - 2026-12-29

### Ajouté

- Graphes : `LCA` (binary lifting), `bellman_ford`, `floyd_warshall` (avec `path`),
  `Dinic` (`max_flow`, `min_cut`).
- Chaînes : `suffix_array`, `lcp_array`, `SuffixAutomaton`.
- Géométrie : `Point`, `cross`, `dot`, `orientation`, `convex_hull`, `polygon_area2`.
- Exemples exécutables (`examples/`) et benchmarks reproductibles (`benchmarks/psl_bench`).
- Installation CMake (`find_package(psl 0.2 CONFIG REQUIRED)`, cible `psl::psl`) et fichier
  `pkg-config` (`psl.pc`), test consommateur `tests/package-test`.
- `CMakePresets.json` (`debug`, `release`, `asan`, `no-int128`) et `.editorconfig`.
- Tests de cas limites par module, tests de propriété déterministes, test du header maître,
  tests des opérateurs de flux et option `PSL_TEST_NO_INT128`.
- CI multi-plateforme : GCC (Debug/Release), Clang, AppleClang, MSVC, ASan+UBSan, repli sans
  `__int128`, vérification `clang-format` 18.1.8, couverture `gcovr`, installation et
  consommation du paquet.
- Workflows : build Doxygen sur pull request, release GitHub sur tag `v*`, Dependabot.
- Documentation : `CHANGELOG.md`, `SECURITY.md`, `CODEOWNERS`, Doxygen complété (namespace,
  `PSL_DEBUG`, opérateurs de flux, champs de `MSTResult`) et README aligné sur le code.

### Corrigé

- `SegmentTree` : plus de segfault à la construction depuis une entrée vide.
- `Combinatorics` : validation de `max_n` et `mod` avant allocation ; rejet de `max_n >= mod`.
- `mul_mod` : validation du modulo, normalisation des opérandes et repli portable exact par
  doublement binaire (testé via `PSL_NO_INT128`).
- `modpow` : rejet des exposants négatifs ; `mod_inverse` : vérification de l'existence de
  l'inverse.
- `sieve_of_eratosthenes` et `prime_factorization` : suppression des débordements de `p*p`
  et `d*d`, factorisation par 2 puis nombres impairs.
- `dijkstra` : sentinelle `psl::INF`, rejet des poids négatifs, protection contre l'overflow.
- `kruskal_mst` : `n < 0` lève `std::invalid_argument`, comportement de `n == 0` documenté.
- Contrats d'entrée des parcours (voisins hors bornes ignorés) documentés et testés.
- CMake : les warnings stricts ne fuient plus vers les consommateurs, flags dupliqués retirés,
  `BUILD_TESTS` par défaut uniquement pour le projet top-level.

### Modifié

- Version du projet : `0.2.0`.
- `operator<<` de `utils/io.hpp` désactivables avec `PSL_DISABLE_STREAM_OPERATORS`.
- Formatage global avec `clang-format` 18.1.8.

## [0.1.0] - 2026-12-28

### Ajouté

- Version initiale : `UnionFind`, `SegmentTree`, `FenwickTree`, `SparseTable`, BFS/DFS,
  Dijkstra, Kruskal MST, tri topologique, théorie des nombres (dont `mul_mod`, `modpow`,
  crible, factorisation, inverse modulaire), `Combinatorics`, KMP, Z-function, utilitaires
  (types, constantes, I/O, debug), tests Catch2, CI Linux/Windows et documentation Doxygen.
