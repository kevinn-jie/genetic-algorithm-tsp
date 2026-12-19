# Plan: `selection` Module

## Goal

Add `src/selection.cppm`. It selects individuals from a population by tour length. It gives the generation loop two functions:

- `select_parent`: tournament selection of one parent.
- `find_elite`: the shortest individual, for elitism.

## Position in the Pipeline

```text
distance ──► population ──► selection ──► (generation loop) ◄── two_opt
```

- `selection` imports only `std` and `population`.
- It does not change the population, and it does not make new individuals.
- The generation loop copies the elite and makes the offspring.

```cpp
next_population.push_back(find_elite(population));

Individual const& parent1{select_parent(population, generator)};
Individual const& parent2{select_parent(population, generator)};
```

## What the Sources Say

| Topic | Finding | Source |
| --- | --- | --- |
| Place in the loop | Select parents, then produce children, then mutate | Larrañaga, 2, Figure 1, p. 131 |
| Roulette wheel selection | It is inferior to the other schemes in two studies | Goldberg, p. 122 |
| Tournament selection | Draw some individuals at random, with or without replacement. Select the best one. Repeat | Goldberg and Deb, 5 |
| Tournament size | Tournaments are often between pairs, but larger ones are possible | Goldberg and Deb, 5 |
| Cost | O(n) for each generation. It needs no global data, so it is easy to run in parallel | Goldberg and Deb, 5.3 |
| Elitism | Keep the best individual generated so far | Goldberg, p. 115 |
| Risk of elitism | It improves local search, but it can decrease global search | Goldberg, p. 115 |

### One Source Is Not in the Repository

The local books do not define the usual tournament:

- Goldberg (p. 121) describes the *stochastic tournament*, which draws each pair with a roulette wheel. Do not implement that version.
- Holland uses only selection in proportion to performance.
- Larrañaga does not describe tournament selection.

Thus, this plan uses an online paper for the mathematics: Goldberg and Deb, 1991, [A Comparative Analysis of Selection Schemes Used in Genetic Algorithms](https://www.cse.unr.edu/~sushil/class/gas/papers/Select.pdf).

## Mathematics

`N` is the population size and `s` is the tournament size. Draws are uniform, with replacement.

### Growth of the Best Individuals

A tournament selects a bad individual only if all `s` draws are bad. If `P` is the fraction of good individuals, then after one generation of selection (Goldberg and Deb, 5.2):

```text
P' = 1 - (1 - P)^s
```

### Probability of Each Individual

This follows from the equation above. Rank 1 is the shortest tour, and all lengths are different:

```text
p(rank) = ((N - rank + 1)^s - (N - rank)^s) / N^s
```

### Takeover Time

This is the approximate number of generations until the best individual fills the population, with selection only (Goldberg and Deb, equation 30):

```text
t = (ln N + ln(ln N)) / ln s
```

### Values for `N` = 200

| `s` | Probability of the best | Mean copies of the best in `N` draws | Takeover time |
| --- | --- | --- | --- |
| 1 | 0.50% | 1.00 | None: there is no selection |
| 2 | 1.00% | 2.00 | 10.0 |
| 3 | 1.49% | 2.99 | 6.3 |
| 5 | 2.48% | 4.95 | 4.3 |

Crossover, mutation, and 2-opt make new tours, so the real loop converges more slowly.

### Why It Is Correct for This Project

- **Minimization needs no conversion.** A tournament uses only the order of the lengths, so use `<`. Roulette wheel selection needs a conversion from length to fitness (Goldberg, p. 75).
- **No scaling is necessary.** A tournament does not use the size of the differences. Scaling (Goldberg, p. 122) repairs a problem of selection in proportion to fitness.
- **Equal lengths are safe.** With `<`, the first drawn candidate wins. The draws are random, so there is no bias.

## Algorithm

```text
select_parent
    winner = random index
    repeat s - 1 times
        candidate = random index
        if length(candidate) < length(winner): winner = candidate
    return population[winner]

find_elite
    return the individual with the minimum length
```

| Function | Cost |
| --- | --- |
| `select_parent` | O(s) |
| `find_elite` | O(N) |

## Design

```cpp
export inline constexpr int default_tournament_size{3};

export [[nodiscard]] Individual const& select_parent(std::span<Individual const> population, std::mt19937& generator, int tournament_size = default_tournament_size);

export [[nodiscard]] Individual const& find_elite(std::span<Individual const> population);
```

### Decisions

| Decision | Reason | Alternative |
| --- | --- | --- |
| Free functions | There is no state and no invariant (A Tour of C++, 5.6 [6]; C++ Software Design, Guideline 4) | A `Selector` class adds only a stored size |
| `std::span<Individual const>` | It is read-only, and it is better than a pointer and a count (A Tour of C++, 15.5 [14], p. 212) | `std::vector<Individual> const&` also works, but it permits only a vector |
| Return `Individual const&` | The object is not local to the function, and a copy of a tour is O(n) (A Tour of C++, 3.4.2, p. 39; Core Guidelines F.44) | An index makes the caller do the access |
| `std::mt19937&` parameter | It is the same as `make_population`. There is no global state (Core Guidelines I.2) | A global generator is not safe with threads |
| Draw with replacement | It is simple, and the equations above are exact for it | Without replacement needs a check for duplicate draws |
| One parent for each call | It does one operation. The caller decides how many parents it needs | A function that returns a pair |
| `find_elite` is in this module | It also selects by length, and the pipeline needs it next | One line in the generation loop |
| `std::ranges::min_element` with a projection | Prefer the standard library to a loop (Core Guidelines ES.1) | A manual loop |
| No Strategy pattern or template | There is only one selection scheme (C++ Software Design, Guidelines 2 and 5 warn against early abstraction) | Add it when a second scheme exists |

### Errors

Throw `std::invalid_argument`, with the same `TODO` for `main` as the other modules.

| Function | Condition | Reason |
| --- | --- | --- |
| Both | The population is empty | `size() - 1` goes around to a very large number, and the end iterator has no object |
| `select_parent` | `tournament_size <= 0` | There is no winner |

A tournament size larger than the population is valid, because the draws are with replacement.

### Two Risks for the Caller

Write the first one as a `NOTE`.

- **Lifetime.** The reference is valid only while the population exists and does not change. Do not call these functions with a temporary population. Do not replace the population while you use a parent.
- **Equal parents.** Two calls can return the same individual. For `s` = 3 and `N` = 200, the probability is approximately 0.9%. Order crossover then gives a copy of the parent. Accept this, because mutation can still change the copy.

## Steps

You write the code. Build after each step.

1. **Module and constant.** Add the two imports and `default_tournament_size`.
2. **`find_elite`.** Add the check for an empty population. Then use `std::ranges::min_element` with `{}` as the comparison and `&Individual::get_length` as the projection.
3. **`select_parent` checks.** Do them before you make the distribution. Its limits must obey `a <= b` ([C++20 draft](https://timsong-cpp.github.io/cppwp/n4868/rand.dist.uni.int)).
4. **`select_parent` draw.** Use `std::uniform_int_distribution<std::size_t>` from `0` to `size() - 1`. The two limits are included.
5. **`select_parent` loop.** Draw the first winner before the loop. Start the count at 1.
6. **Tests.** See the next section.
7. **Close out.** Update the status table in `CLAUDE.md`, and run the `update-changelog` skill.

## Tests

The repository has no test setup, so use a temporary `main`.

| Test | Expected result |
| --- | --- |
| Empty population, for each function | `std::invalid_argument` |
| Tournament size 0 and -1 | `std::invalid_argument` |
| Population of 1, tournament size 5 | The address of the only individual |
| `find_elite` on a sorted population | The address of the first individual |
| Two generators with the same seed | The same selections |
| 10 individuals with different lengths, 1,000,000 selections, `s` = 1, 2, 3, 5 | The counts agree with `p(rank)` |

For the last test, calculate chi-square: the sum of `(count - expected)² / expected`. With 10 ranks there are 9 degrees of freedom, and the 1% limit is 21.7.

Use one standard library to compare seeds. The algorithms of the distributions are implementation-defined ([C++20 draft](https://timsong-cpp.github.io/cppwp/n4868/rand.dist.general)).

## Measurements

I built a temporary prototype against your modules (g++ 16.2, `-O2`). It is not in the repository. It passed these tests, with one exception: I tested size 0, but not size -1. The chi-square values were 6.3, 1.2, 10.7, and 6.1.

I also ran a test genetic algorithm with a population of 200, OX, 10% swap mutation, 2-opt, and one elite. The gaps are averages above the known optimum.

| Instance | Generations | Seeds | `s` = 1 | `s` = 2 | `s` = 3 | `s` = 5 | `s` = 8 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `kroA100` | 200 | 20 | 0.00% | 0.00% | 0.00% | 0.00% | 0.00% |
| `a280` | 200 | 20 | 0.31% | 0.00% | 0.00% | 0.00% | 0.00% |
| `pcb442` | 200 | 20 | 1.50% | 0.41% | 0.43% | 0.37% | 0.45% |
| `pcb442` | 1,000 | 20 | Not tested | 0.35% | 0.36% | 0.34% | Not tested |
| `pr1002` | 200 | 10 | 4.49% | 1.78% | 0.93% | 1.03% | 1.06% |
| `pr1002` | 500 | 20 | Not tested | 0.93% | 0.80% | 0.83% | Not tested |
| `pr1002` | 1,000 | 20 | Not tested | 0.70% | 0.73% | 0.75% | Not tested |

- Selection is necessary: `s` = 1 is the worst on the three larger instances.
- `s` = 3 is much better than `s` = 2 in short runs on `pr1002`.
- In long runs, the differences between 2, 3, and 5 are smaller than the variation between seeds.
- `s` = 2 keeps more diversity. After 1,000 generations on `pr1002`, the population had 171 different lengths for `s` = 2 and 55 for `s` = 3.

**Recommendation:** use 3. It converges faster than 2, and the final quality is almost the same. Measure again with the real generation loop.

## Decisions for Later

These do not change the `selection` module.

| Question | Recommendation |
| --- | --- |
| How many elites? | Start with 1. De Jong's elitist model keeps one (Goldberg, p. 115) |
| Select parents in many threads? | Give each offspring its own generator. The population is read-only during selection, so it needs no lock |
