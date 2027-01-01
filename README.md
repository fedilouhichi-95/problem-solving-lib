<p align="center">
  <img src="assets/banner.svg" alt="psl — Problem Solving Library for C++" width="100%">
</p>

<p align="center">
  <a href="https://github.com/fedilouhichi-95/problem-solving-lib/actions/workflows/ci.yml"><img alt="CI" src="https://github.com/fedilouhichi-95/problem-solving-lib/actions/workflows/ci.yml/badge.svg"></a>
  <a href="https://fedilouhichi-95.github.io/problem-solving-lib/"><img alt="Docs" src="https://github.com/fedilouhichi-95/problem-solving-lib/actions/workflows/docs.yml/badge.svg"></a>
  <a href="LICENSE"><img alt="License: MIT" src="https://img.shields.io/badge/License-MIT-blue.svg"></a>
  <a href="https://en.cppreference.com/w/cpp/compiler_support/17"><img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-blue.svg"></a>
  <img alt="Header-only" src="https://img.shields.io/badge/header--only-yes-success.svg">
  <a href="https://github.com/fedilouhichi-95/problem-solving-lib/releases"><img alt="Release" src="https://img.shields.io/github/v/release/fedilouhichi-95/problem-solving-lib?include_prereleases"></a>
  <a href="CONTRIBUTING.md"><img alt="PRs Welcome" src="https://img.shields.io/badge/PRs-welcome-brightgreen.svg"></a>
</p>

<p align="center">
  Une bibliothèque C++17 <strong>header-only</strong>, testée et documentée, pour la résolution de problèmes algorithmiques — programmation compétitive, entretiens techniques, LeetCode, Codeforces, AtCoder.
</p>

> **English summary** — `psl` is a header-only C++17 library of algorithms and data structures for competitive programming and technical interviews: tested with Catch2, benchmarked, documented with Doxygen, and released under MIT. The full documentation is in French; see [API reference](#-référence-api) and [online docs](https://fedilouhichi-95.github.io/problem-solving-lib/).

<p align="center">
  <a href="#-pourquoi-psl">Pourquoi psl</a> ·
  <a href="#-installation">Installation</a> ·
  <a href="#-démarrage-rapide">Démarrage rapide</a> ·
  <a href="#-référence-api">Référence API</a> ·
  <a href="#-benchmarks">Benchmarks</a> ·
  <a href="#%EF%B8%8F-roadmap">Roadmap</a> ·
  <a href="#-contribuer">Contribuer</a>
</p>

---

## 📖 Sommaire

- [Pourquoi psl ?](#-pourquoi-psl)
- [Installation](#-installation)
- [Démarrage rapide](#-démarrage-rapide)
- [Architecture du projet](#-architecture-du-projet)
- [Référence API](#-référence-api)
  - [Data Structures](#data-structures)
  - [Graph](#graph)
  - [Math](#math)
  - [String](#string)
  - [Geometry](#geometry)
  - [Utils](#utils)
- [Benchmarks](#-benchmarks)
- [Comparaison](#-comparaison)
- [Documentation complète](#-documentation-complète)
- [Roadmap](#%EF%B8%8F-roadmap)
- [Contribuer](#-contribuer)
- [Historique des étoiles](#-historique-des-étoiles)
- [Licence](#-licence)

---

## 🤔 Pourquoi psl ?

| | |
|---|---|
| 🧩 **Header-only** | Aucune compilation ni linkage séparé — `#include <psl/psl.hpp>` et c'est prêt. |
| 🧪 **Testé** | Tests unitaires, cas limites et tests de propriété Catch2, exécutés en CI sur Linux (GCC/Clang), macOS et Windows, avec ASan/UBSan et repli sans `__int128`. |
| 📚 **Documenté** | Commentaires Doxygen sur toute l'API publique + documentation HTML générée automatiquement. |
| ⚙️ **C++17 moderne** | `std::optional`, `constexpr`, templates génériques, zéro allocation manuelle. |
| 📦 **Intégrable** | `FetchContent`, `add_subdirectory`, `find_package(psl CONFIG)` après installation, `pkg-config`, ou simple copie de `include/`. |
| 🧠 **Pensé pour la CP** | Signatures courtes, complexités indiquées, exceptions documentées. |
| 🔓 **MIT** | Utilisable librement, y compris en contexte commercial. |

## 📦 Installation

Prérequis : compilateur C++17 (GCC ≥ 9, Clang ≥ 10, AppleClang ≥ 12, MSVC 2019+) et CMake ≥ 3.14 pour l'intégration CMake.

### Option 1 — CMake `FetchContent` (recommandé)

```cmake
include(FetchContent)

FetchContent_Declare(
    psl
    GIT_REPOSITORY https://github.com/fedilouhichi-95/problem-solving-lib.git
    GIT_TAG        v0.2.0
)
FetchContent_MakeAvailable(psl)

target_link_libraries(your_target PRIVATE psl::psl)
```

### Option 2 — Installation locale puis `find_package`

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=OFF
cmake --install build --prefix /chemin/vers/prefix
```

```cmake
find_package(psl 0.2 CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE psl::psl)
```

Avec `-DCMAKE_PREFIX_PATH=/chemin/vers/prefix`. Vérification `pkg-config` :

```bash
PKG_CONFIG_PATH=/chemin/vers/prefix/lib/pkgconfig pkg-config --modversion psl
# 0.2.0
```

### Option 3 — Git submodule

```bash
git submodule add https://github.com/fedilouhichi-95/problem-solving-lib.git external/psl
```

```cmake
add_subdirectory(external/psl)
target_link_libraries(your_target PRIVATE psl::psl)
```

### Option 4 — Copie directe des headers (idéal pour Codeforces/AtCoder)

```bash
g++ -std=c++17 -I path/to/include main.cpp -o main
```

## 🚀 Démarrage rapide

```cpp
#include <psl/psl.hpp>
#include <iostream>

int main() {
    psl::fast_io();

    // Union-Find
    psl::dsu dsu(5);
    dsu.unite(0, 1);
    dsu.unite(1, 2);
    std::cout << "0 et 2 connectés ? " << dsu.connected(0, 2) << "\n";

    // Graphe pondéré + Dijkstra
    std::vector<std::vector<std::pair<int, long long>>> adj(3);
    adj[0] = {{1, 4}, {2, 1}};
    adj[2] = {{1, 1}};
    auto dist = psl::dijkstra(adj, 0);
    std::cout << "Distance 0 -> 1 : " << dist[1] << "\n"; // 2 (via 0->2->1)
}
```

## 🏗️ Architecture du projet

```
include/psl/
├── data_structures/   # UnionFind, SegmentTree, FenwickTree, SparseTable
├── graph/             # bfs/dfs, Dijkstra, Kruskal, tri topologique, LCA,
│                      # Bellman-Ford, Floyd-Warshall, Dinic
├── math/              # théorie des nombres, combinatoire
├── string/            # KMP, Z-function, suffix array/LCP, suffix automaton
├── geometry/          # Point, produits scalaire/vectoriel, enveloppe convexe, aire
├── utils/             # fast I/O, macros de debug, constantes, alias de types
└── psl.hpp            # header agrégateur — #include <psl/psl.hpp>
examples/              # 4 exemples exécutables (CMake -DBUILD_EXAMPLES=ON)
benchmarks/            # harnais psl_bench (CMake -DBUILD_BENCHMARKS=ON)
tests/                 # suite Catch2 + tests/package-test (consommateur installé)
cmake/                 # helpers CMake (warnings) et config d'installation
```

## 📚 Référence API

Conventions communes :

- Les indices de sommets hors `[0, V)` sont rejetés par `std::out_of_range` pour les paramètres source/racine, et ignorés lorsqu'ils apparaissent comme voisins ou extrémités d'arêtes (documenté par fonction).
- Les entrées invalides (tailles négatives, poids négatifs quand interdits, modulo non positif) lèvent `std::invalid_argument`.
- `psl::INF = std::numeric_limits<long long>::max() / 2` est la sentinelle d'inatteignabilité des algorithmes de plus court chemin.

### Data Structures

| Classe / alias | Header | Description | Complexité |
|---|---|---|---|
| `UnionFind` / `psl::DSU`, `psl::dsu` | `data_structures/union_find.hpp` | Union-Find avec path compression + union by size | O(α(n)) amorti |
| `SegmentTree<T, Merge>` / `psl::SegTree`, `psl::segtree` | `data_structures/segment_tree.hpp` | Segment tree générique (somme, min, max, merge personnalisé) | O(log n) update/query |
| `FenwickTree` / `psl::BIT`, `psl::bit` | `data_structures/fenwick_tree.hpp` | Binary Indexed Tree — sommes de préfixe et de plage | O(log n) update/query |
| `SparseTable<T, Merge>` / `psl::sparse_table` | `data_structures/sparse_table.hpp` | Requêtes idempotentes statiques (min/max/gcd) | O(n log n) construction, O(1) query |

```cpp
struct MinOp { int operator()(int a, int b) const { return std::min(a, b); } };

psl::segtree<int, MinOp> st(std::vector<int>{5, 2, 8, 1, 9, 3}, /*identity=*/1'000'000'000);
st.query(0, 6);   // -> 1
st.update(3, 10);
st.query(0, 6);   // -> 2
```

### Graph

| Fonction / classe | Header | Description | Complexité |
|---|---|---|---|
| `bfs(adj, source)` | `graph/bfs_dfs.hpp` | Distances depuis la source | O(V + E) |
| `dfs(adj, source)` | `graph/bfs_dfs.hpp` | Ordre de visite en profondeur | O(V + E) |
| `dijkstra(adj, source)` | `graph/dijkstra.hpp` | Plus court chemin, poids ≥ 0 ; inatteignable = `psl::INF` ; lève `invalid_argument` sur poids négatif | O((V + E) log V) |
| `kruskal_mst(n, edges)` | `graph/mst.hpp` | Arbre couvrant minimal (réutilise `UnionFind`), `n < 0` lève `invalid_argument` | O(E log E) |
| `topo_sort(dag)` | `graph/topo_sort.hpp` | Tri topologique (Kahn), `std::nullopt` si cycle | O(V + E) |
| `LCA(tree, root)` | `graph/lca.hpp` | Ancêtre commun le plus bas par binary lifting (`query`, `depth`, `kth_ancestor`, `distance`) | O(n log n) précalcul, O(log n) requête |
| `bellman_ford(n, edges, source)` | `graph/bellman_ford.hpp` | Plus courts chemins avec poids négatifs et détection de cycle négatif atteignable | O(n·E) |
| `floyd_warshall(weight)` | `graph/floyd_warshall.hpp` | Plus courts chemins tous couples, reconstruction de chemin (`path`), cycles négatifs | O(n³) |
| `Dinic(n)` | `graph/dinic.hpp` | Flot maximum et coupe minimale (`max_flow`, `min_cut`) | O(V²·E) |

```cpp
std::vector<psl::Edge> edges = {{0,1,1}, {1,2,4}, {2,3,2}, {0,3,3}};
auto res = psl::kruskal_mst(4, edges);
std::cout << res.total_weight << "\n"; // 6
```

### Math

| Fonction / classe | Header | Description | Complexité |
|---|---|---|---|
| `gcd`, `lcm`, `mul_mod` | `math/number_theory.hpp` | PGCD, PPCM, multiplication modulaire sans overflow (repli portable si besoin) | O(log min(a,b)) / O(log mod) sans `__int128` |
| `modpow(base, exp, mod)` | `math/number_theory.hpp` | Exponentiation rapide modulaire ; `exp < 0` ou `mod <= 0` lève `invalid_argument` | O(log exp) |
| `sieve_of_eratosthenes(n)` | `math/number_theory.hpp` | Crible des nombres premiers | O(n log log n) |
| `prime_factorization(n)` | `math/number_theory.hpp` | Décomposition en facteurs premiers | O(√n) |
| `mod_inverse(a, mod)` | `math/number_theory.hpp` | Inverse modulaire (petit théorème de Fermat) ; lève `invalid_argument` si `mod <= 1` ou `gcd(a, mod) != 1` | O(log mod) |
| `Combinatorics` | `math/combinatorics.hpp` | `nCr` / `nPr` précalculés modulo p ; lève `invalid_argument` si `max_n < 0`, `mod <= 0` ou `max_n >= mod` | O(N + log mod) précalcul, O(1) requête |

```cpp
psl::Combinatorics comb(100);
comb.nCr(5, 2); // 10
```

### String

| Fonction / classe | Header | Description | Complexité |
|---|---|---|---|
| `kmp_search(text, pattern)` | `string/kmp.hpp` | Recherche de motif (Knuth-Morris-Pratt) | O(n + m) |
| `kmp_prefix_function(s)` | `string/kmp.hpp` | Fonction de préfixe KMP | O(n) |
| `z_function(s)` | `string/z_function.hpp` | Fonction Z | O(n) |
| `suffix_array(s)`, `lcp_array(s, sa)` | `string/suffix_array.hpp` | Suffix array (doubling) et LCP (Kasai) | O(n log n) / O(n) |
| `SuffixAutomaton(s)` | `string/suffix_automaton.hpp` | `contains`, `count_occurrences`, `count_distinct_substrings`, `longest_common_substring` | O(n log |Σ|) construction |

### Geometry

| Fonction / type | Header | Description | Complexité |
|---|---|---|---|
| `Point` | `geometry/geometry.hpp` | Point/vecteur entier (`long long`) | O(1) |
| `cross`, `dot`, `orientation` | `geometry/geometry.hpp` | Produits vectoriel/scalaire et orientation | O(1) |
| `convex_hull(points)` | `geometry/geometry.hpp` | Enveloppe convexe (Andrew), CCW, sans points colinéaires | O(n log n) |
| `polygon_area2(poly)` | `geometry/geometry.hpp` | Aire signée doublée (shoelace) | O(n) |

### Utils

| Fonction / macro | Header | Description |
|---|---|---|
| `ll`, `ull`, `pii`, `pll`, `vi`, `vll`, `vvi`, `vvll` | `utils/types.hpp` | Alias de types pratiques |
| `fast_io()` | `utils/io.hpp` | Désynchronise `cin`/`cout` pour accélérer les I/O |
| `operator<<` (vector, pair, map) | `utils/io.hpp` | Affichage direct des conteneurs standards ; définir `PSL_DISABLE_STREAM_OPERATORS` pour désactiver |
| `PSL_DEBUG(x)` | `utils/debug.hpp` | Debug print conditionnel (actif avec `-DPSL_LOCAL`) |
| `MOD`, `MOD2`, `INF`, `EPS` | `utils/constants.hpp` | Constantes usuelles (`INF` = sentinelle d'inatteignabilité) |

> 💡 Exemples exécutables : [`examples/quickstart.cpp`](examples/quickstart.cpp), [`examples/data_structures.cpp`](examples/data_structures.cpp), [`examples/graph_algorithms.cpp`](examples/graph_algorithms.cpp), [`examples/math_and_strings.cpp`](examples/math_and_strings.cpp). Tests de référence : [`tests/`](tests/).

## 📊 Benchmarks

Harnais reproductible sans dépendance externe (`std::chrono::steady_clock`, sortie déterministe) :

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_BENCHMARKS=ON
cmake --build build --target psl_bench
./build/benchmarks/psl_bench
```

Résultats indicatifs mesurés le 2026-12-29 (Linux x86_64, GCC 13.3, `-O3`, un seul cœur, valeurs sujettes à variation) :

| Opération | Taille | Temps |
|---|---|---|
| `SegmentTree::query` (100 000 requêtes aléatoires) | n = 10⁶ | ≈ 34,6 ms |
| `dijkstra` | V = 10⁵, E = 10⁵ | ≈ 9,6 ms |
| `sieve_of_eratosthenes` | n = 10⁷ | ≈ 42,2 ms |
| `UnionFind::unite` (10⁶ unions) | n = 10⁶ | ≈ 8,7 ms |

## 🆚 Comparaison

| | **psl** | Templates personnels copier-coller | AtCoder Library (ACL) | KACTL |
|---|---|---|---|---|
| Intégration CMake | ✅ | ❌ | Partielle | ❌ |
| Tests automatisés | ✅ Catch2 + CI | ❌ | ✅ | ❌ |
| Documentation générée | ✅ Doxygen | ❌ | Limitée | ❌ (notebook PDF) |
| Usage visé | CP + projets réels + entretiens | CP uniquement | CP (AtCoder) | ICPC (notebook imprimé) |
| Licence | MIT | — | MIT | Variable |

*(psl ne remplace pas ACL ou KACTL sur leurs terrains respectifs — l'objectif est une bibliothèque généraliste, testée, qui s'intègre aussi bien dans un vrai projet CMake que dans une soumission en ligne.)*

## 📄 Documentation complète

La documentation Doxygen complète (toutes les classes, fonctions, paramètres) est générée automatiquement et publiée sur GitHub Pages à chaque merge sur `main` :

**👉 https://fedilouhichi-95.github.io/problem-solving-lib/**

## 🗺️ Roadmap

- [x] Structures de données de base (Union-Find, Segment Tree, Fenwick Tree, Sparse Table)
- [x] Algorithmes de graphes (BFS/DFS, Dijkstra, MST, tri topologique)
- [x] LCA (Lowest Common Ancestor) & Binary Lifting
- [x] Algorithmes de flot (Dinic + coupe minimale)
- [x] Suffix Array & Suffix Automaton
- [x] Bellman-Ford & Floyd-Warshall
- [x] Convex Hull & géométrie de base
- [x] Théorie des nombres & combinatoire
- [x] KMP & Z-function
- [x] Tests Catch2 + CI multiplateforme (Linux, macOS, Windows ; sanitizers ; coverage)
- [x] Benchmarks publiés
- [ ] Package `vcpkg` / `Conan` (prévu pour une version ultérieure)

Une idée à proposer ? [Ouvre une issue](https://github.com/fedilouhichi-95/problem-solving-lib/issues/new/choose).

Voir aussi le [CHANGELOG](CHANGELOG.md) et la politique de [sécurité](SECURITY.md).

## 🤝 Contribuer

Les contributions sont bienvenues, qu'il s'agisse d'un nouveau module, d'une correction de bug, d'un test manquant ou d'une amélioration de la documentation. Merci de lire le [guide de contribution](CONTRIBUTING.md) et le [code de conduite](CODE_OF_CONDUCT.md) avant d'ouvrir une pull request.

## ⭐ Historique des étoiles

[![Star History Chart](https://api.star-history.com/svg?repos=fedilouhichi-95/problem-solving-lib&type=Date)](https://star-history.com/#fedilouhichi-95/problem-solving-lib&Date)

## 📄 Licence

Ce projet est sous licence **MIT**. Voir [LICENSE](LICENSE) pour les détails.
