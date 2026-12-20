# Documentation Guide

The PDF files are in `.claude/used_documentation/`. `CLAUDE.md` has the current list. If it names a document that is not in this guide, search that document in the same way and tell the user that this guide needs an update.

## Search a PDF

The PDF files are large, so search them before you read them. Run this command in Bash from the repository root. It prints the PDF page of each match and writes no files.

```bash
pdftotext -layout .claude/used_documentation/a_tour_of_cpp_3rd_edition.pdf - |
  LC_ALL=C awk -v RS='\f' -v pat='magic constants' \
  '{n=split($0,a,"\n"); for(i=1;i<=n;i++) if (a[i] ~ pat) print "PDF page " NR ": " a[i]}'
```

Then read the full page. Use the PDF page number for `-f` and `-l`:

```bash
pdftotext -layout -f 32 -l 32 .claude/used_documentation/a_tour_of_cpp_3rd_edition.pdf -
```

Extracted text can lose symbols in formulas. Use the `Read` tool with `pages` to see a formula as it is printed. This needs `pdftoppm` from Poppler. If `Read` reports that `pdftoppm` is not installed, tell the user, and do not cite a formula or a scanned page that you could not see.

## Cite a Document

| Document | Cite | Page to write |
| --- | --- | --- |
| *A Tour of C++* | Section, and advice number in brackets | PDF page - 13 |
| *C++ Software Design* | Guideline number | PDF page, written as `PDF p.` (the file has no printed page numbers) |
| *Beautiful C++* | Chapter and Core Guideline ID | Chapter start page from the table below |
| *Adaptation in Natural and Artificial Systems* | Chapter or section | PDF page minus the chapter offset (see its outline below) |
| *Genetic Algorithms in Search, Optimization, and Machine Learning* | Chapter | PDF page - 18 |
| *Genetic Algorithms for the Travelling Salesman Problem* | Section | PDF page + 128 |
| *An Analysis of Several Heuristics for the Traveling Salesman Problem* | Section or theorem | PDF page + 562 |
| *An Effective Implementation of the Lin-Kernighan Traveling Salesman Heuristic* | Section | PDF page |
| *On the Empirical Time Complexity of Finding Optimal Solutions vs. Proving Optimality* | Section | PDF page, written as `PDF p.` (the file has no printed page numbers) |
| *The Traveling Salesman Problem: A Computational Study* | Section | PDF page - 13 |
| *Introduction to Algorithms* | Section | PDF page - 21 |
| C++ Core Guidelines (online) | Rule ID | None |
| Keep a Changelog (online) | Version and section title | None |

## Architecture Topics

Use this table for the architecture review. Read the passage before you cite it. The *Beautiful C++* column gives the chapter and the Core Guideline.

| Topic | C++ Software Design | A Tour of C++ | Beautiful C++ |
| --- | --- | --- | --- |
| Responsibility and duplication | Guideline 2 | 3.2, p. 32 (modules with well-defined dependencies) | 2.1 (P.11) |
| Dependencies between modules | Guidelines 1, 2, 9 | 3.5 [2], p. 42 | None |
| Small interfaces | Guideline 3 | 3.2.2, p. 35 (a module gives access only to exported declarations) | 2.2 (I.23) |
| Member or nonmember function | Guideline 4 | 5.6 [6], p. 69 | None |
| Types, values, and hierarchies | Guidelines 20, 22 | 5.6 [2] and [4], p. 69 | 5.1 (P.4) |
| Ownership and lifetime | Guideline 22 | 5.6 [12], p. 69 | 3.1 (I.11), 5.6 (E.6) |
| Interchangeable algorithms | Guidelines 5, 19, 23 | 8.6, p. 117 (concepts) | 4.5 (T.1), 4.6 (T.10) |
| Error-handling strategy | None | 4.6 [7] and [13], p. 51 | 3.5 (E.28) |
| Testability and global state | Guidelines 4, 37, 38 | None | 3.2 (I.3) |
| Shared data and threads | None | 18.7, p. 253 | 2.5 (CP.3), 5.2 (P.10) |
| Cost of abstraction | Guidelines 29, 33, 36 | 5.6 [4], p. 69 | 5.5 (Per.7) |
| Premature abstraction | Guidelines 2, 5 | None | 2.6 (T.120) |
| Architecture document | Guideline 10 | None | None |

The online Core Guidelines add three rules on structure that *Beautiful C++* does not cover: SF.9 (no cyclic dependencies among source files), SF.20 (namespaces for logical structure), and C.4 (member functions only for access to the representation).

## A Tour of C++

Start with `a_tour_of_cpp_3rd_edition_critical_points.md` in the same folder. It groups the advice that applies to every project by topic, with the section and advice number of each rule. It has no page numbers. Use the table below to find the page, then read the rule in the PDF before you cite it.

Most chapters end with an "Advice" section. Start there, then read the section that the advice refers to.

| Topic | Advice section | Printed page |
| --- | --- | --- |
| Functions, names, constants, comments | 1.10 | 19 |
| User-defined types | 2.6 | 28 |
| Headers, namespaces, arguments | 3.5 | 42 |
| Errors, assertions, `noexcept` | 4.6 | 51 |
| Classes | 5.6 | 69 |
| Copy, move, and resources | 6.7 | 85 |
| Templates | 7.5 | 102 |
| Concepts | 8.6 | 117 |
| Algorithms | 13.7 | 183 |
| Pointers and containers | 15.5 | 212 |
| Numerics and random numbers | 17.10 | 235 |
| Concurrency | 18.7 | 253 |

## C++ Software Design

Iglberger, O'Reilly. File: `cpp_software_design_1st_edition.pdf`. This book is about dependencies and structure, not syntax. It is the primary source for the architecture review. Search for `Guideline N:` to find a guideline. Each one ends with a summary box.

Guidelines 1 to 5 (change, interfaces, testability, extension) apply to most code. Guidelines 2 and 5 also warn against abstraction that the project does not need yet. Use the design pattern guidelines only when the code has several types or interchangeable algorithms.

| Guideline | PDF page | Title or content |
| --- | --- | --- |
| 1 | 19 | Understand the importance of software design. Modules do not repair a bad structure (PDF p. 28) |
| 2 | 29 | Design for change: single responsibility, no duplication |
| 3 | 47 | Separate interfaces to avoid artificial coupling |
| 4 | 52 | Design for testability: prefer nonmember, non-friend functions |
| 5 | 61 | Design for extension: the open-closed principle |
| 6 to 8 | 77, 87, 92 | Expected behavior of abstractions, concepts, and overload sets |
| 9 | 99 | Ownership of abstractions: low-level details depend on high-level abstractions |
| 10 | 118 | Consider creating an architectural document |
| 11 to 14 | 126, 133, 142, 147 | Purpose, misconceptions, and names of design patterns |
| 15 to 18 | 154, 167, 181, 196 | Addition of types or operations, Visitor, and `std::variant` |
| 19 | 207 | Use Strategy to isolate how things are done. Policy-based design is its compile-time form |
| 20 | 236 | Favor composition over inheritance |
| 21 | 239 | Use Command to isolate what things are done |
| 22 | 254 | Prefer value semantics over reference semantics |
| 23 | 267 | Prefer a value-based Strategy and Command. `std::function` has a performance cost |
| 24 to 27 | 284, 299, 320, 340 | Adapter, Observer, and CRTP |
| 28, 29 | 352, 374 | Bridge, and its performance |
| 30, 31 | 382, 392 | Prototype, and External Polymorphism |
| 32 to 34 | 417, 442, 460 | Type Erasure, and its costs |
| 35 | 479 | Decorator |
| 36 | 507 | The trade-off between runtime and compile time |
| 37, 38 | 525, 531 | Singleton: an implementation pattern, and how to keep it testable |

## Beautiful C++

There is no local copy. The contents below come from the [publisher's page](https://www.informit.com/store/beautiful-c-plus-plus-30-core-guidelines-for-writing-9780137647842). Each chapter explains one C++ Core Guideline, so read the rule text in the [official Core Guidelines](https://raw.githubusercontent.com/isocpp/CppCoreGuidelines/master/CppCoreGuidelines.md). Do not claim that you read the book's own text.

| Chapter | Rule | Page | Title |
| --- | --- | --- | --- |
| 1.1 | P.2 | 3 | Write in ISO Standard C++ |
| 1.2 | F.51 | 13 | Where there is a choice, prefer default arguments over overloading |
| 1.3 | C.45 | 23 | Don't define a default constructor that only initializes data members |
| 1.4 | C.131 | 31 | Avoid trivial getters and setters |
| 1.5 | ES.10 | 41 | Declare one name (only) per declaration |
| 1.6 | NR.2 | 49 | Don't insist to have only a single return-statement in a function |
| 2.1 | P.11 | 61 | Encapsulate messy constructs, rather than spreading through the code |
| 2.2 | I.23 | 71 | Keep the number of function arguments low |
| 2.3 | I.26 | 79 | If you want a cross-compiler ABI, use a C-style subset |
| 2.4 | C.47 | 87 | Define and initialize member variables in the order of member declaration |
| 2.5 | CP.3 | 97 | Minimize explicit sharing of writable data |
| 2.6 | T.120 | 107 | Use template metaprogramming only when you really need to |
| 3.1 | I.11 | 121 | Never transfer ownership by a raw pointer or reference |
| 3.2 | I.3 | 129 | Avoid singletons |
| 3.3 | C.90 | 139 | Rely on constructors and assignment operators, not memset and memcpy |
| 3.4 | ES.50 | 149 | Don't cast away const |
| 3.5 | E.28 | 159 | Avoid error handling based on global state (e.g. errno) |
| 3.6 | SF.7 | 169 | Don't write using namespace at global scope in a header file |
| 4.1 | F.21 | 181 | To return multiple "out" values, prefer returning a struct or tuple |
| 4.2 | Enum.3 | 193 | Prefer class enums over "plain" enums |
| 4.3 | ES.5 | 201 | Keep scopes small |
| 4.4 | Con.5 | 213 | Use constexpr for values that can be computed at compile time |
| 4.5 | T.1 | 225 | Use templates to raise the level of abstraction of code |
| 4.6 | T.10 | 235 | Specify concepts for all template arguments |
| 5.1 | P.4 | 247 | Ideally, a program should be statically type safe |
| 5.2 | P.10 | 259 | Prefer immutable data to mutable data |
| 5.3 | I.30 | 267 | Encapsulate rule violations |
| 5.4 | ES.22 | 275 | Don't declare a variable until you have a value to initialize it with |
| 5.5 | Per.7 | 285 | Design to enable optimization |
| 5.6 | E.6 | 293 | Use RAII to prevent leaks |

## Mathematics References

Use these documents to check the algorithm and its mathematics. Start with the topic table, then go to the outline of the document. Page numbers are printed pages, unless they start with `PDF p.`.

| Topic | Read first | Then |
| --- | --- | --- |
| Tour representation | Larrañaga, 4.3 | Goldberg, p. 170 |
| Order crossover (OX, also OX1) | Larrañaga, 4.3.3 | Goldberg, p. 174 |
| Swap mutation (exchange mutation, EM) | Larrañaga, 4.3.13 | Larrañaga, 6.2 (results) |
| Elitism | Goldberg, p. 115 | None |
| Tournament selection | Goldberg, p. 121 | None |
| Population size, crossover and mutation rates | Goldberg, p. 111 | Holland, 6.4 (mutation) |
| Hybrid of genetic algorithm and local search | Larrañaga, 5 | Goldberg, p. 202; Applegate, p. 536 |
| 2-opt move | Applegate, p. 104 and p. 426 | Helsgaun, 2.3.2 and 5.2 |
| Neighbor lists (candidate sets) | Applegate, p. 451 | Helsgaun, 3.2 (rule 5) and 4.1 |
| Don't-look bits | Helsgaun, 5.4 | Applegate, p. 434 |
| `EUC_2D` distance | Applegate, p. 494 | Helsgaun, p. 50 |
| Distance matrix and distance cost | Helsgaun, 5.3 | Cormen, 22.1 (adjacency matrix) |
| Construction heuristics and their bounds | Rosenkrantz, 2 to 6 | Cormen, 35.2 |
| Random permutation (shuffle) | Cormen, 5.3 | None |
| Selection of the k smallest items | Cormen, 9.2 | Cormen, 6.5 (heap) |
| Optimal lengths and exact run times | Helsgaun, 6.1 | Applegate, 16.3; Hoos |

Applegate, 16.2 (p. 494) defines the `EUC_2D` distance: the Euclidean distance, rounded to the nearest integer. Helsgaun (p. 50) adds that `EUC_2D` and `CEIL_2D` round differently. For ties and data types, use the TSPLIB 95 documentation.

### Adaptation in Natural and Artificial Systems

Holland, 1992 edition, MIT Press. File: `adaptation_in_natural_and_artificial_systems.pdf`. This is the base theory of genetic algorithms, for strings of attributes and not for tours.

| Chapter | Printed page | Printed page = PDF page - | Content |
| --- | --- | --- | --- |
| 1 | 1 | 10 | The general setting |
| 2 | 20 | 12 | A formal framework |
| 3 | 32 | 14 | Illustrations: genetics, economics, games, search, control |
| 4 | 66 | 16 | Schemata |
| 5 | 75 | 18 | The optimal allocation of trials |
| 6 | 89 | 20 | Reproductive plans (6.1), crossing-over (6.2), inversion (6.3), mutation (6.4) |
| 7 | 121 | 22 | The robustness of genetic plans |
| 8 | 141 | 24 | Adaptation of codings and representations |
| 9 | 159 | 26 | An overview |
| 10 | 171 | 28 | Interim and prospectus |

- The schema theorem is Theorem 6.2.3 (p. 102). Corollary 6.4.1 (p. 111) adds mutation.
- Selection is in proportion to performance. For elitism and tournament selection, use Goldberg.
- The text layer is a poor scan: it joins words and breaks formulas. Search for one short word, such as `LEMMA` or `rossover`, not for a phrase. No match does not prove that the topic is absent.
- The glossary (p. 199) comes after the bibliography (p. 203) in the file.

### Genetic Algorithms in Search, Optimization, and Machine Learning

Goldberg, 1989, Addison-Wesley. File: `genetic_algorithms_in_search_optimization_and_machine_learning.pdf`. This is the practical textbook. Its code is Pascal and most of its examples use binary strings. Sections have titles but no numbers, so cite the chapter and the page.

| Chapter | Printed page | Use it for |
| --- | --- | --- |
| 1 | 1 | The simple genetic algorithm (p. 10), and a simulation by hand (p. 15) |
| 2 | 27 | The fundamental theorem (schema theorem, p. 28), and building blocks (p. 41) |
| 3 | 59 | Implementation (p. 60), mapping a cost to a fitness (p. 75), and fitness scaling (p. 76) |
| 4 | 89 | De Jong's parameter studies (p. 106), elitism (p. 115), and selection schemes (p. 121) |
| 5 | 147 | Reordering operators (p. 166): PMX, OX, and CX (p. 170 to 175); hybrid schemes (p. 202); parallel processors (p. 208) |
| 6, 7 | 217, 261 | Machine learning with classifier systems. Not used in this project |
| A | 313 | Combinatorics and probability |
| C | 343 | The full simple genetic algorithm in Pascal |

- The PDF is a scan with no text layer, so `pdftotext` returns nothing and a search always fails. Find the page in this table, then see it as an image (see "Search a PDF").
- The tournament on p. 121 is the *stochastic tournament*: roulette wheel selection draws each pair. It is not the usual tournament that draws candidates uniformly.
- De Jong found that elitism improved performance on unimodal functions and degraded it on the multimodal function F5 (p. 115).

### Genetic Algorithms for the Travelling Salesman Problem

Larrañaga et al., 1999, *Artificial Intelligence Review* 13, p. 129 to 170. File: `genetic_algorithms_for_the_travelling_salesman_problem_a_review_of_representations_and_operators.pdf`. This is the main source for crossover and mutation on tours.

| Section | Printed page | Content |
| --- | --- | --- |
| 2 | 130 | Genetic algorithms |
| 4.1 | 134 | Table 1 (p. 135): all representations and operators |
| 4.3 | 137 | Path representation, which this project uses |
| 4.3.1 to 4.3.11 | 138 to 147 | Crossover: PMX (4.3.1), CX (4.3.2), OX1 (4.3.3, p. 140), OX2 (4.3.4), POS (4.3.5), ER (4.3.7), and others |
| 4.3.12 to 4.3.17 | 148 to 151 | Mutation: DM, EM (4.3.13, p. 149), ISM, SIM, IVM, SM |
| 4.2, 4.4 to 4.6 | 136, 152 to 155 | Binary, adjacency, ordinal, and matrix representations |
| 5 | 160 | Hybridization with local search, with the steps of the algorithm (p. 161) |
| 6 | 161 | Experiments with the path representation, and their conclusions (6.3, p. 164) |

- Exchange mutation (EM) is another name for swap mutation (p. 149).
- In the experiments, the crossovers ER, OX1, POS, and OX2 and the mutations DM, IVM, and ISM gave the best results (p. 165). EM is not in that group. The authors warn that three test files do not permit a general conclusion (p. 164).

### An Analysis of Several Heuristics for the Traveling Salesman Problem

Rosenkrantz, Stearns, Lewis, 1977, *SIAM Journal on Computing* 6(3), p. 563 to 581. File: `an_analysis_of_several _heuristics_for_the_traveling_salesman_problem.pdf` (the name has a space before `_heuristics`, so use quotation marks).

| Section | Printed page | Content |
| --- | --- | --- |
| 1 | 563 | Definitions, with the triangle inequality as a condition |
| 2 | 564 | Nearest neighbor: the ratio to the optimum has a logarithmic upper bound |
| 3 | 570 | Insertion methods: logarithmic upper bound (Theorem 3, p. 571) |
| 4 | 572 | Nearest and cheapest insertion: at most 2 times the optimum (Theorem 4, p. 573) |
| 6 | 577 | Other methods, such as nearest addition and nearest merger |
| 7 | 579 | k-optimality: a k-optimal tour can be almost 2 times the optimum (Theorem 6) |

- The bounds need the triangle inequality. Rounded distances can break it: 1.4 + 1.4 = 2.8 rounds to 1 + 1 < 3. Do not apply a bound to `EUC_2D` instances as an exact guarantee.
- The bounds are for the worst case. They do not predict typical results.

### An Effective Implementation of the Lin-Kernighan Traveling Salesman Heuristic

Helsgaun. File: `an_effective_implementation_of_the_lin-kernighan_traveling_salesman_heuristic.pdf`. This is the main source for the implementation of local search.

| Section | Page | Content |
| --- | --- | --- |
| 2.3.2 | 6 | Approximate algorithms, and the 2-opt move (Figure 2.1, p. 7) |
| 3.1 | 8 | The basic Lin-Kernighan algorithm |
| 3.2 | 15 | Refinements. Rule 5 limits the search to the five nearest neighbors |
| 4.1 | 17 | Candidate sets: why nearest neighbors can miss optimal edges, and the alpha-nearness measure |
| 4.4 | 30 | Initial tours |
| 5.2 | 41 | Tour representation, and code for a 2-opt move (p. 43) |
| 5.3 | 45 | Distance matrix or computed distances, and cheap lower bounds |
| 5.4 | 46 | Reduction of checkout time, and don't-look bits |
| 6.1 | 49 | Results for symmetric TSPLIB instances, with optimal lengths |

- `pdftotext` drops Greek letters, such as the alpha in "alpha-nearest", and mixes the rows of some tables in 6.1 (for example p. 52). See the page as an image before you cite a number.

### On the Empirical Time Complexity of Finding Optimal Solutions vs. Proving Optimality

Hoos, Stützle, 2014, *Optimization Letters*. File: `on_the_empirical_time_complexity_of_finding_optimasolutions_vs_proving_optimality_for_euclidean_tsp_instances.pdf` (the name has `optimasolutions`).

| Section | PDF page | Content |
| --- | --- | --- |
| 2 | 2 | Concorde and the instance sets: random uniform, TSPLIB, National, VLSI |
| 3 | 3 | Results: the fraction of the run time until Concorde finds an optimal tour |
| 4 | 6 | Discussion |
| 5 | 8 | Conclusions |

- Main result: Concorde uses most of its run time to find the optimal tour, not to prove it. The median fraction is 0.86 for the TSPLIB instances (abstract).
- The paper is about an exact solver. Use it for context on benchmarks, not to critique a genetic algorithm or 2-opt code.

### The Traveling Salesman Problem: A Computational Study

Applegate, Bixby, Chvátal, Cook. File: `the_traveling_salesman_problem_a_computational_study.pdf`. Most of the book is about exact solution with cutting planes (chapters 5 to 14). This project uses the parts below.

| Section | Printed page | Content |
| --- | --- | --- |
| 1.5 | 40 | Heuristic search: local search, simulated annealing, genetic algorithms (p. 42) |
| 1.6 | 44 | Is the TSP hard? |
| 4.4 | 103 | The Lin-Kernighan heuristic, with a worked 2-opt example (p. 104) |
| 15.1 | 425 | 2-opt, 3-opt, and k-optimal tours (p. 426), Lin-Kernighan, and marked vertices (p. 434) |
| 15.2 | 436 | Flipper routines: data structures that reverse a part of a tour |
| 15.3 | 449 | Engineering Lin-Kernighan: neighbor sets (p. 451), with a comparison of 5, 10, and 20 nearest and other graphs (Table 15.13, p. 452) |
| 15.4 | 458 | Chained Lin-Kernighan on TSPLIB instances |
| 15.5 | 466 | Helsgaun's LKH algorithm |
| 15.6 | 469 | Tour merging |
| 16.1 | 489 | The Concorde code |
| 16.2 | 493 | Random Euclidean instances, with the `EUC_2D` distance (p. 494) |
| 16.3 | 500 | Results for TSPLIB |
| 17.2 | 534 | Tour heuristics, with a hybrid genetic algorithm (p. 536) |

- The k-nearest graph can cause problems when the nodes are in clusters. The quadrant and Delaunay graphs are alternatives (p. 451 to 452).
- Table 15.13 is for Chained Lin-Kernighan on one instance, `usa13509`. Do not use it as proof of the best k for 2-opt.

### Introduction to Algorithms

Cormen et al., 3rd Edition, 2009, MIT Press. File: `introduction_to_algorithms.pdf`. Use it for complexity, data structures, and standard algorithms. It has no genetic algorithms or 2-opt chapter.

| Section | Printed page | Content |
| --- | --- | --- |
| 3.1 | 43 | Asymptotic notation |
| 5.3 | 122 | Randomized algorithms. `RANDOMIZE-IN-PLACE` (p. 126) gives a uniform random permutation |
| 6.5 | 162 | Priority queues |
| 7 | 170 | Quicksort |
| 9.2 | 215 | Selection in expected linear time |
| 22.1 | 589 | Adjacency lists and adjacency matrices |
| 27 | 772 | Multithreaded algorithms |
| 34.5.4 | 1096 | The TSP is NP-complete |
| 35.2 | 1111 | TSP approximation: at most 2 times the optimum with the triangle inequality (35.2.1) |

- Pseudocode arrays start at index 1. C++ containers start at index 0.

## Keep a Changelog

[The repository](https://github.com/olivierlacan/keep-a-changelog) holds the source of [keepachangelog.com](https://keepachangelog.com/). It is online only and it is not a C++ source. Use it for `CHANGELOG.md`, not to critique C++ code. To change `CHANGELOG.md`, use the `update-changelog` skill.

| Source | Content |
| --- | --- |
| [Specification 1.1.0](https://keepachangelog.com/en/1.1.0/) | The version that this project's `CHANGELOG.md` follows |
| [Specification 2.0.0](https://keepachangelog.com/en/2.0.0/) | The newest version (2026-06-07) |
| [The repository's `CHANGELOG.md`](https://github.com/olivierlacan/keep-a-changelog/blob/main/CHANGELOG.md) | The file that `CLAUDE.md` links. It is an example of the format and the history of the specification, not the rules |

Rules that are the same in the two versions:

- Write for humans. Do not copy the commit log.
- Give each version an entry, with the latest version first and a date as `YYYY-MM-DD`.
- Keep an `Unreleased` section at the top.
- Group changes under six types: `Added`, `Changed`, `Deprecated`, `Removed`, `Fixed`, `Security`.
- Mark a withdrawn release with `[YANKED]`.

Version 2.0.0 keeps the format and changes the guidance. It recommends an order by urgency (`Security`, `Removed`, `Changed`, `Deprecated`, `Fixed`, `Added`) and a `**Breaking:**` marker. Do not report the older order as an error, because this project follows 1.1.0.
