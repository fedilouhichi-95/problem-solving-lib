<p align="center">
  <img src="assets/banner.svg" alt="psl — Problem Solving Library for C++" width="100%">
</p>

<p align="center">
  <a href="https://github.com/fedilouhichi-95/problem-solving-lib/actions/workflows/ci.yml"><img alt="CI" src="https://github.com/fedilouhichi-95/problem-solving-lib/actions/workflows/ci.yml/badge.svg"></a>
  <a href="LICENSE"><img alt="License: MIT" src="https://img.shields.io/badge/License-MIT-blue.svg"></a>
  <a href="https://en.cppreference.com/w/cpp/compiler_support/17"><img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-blue.svg"></a>
  <img alt="Header-only" src="https://img.shields.io/badge/header--only-yes-success.svg">
  <a href="https://github.com/fedilouhichi-95/problem-solving-lib/releases"><img alt="Release" src="https://img.shields.io/github/v/release/fedilouhichi-95/problem-solving-lib?include_prereleases"></a>
  <a href="CONTRIBUTING.md"><img alt="PRs Welcome" src="https://img.shields.io/badge/PRs-welcome-brightgreen.svg"></a>
</p>

<p align="center">
  Une bibliothèque C++17 <strong>header-only</strong>, testée et documentée, pour la résolution de problèmes algorithmiques — compétitive programming, entretiens techniques, LeetCode, Codeforces, AtCoder.
</p>

<p align="center">
  <a href="#-pourquoi-psl">Pourquoi psl</a> ·
  <a href="#-installation">Installation</a> ·
  <a href="#-démarrage-rapide">Démarrage rapide</a> ·
  <a href="#-référence-api">Référence API</a> ·
  <a href="#-comparaison">Comparaison</a> ·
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
| 🧪 **Testé** | Chaque module est couvert par des tests unitaires Catch2, exécutés en CI sur Linux et Windows. |
| 📚 **Documenté** | Commentaires Doxygen sur toute l'API publique + documentation HTML générée automatiquement. |
| ⚙️ **C++17 moderne** | `std::optional`, `constexpr`, templates génériques, zéro allocation manuelle. |
| 🧠 **Pensé pour la CP** | Signatures courtes, complexités indiquées, compatible copier-coller pour Codeforces/AtCoder ou intégration CMake propre pour un vrai projet. |
| 🔓 **MIT** | Utilisable librement, y compris en contexte commercial. |

## 📦 Installation

### Option 1 — CMake `FetchContent` (recommandé)

```cmake
include(FetchContent)

FetchContent_Declare(
    psl
    GIT_REPOSITORY https://github.com/fedilouhichi-95/problem-solving-lib.git
    GIT_TAG        main
)
FetchContent_MakeAvailable(psl)

target_link_libraries(your_target PRIVATE psl::psl)
```

### Option 2 — Git submodule

```bash
git submodule add https://github.com/fedilouhichi-95/problem-solving-lib.git external/psl
```

```cmake
add_subdirectory(external/psl)
target_link_libraries(your_target PRIVATE psl::psl)
```

### Option 3 — Copie directe des headers (idéal pour Codeforces/AtCoder)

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
├── graph/             # bfs/dfs, Dijkstra, Kruskal MST, tri topologique
├── math/              # théorie des nombres, combinatoire
├── string/            # KMP, Z-function
├── utils/             # fast I/O, macros de debug, constantes
└── psl.hpp            # header agrégateur — #include <psl/psl.hpp>
```

## 📚 Référence API

### Data Structures

| Classe / alias | Header | Description | Complexité |
|---|---|---|---|
| `UnionFind` / `psl::dsu` | `data_structures/union_find.hpp` | Union-Find avec path compression + union by rank/size | O(α(n)) amorti |
| `SegmentTree<T, Merge>` / `psl::segtree` | `data_structures/segment_tree.hpp` | Segment tree générique (somme, min, max, ou merge personnalisé) | O(log n) update/query |
| `FenwickTree` / `psl::BIT` | `data_structures/fenwick_tree.hpp` | Binary Indexed Tree — sommes de préfixe et de plage | O(log n) update/query |
| `SparseTable<T>` / `psl::sparse_table` | `data_structures/sparse_table.hpp` | Requêtes idempotentes statiques (min/max/gcd) | O(n log n) construction, O(1) query |

```cpp
struct MinOp { int operator()(int a, int b) const { return std::min(a, b); } };

psl::segtree<int, MinOp> st({5, 2, 8, 1, 9, 3}, /*neutral=*/1e9);
st.query(0, 6);   // -> 1
st.update(3, 10);
st.query(0, 6);   // -> 2
```

### Graph

| Fonction | Header | Description | Complexité |
|---|---|---|---|
| `bfs(adj, source)` | `graph/bfs_dfs.hpp` | Distances depuis la source | O(V + E) |
| `dfs(adj, source)` | `graph/bfs_dfs.hpp` | Ordre de visite en profondeur | O(V + E) |
| `dijkstra(adj, source)` | `graph/dijkstra.hpp` | Plus court chemin, poids positifs | O((V + E) log V) |
| `kruskal_mst(n, edges)` | `graph/mst.hpp` | Arbre couvrant minimal (réutilise `UnionFind`) | O(E log E) |
| `topo_sort(dag)` | `graph/topo_sort.hpp` | Tri topologique (Kahn), détecte les cycles | O(V + E) |

```cpp
std::vector<psl::Edge> edges = {{0,1,1}, {1,2,4}, {2,3,2}, {0,3,3}};
auto res = psl::kruskal_mst(4, edges);
std::cout << res.total_weight << "\n"; // 6
```

### Math

| Fonction / classe | Header | Description | Complexité |
|---|---|---|---|
| `gcd`, `lcm` | `math/number_theory.hpp` | PGCD / PPCM | O(log min(a,b)) |
| `modpow(base, exp, mod)` | `math/number_theory.hpp` | Exponentiation rapide modulaire | O(log exp) |
| `sieve_of_eratosthenes(n)` | `math/number_theory.hpp` | Crible des nombres premiers | O(n log log n) |
| `prime_factorization(n)` | `math/number_theory.hpp` | Décomposition en facteurs premiers | O(√n) |
| `mod_inverse(a, mod)` | `math/number_theory.hpp` | Inverse modulaire (petit théorème de Fermat) | O(log mod) |
| `Combinatorics` | `math/combinatorics.hpp` | `nCr` / `nPr` précalculés modulo p | O(N) précalcul, O(1) requête |

```cpp
psl::Combinatorics comb(100);
comb.nCr(5, 2); // 10
```

### String

| Fonction | Header | Description | Complexité |
|---|---|---|---|
| `kmp_search(text, pattern)` | `string/kmp.hpp` | Recherche de motif (Knuth-Morris-Pratt) | O(n + m) |
| `z_function(s)` | `string/z_function.hpp` | Fonction Z | O(n) |

### Utils

| Fonction / macro | Header | Description |
|---|---|---|
| `fast_io()` | `utils/io.hpp` | Désynchronise `cin`/`cout` pour accélérer les I/O |
| `operator<<` (vector, pair, map) | `utils/io.hpp` | Affichage direct des conteneurs standards |
| `PSL_DEBUG(x)` | `utils/debug.hpp` | Debug print conditionnel (actif avec `-DPSL_LOCAL`) |
| `MOD`, `INF`, `EPS` | `utils/constants.hpp` | Constantes usuelles pour la CP |

> 💡 Chaque module a des exemples supplémentaires dans [`examples/`](examples/) et des tests de référence dans [`tests/`](tests/).

## 📊 Benchmarks

Les benchmarks ne sont pas encore publiés — c'est une contribution ouverte 🙌.

```bash
cmake -S . -B build -DBUILD_BENCHMARKS=ON
cmake --build build
./build/psl_bench
```

| Opération | Taille | Temps (à venir) |
|---|---|---|
| `SegmentTree::query` | n = 10⁶ | — |
| `dijkstra` | V = 10⁵, E = 10⁵ | — |
| `sieve_of_eratosthenes` | n = 10⁷ | — |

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
- [x] Théorie des nombres & combinatoire
- [x] KMP & Z-function
- [x] Tests Catch2 + CI multiplateforme
- [ ] LCA (Lowest Common Ancestor) & Binary Lifting
- [ ] Algorithmes de flot (Ford-Fulkerson / Dinic)
- [ ] Suffix Array & Suffix Automaton
- [ ] Bellman-Ford & Floyd-Warshall
- [ ] Convex Hull & géométrie de base
- [ ] Benchmarks publiés
- [ ] Package `vcpkg` / `Conan`

Une idée à proposer ? [Ouvre une issue](https://github.com/fedilouhichi-95/problem-solving-lib/issues/new/choose).

## 🤝 Contribuer

Les contributions sont bienvenues, qu'il s'agisse d'un nouveau module, d'une correction de bug, d'un test manquant ou d'une amélioration de la documentation. Merci de lire le [guide de contribution](CONTRIBUTING.md) et le [code de conduite](CODE_OF_CONDUCT.md) avant d'ouvrir une pull request.

## ⭐ Historique des étoiles

[![Star History Chart](https://api.star-history.com/svg?repos=fedilouhichi-95/problem-solving-lib&type=Date)](https://star-history.com/#fedilouhichi-95/problem-solving-lib&Date)

## 📄 Licence

Ce projet est sous licence **MIT**. Voir [LICENSE](LICENSE) pour les détails.
