# Population Module Plan

## Status

**Last update:** 2026-12-19

**Now:** The module is complete.

| Step | Work | Status |
| --- | --- | --- |
| 1 | `Individual` class | Done |
| 2 | `make_random_individual` and `make_population` | Done |
| 3 | Verification | Done |
| 4 | `cpp-review` | Done |

Status values: Not started, In progress, In review, Done. A step is Done only after the user accepts it.

**Update rule:** At the end of each sitting, update the date, the "Now" line, and the step table.

## Goal

`src/population.cppm` makes the first set of random tours. Every later step of the genetic algorithm uses these tours as input.

**Not in this module:** elitism, selection, crossover, mutation, and 2-opt.

## Decisions

The user confirmed these decisions on 2026-12-19.

| Topic | Decision | Reason |
| --- | --- | --- |
| Tour | `std::vector<int>` of node indexes, in the order of the visit | This is the path representation, "probably the most natural representation of a tour" [GA-TSP §4.3, p. 137]. OX uses it. |
| Start tours | Random | Seeding with good tours can give little variety, and then the algorithm can converge quickly to a local optimum [GA-TSP, p. 160]. |
| Size | Parameter, default 200 | Version 1.0.0 used 200 random tours. |
| `Individual` | `class`, not `struct` | The length must always agree with the tour. A type with an invariant must be a `class` [C.2]. |
| Random generator | `std::mt19937&` from the caller | The caller seeds it one time, so a run can be repeated. |
| Errors | Exceptions, not `assert` | `assert` does nothing in a build with `NDEBUG`. A constructor must establish the invariant, and throw if it cannot [E.5]. |
| Same tour two times | Permitted | For 1 to 5 nodes, there are fewer than 200 different orders, so a check could not always succeed. |

## Interface

```cpp
export module population;

import std;
import distance;

export inline constexpr int default_population_size{200};

export class Individual
{
public:
    explicit Individual(std::vector<int> tour_, DistanceMatrix const& distance_matrix);

    std::vector<int> const& get_tour() const noexcept;
    long long get_length() const noexcept;

private:
    std::vector<int> tour;
    long long length;
};

// Not exported
Individual make_random_individual(DistanceMatrix const& distance_matrix, std::mt19937& generator);

export std::vector<Individual> make_population(DistanceMatrix const& distance_matrix, std::mt19937& generator, int population_size = default_population_size);
```

## Specification

* **Invariant:** `length` is the length of `tour`. There are no setters, so code that changes a tour must make a new `Individual`.
* **Tour:** each tour has each node from 0 to `dimension - 1` one time. The `Individual` constructor throws if this is not true.
* **Precondition:** `population_size` is more than 0. If not, `make_population` throws `std::invalid_argument`. The `DistanceMatrix` constructor rejects an empty matrix.
* **Repeatable:** the same seed gives the same population with the same standard library. A different standard library can give a different result, because the standard does not specify how shuffle works [cppreference].

## Steps

### 1. `Individual`

1. Declare `tour` before `length`, because the length uses the tour. Members initialize in declaration order.
2. Take the tour by value and move it into the member.

Hint: calculate `length` from the member `tour`, not from the parameter `tour_`, because the parameter is empty after the move.

### 2. Make the Population

1. `make_random_individual`: fill a tour with 0 to n - 1, shuffle it, and return an `Individual`.
2. `make_population`: check the preconditions, reserve the memory, and add `population_size` individuals.

Hints:

* Use `std::iota`. `std::ranges::iota` is C++23 [cppreference].
* Use `std::ranges::shuffle`, which is C++20 [cppreference].
* Pass the generator by reference. A copy gives the same random numbers again, so all tours would be equal.
* Use parentheses for the vector size. Braces make a list with one element.

### 3. Verification

Use temporary programs outside the repository. No test file is added.

| Check | Expected result |
| --- | --- |
| `a280`, `pcb442`, and `pr2392`, each tour | Each node is there one time |
| The same instances, each length | Equal to a separate sum of the edges |
| Two generators with the same seed | Equal populations |
| Two generators with different seeds | Different populations |
| Instances with 1, 2, and 3 nodes | No failure. The length for 1 node is 0. |
| Empty matrix, or `population_size` of 0 or -1 | `std::invalid_argument` |
| `Individual` with a node two times, or a node that is missing | `std::invalid_argument` |
| Compile with `-std=c++20 -fmodules -Wall -Wextra -Wconversion -Wshadow` | No warnings |

Build `population` after `distance`, because it imports that module.

### 4. Review

Use the `cpp-review` skill for `src/population.cppm`.

## Measurements

Claude tested a sketch of this design in the scratchpad. It compiled with no warnings. The final module gave the same results and passed all checks in step 3.

Best random tour of 200, with seed 42:

| Instance | Best random length | Optimal length |
| --- | --- | --- |
| `a280` | 31677 | 2579 |
| `pcb442` | 726107 | 50778 |
| `pr2392` | 14870585 | 378032 |

Random tours are 12 to 39 times longer than the optimal tour, so the algorithm needs 2-opt to get good results. For `pr2392`, one run made the 200 tours in less than 20 ms with `-O2`.

## Decide Later

| Topic | When |
| --- | --- |
| Default size | When the full algorithm works and you can measure it. |
| 2-opt on the first population | When 2-opt works. GA-TSP (p. 160) says that 2-opt is frequently used for seeding. |
| Own module for `Individual` | If selection or crossover must import code that they do not need. |

## References

| Key | Source |
| --- | --- |
| [GA-TSP] | Larrañaga et al., *Genetic Algorithms for the Travelling Salesman Problem: A Review of Representations and Operators* (local PDF) |
| [E.5] | [C++ Core Guidelines, E.5](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Re-invariant) |
| [C.2] | [C++ Core Guidelines, C.2](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rc-struct) |
| [cppreference] | [std::ranges::shuffle](https://en.cppreference.com/w/cpp/algorithm/ranges/shuffle), [std::random_shuffle, std::shuffle](https://en.cppreference.com/w/cpp/algorithm/random_shuffle), [std::ranges::iota](https://en.cppreference.com/w/cpp/algorithm/ranges/iota) |
