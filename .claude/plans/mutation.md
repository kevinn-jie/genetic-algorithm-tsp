# Mutation Module Plan

## Goal

Write `src/mutation.cppm`. It exchanges two random nodes of a child tour, with a given probability.

Position in the pipeline: `apply_order_crossover` → **`apply_swap_mutation`** → `apply_two_opt` → `Individual`.

## Sources

`.claude/used_documentation/` is missing on this machine. This plan uses these online sources:

| Short name | Source |
| --- | --- |
| Larrañaga | [Genetic Algorithms for the Travelling Salesman Problem](https://www.dcs.gla.ac.uk/~pat/jchoco/gatsp/papers/aiRev99.pdf) (in the `CLAUDE.md` list) |
| Merz | [Memetic Algorithms for the Traveling Salesman Problem](https://content.wolfram.com/sites/13/2018/02/13-4-1.pdf), Merz and Freisleben, 2001 (not in the `CLAUDE.md` list) |
| Core Guidelines | [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) |
| Standard | [bernoulli_distribution](https://eel.is/c++draft/rand.dist.bern.bernoulli), [uniform_int_distribution](https://en.cppreference.com/w/cpp/numeric/random/uniform_int_distribution/uniform_int_distribution) |

*A Tour of C++* and *C++ Software Design* were not available, so this plan does not cite them.

## Algorithm

Swap mutation is the same as exchange mutation (EM). It selects two nodes at random and exchanges them (Larrañaga, 4.3.13, p. 149):

```text
positions 2 and 4:  0 1 [2] 3 [4] 5 6 7  →  0 1 [4] 3 [2] 5 6 7
```

The result is always a permutation, so no repair is necessary. The exchange is O(1).

### Known Weakness

* Merz (4.2, p. 321) says that local search usually reverts the mutation operators of simple genetic algorithms. The example there is inversion, not swap.
* If the two positions are 1 or 2 apart, the swap is equal to one 2-opt move. For n ≥ 6, the probability is 4 / (n − 1) (derived for this plan).
* In Larrañaga (6.2, p. 163 to 164), EM is not in the group of best mutations. Those tests had no local search and only three instances.

Measured with this project's `apply_two_opt`, 2,000 local optima for each instance, one mutation for each:

| Instance | Swap: 2-opt restores the same tour | Double-bridge: 2-opt restores the same tour | Swap: shorter tour | Double-bridge: shorter tour |
| --- | --- | --- | --- | --- |
| `berlin52` | 44.6% | 26.1% | 33.2% | 42.0% |
| `kroA200` | 40.0% | 19.6% | 34.8% | 46.6% |
| `rat783` | 40.6% | 12.3% | 35.5% | 53.5% |

This is a test of one step, not of the full genetic algorithm.

**Decision:** Write swap mutation first, because it is in the pipeline. Compare it with the double-bridge move (Merz: "nonsequential four-change") when the generation loop works.

## Interface

```cpp
export inline constexpr double default_mutation_rate{0.1};

// NOTE: mutation_rate must be from 0 to 1
export [[nodiscard]] std::vector<int> apply_swap_mutation(
    std::vector<int> tour,
    std::mt19937& generator,
    double mutation_rate = default_mutation_rate
);
```

| Decision | Reason |
| --- | --- |
| Import only `std` | The function needs no distances and no `Individual` |
| Tour in and tour out, not `Individual` | 2-opt changes the tour again, so `Individual` computes the length only one time, after 2-opt |
| `tour` by value | The function changes its own copy (F.16). The caller moves the child in, as with `apply_two_opt` |
| Return value, not output parameter | F.20 |
| Rate check in the module | The function does the full mutation step, and the generation loop stays simple |
| Default argument and named constant | F.51, ES.45 |
| `generator` by reference | A copy repeats the same random numbers |

### Default Rate

`0.1` is a start value, not a proven optimum.

* Merz (Table 5, p. 331) prefers 0.1 to 0.5. There, the rate sets the number of *additional* offspring from double-bridge mutation, with Lin-Kernighan local search. Here, it is the probability for each child.
* Larrañaga (6.1, p. 162) uses 0.01, without local search.

## Steps

1. Make `src/mutation.cppm` with `export module mutation;` and `import std;`.
2. Add `default_mutation_rate`.
3. Validate the arguments. Throw `std::invalid_argument`, as in the other modules:
    * `tour` is empty.
    * `mutation_rate` is not from 0 to 1.
4. Return `tour` with no change if it has one node.
5. Draw from `std::bernoulli_distribution`. Return `tour` with no change if the result is `false`.
6. Draw two different positions:
    * Draw `position1` from `[0, n - 1]`.
    * Draw `position2` from `[0, n - 2]`.
    * Add 1 to `position2` if `position2 >= position1`.
7. Exchange the two nodes with `std::swap`, then `return tour;`.

## Pitfalls

| Pitfall | Correct method |
| --- | --- |
| `rate < 0.0 \|\| rate > 1.0` accepts NaN | Use `!(rate >= 0.0 && rate <= 1.0)` |
| `std::bernoulli_distribution` has the precondition 0 ≤ p ≤ 1 | Validate before you construct it |
| `n - 2` wraps around for `n == 1`, because `std::size_t` is unsigned | Do step 4 before step 6 |
| Two independent draws can give the same position, so nothing changes | Use the shift in step 6. Each pair has the same probability, and no loop is necessary |
| `return std::move(tour);` | Use `return tour;`. A by-value parameter moves automatically |

## Tests

A scratch version of this design compiled with GCC 16.2 in C++20 mode with no warnings, and gave these results:

| Test | Expected | Result |
| --- | --- | --- |
| Rate 1, n = 8, 280,000 calls | Exactly two nodes exchange in each call | 0 failures |
| Same calls, 28 possible pairs | Approximately 10,000 for each pair | 9,788 to 10,254 |
| Default rate, 100,000 calls | Approximately 10,000 changed tours | 9,858 |
| Rate 0, 1,000 calls | No change | 0 changed |
| Rate −0.1, 1.1, NaN | Exception | Exception |
| Empty tour | Exception | Exception |
| One node | No change, no exception | One node returned |

Do the same tests on your version.

## Done When

* [ ] `src/mutation.cppm` compiles with no warnings.
* [ ] All tests pass.
* [ ] `CLAUDE.md` shows `mutation` as done.
* [ ] `CHANGELOG.md` has an entry (use the `update-changelog` skill).
