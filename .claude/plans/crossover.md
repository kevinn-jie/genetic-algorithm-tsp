# Plan: `crossover` Module

## Goal

Add `src/crossover.cppm`. It makes one child tour from two parents with order crossover (OX). It gives the generation loop one function:

- `apply_order_crossover`: copies a segment of one parent, then adds the other nodes in the order of the other parent.

## Position in the Pipeline

```text
population ──► selection ──► crossover ──► mutation ──► two_opt ──► population
```

- `crossover` imports only `std` and `population`.
- It does not change the parents.
- It returns a `std::vector<int>`, not an `Individual`, because mutation and 2-opt change the tour next. Thus, the length is calculated only one time.

```cpp
Individual const& parent1{select_parent(population, generator)};
Individual const& parent2{select_parent(population, generator)};

std::vector<int> child_tour{apply_order_crossover(parent1, parent2, generator)};
// Mutation changes child_tour here
next_population.emplace_back(apply_two_opt(std::move(child_tour), distance_matrix, neighbor_lists), distance_matrix);
```

## What the Sources Say

| Topic | Finding | Source |
| --- | --- | --- |
| Origin | Davis proposed OX in 1985 | Larrañaga, 4.3.3, p. 140 |
| Idea | The order of the cities is important, not their positions | Larrañaga, 4.3.3, p. 140 |
| Segment | The child gets the nodes between the two cut points in the same order and position | Starkweather, 2.2 |
| Other nodes | Start after the second cut point, in the child and in the other parent. Skip the nodes that the child has. Continue from the first position at the end | Larrañaga, 4.3.3, p. 141 |
| Quality | The best operators were ER, OX1, POS, and OX2, in three small instances | Larrañaga, 6.3, p. 165 |
| Comparison | OX is better than PMX, and PMX is better than CX | Oliver et al., 1987, reported in Larrañaga, 7, p. 166. Starkweather, 3, found the same order in its own tests |
| Limit of OX | Edge recombination (ER) keeps adjacency better, and it had the best results | Starkweather, 3.1 |

The sources call this operator OX1. OX2 is a different operator (Syswerda, 1991). Do not implement that version.

### The Local Books Are Not on This Machine

`.claude/used_documentation/` is missing, so this plan uses online sources:

- Larrañaga et al., 1999, [Genetic Algorithms for the Travelling Salesman Problem: A Review of Representations and Operators](https://www.dcs.gla.ac.uk/~pat/jchoco/gatsp/papers/aiRev99.pdf). This paper is also in the list in `CLAUDE.md`.
- Starkweather et al., 1991, [A Comparison of Genetic Sequencing Operators](https://mat.uab.cat/~alseda/MasterOpt/A_Comparison_of_Genetic_Sequencing_Operators.pdf).
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) and the [C++20 draft](https://timsong-cpp.github.io/cppwp/n4868/).

## Example

This is the example from Larrañaga (p. 141). The positions start at 0, so the segment is from `first` = 2 to `last` = 4.

```text
segment parent:  1 2 [3 4 5] 6 7 8
order parent:    2 4  6 8 7  5 3 1

1. Copy segment:              _ _ [3 4 5] _ _ _
2. Read order parent from 5:  5 3 1 2 4 6 8 7
3. Skip 3, 4, 5:              1 2 6 8 7
4. Write from position 5:     8 7 [3 4 5] 1 2 6
```

If the parents change places, the child is `4 5 [6 8 7] 1 2 3`.

## Mathematics

`n` is the number of nodes. The two positions are uniform and independent, and both are included in the segment.

| Property | Value |
| --- | --- |
| Probability of segment length 1 | `1 / n` |
| Probability of segment length `k`, for `k` ≥ 2 | `2(n - k + 1) / n²` |
| Mean segment length | `(n² - 1) / (3n) + 1`, approximately `n / 3` |
| Minimum probability that the child is a copy of the segment parent, for `n` ≥ 3 | `6 / n²` |

- The last row adds the segments of length `n` and `n - 1`. With length `n - 1`, only one node and one position are left.
- It is a minimum, because it counts only the segments that always make a copy. Similar parents make copies more frequently, and parents become similar in later generations.
- The child gets approximately 1/3 of its nodes from the segment parent and 2/3 from the order parent.

### Why the Child Is Always Valid

- Both parents have each node one time, and they have the same number of nodes.
- The segment has `k` different nodes. Thus, the order parent has exactly `n - k` nodes that are not in the segment.
- The child has exactly `n - k` free positions, so each node goes in one time.

## Algorithm

```text
apply_order_crossover
    check the parents
    draw two positions
    first = smaller position, last = larger position
    return make_child(segment parent, order parent, first, last)

make_child
    for each position from first to last:
        copy the node of the segment parent to the same position
        mark the node

    start = (last + 1) mod n
    child_position = start
    for each offset from 0 to n - 1:
        node = order parent[(start + offset) mod n]
        if node is not marked:
            child[child_position] = node
            child_position = (child_position + 1) mod n
```

The time is O(n), and the memory is O(n). Without the marks, each check is a search of the segment, and the time is O(n²).

## Design

```cpp
// Not exported
std::vector<int> make_child(std::span<int const> segment_parent, std::span<int const> order_parent, std::size_t first, std::size_t last);

export [[nodiscard]] std::vector<int> apply_order_crossover(Individual const& segment_parent, Individual const& order_parent, std::mt19937& generator);
```

### Decisions

| Decision | Reason | Alternative |
| --- | --- | --- |
| `Individual const&` parameters | The constructor of `Individual` already checks the tour, so the marks cannot go out of range | `std::span<int const>` does not need `population`, but it needs an O(n) check of each parent |
| Return `std::vector<int>` | Prefer return values to output parameters (Core Guidelines F.20). `apply_two_opt` takes this type | An `Individual` calculates a length that mutation and 2-opt make wrong |
| Names `segment_parent` and `order_parent` | The two parameters have the same type but a different meaning (Core Guidelines I.24). The names show the difference | `parent1` and `parent2` hide it |
| One child for each call | It does one operation (Core Guidelines F.2), and each offspring can have its own generator | Two children use the same cut points, so they are not independent |
| Private `make_child` | It separates the random part from the copy part (Core Guidelines F.2, F.3) | One longer function |
| `std::vector<bool>` for the marks | It is the same as `is_valid_tour` | A buffer that the caller keeps prevents an allocation, but it makes the interface larger |
| No crossover probability | The generation loop decides when to use the operator | A parameter with a default value |
| Segment does not go around the end | It is the operator in the sources. See [Measurements](#measurements) | A segment that can go around the end |

### Errors

Throw `std::invalid_argument`, with the same `TODO` for `main` as the other modules.

| Condition | Reason |
| --- | --- |
| The parents have a different number of nodes | The copy can go out of range |
| The parents are empty | `size() - 1` goes around to a very large number. This occurs only after a move from an `Individual` |

Two parents from different instances of the same size give no error. The child is a valid tour, so this is safe.

### Two Risks

- **`std::minmax` returns references.** `std::minmax(a, b)` returns a pair of `const&` ([C++20 draft](https://timsong-cpp.github.io/cppwp/n4868/alg.min.max)). Put the two draws in named variables first. If you call it with the two draws directly, the references are not valid after the statement. Write this as a `NOTE`.
- **Equal parents give a copy.** The child is then the same as the parent. Accept this, because mutation can still change the copy.

## Steps

You write the code. Build after each step.

1. **Module.** Add the two imports.
2. **`make_child`, segment.** Make the child and the marks with parentheses, because braces make a list with one element. Then copy and mark the segment.
3. **`make_child`, other nodes.** Add the second loop. Use `std::size_t` for all positions.
4. **`apply_order_crossover` checks.** Do them before you make the distribution. Its limits must obey `a <= b` ([C++20 draft](https://timsong-cpp.github.io/cppwp/n4868/rand.dist.uni.int)).
5. **`apply_order_crossover` draw.** Draw two positions from `0` to `size() - 1`, put them in order, and call `make_child`.
6. **Tests.** See the next section.
7. **Close out.** Update the status table in `CLAUDE.md`, and run the `update-changelog` skill.

## Tests

The repository has no test setup, so use a temporary `main`. Our nodes start at 0, so subtract 1 from each node of the example.

| Test | Expected result |
| --- | --- |
| Parents of the example, 100,000 draws | One child is `7 6 2 3 4 0 1 5` |
| The same parents in the other order, 100,000 draws | One child is `3 4 5 7 6 0 1 2` |
| All different children of the example | The same set as a simple O(n²) reference for all 36 segments: 31 children |
| Parents with 8 and 7 nodes | `std::invalid_argument` |
| Equal parents | A copy of the parent |
| 1 node | `0` |
| 2, 3, and 100 nodes, 10,000 draws each | The constructor of `Individual` accepts each child |
| Two generators with the same seed | The same children |

`make_child` is private, so the first three tests use many draws to find each segment.

## Measurements

I built a temporary prototype against your modules (g++ 16.2, `-O2`). It is not in the repository. It passed all of these tests. I did not test empty parents.

### Time

Parents are 2-opt tours of random nodes.

| Nodes | OX | OX and 2-opt |
| --- | --- | --- |
| 280 | 1.3 µs | 9.6 µs |
| 1,002 | 4.2 µs | 191 µs |
| 5,000 | 21 µs | 757 µs |

2-opt uses most of the time, so do not optimize the crossover now.

### Quality

I ran a test genetic algorithm: population 200, `s` = 3, 10% swap mutation, 2-opt, one elite, 200 generations, and 10 seeds. The table gives the average gap above the known optimum, and the standard deviation.

| Instance | OX | OX, segment can go around the end | No crossover | No crossover, 100% mutation |
| --- | --- | --- | --- | --- |
| `a280` | 0.00% ± 0.00 | 0.00% ± 0.00 | 0.40% ± 0.49 | 0.27% ± 0.43 |
| `pcb442` | 0.35% ± 0.07 | 0.38% ± 0.10 | 0.75% ± 0.31 | 0.48% ± 0.10 |
| `pr1002` | 0.87% ± 0.19 | 0.80% ± 0.16 | 2.02% ± 0.32 | 1.11% ± 0.21 |

- **Crossover is useful on the largest instance:** on `pr1002`, OX has a clearly smaller average gap than both versions without crossover. On the smaller instances, the advantage over 100% mutation is small or not certain. See the second run.
- **The simple segment is sufficient:** the difference between the two OX versions is smaller than the variation between seeds.
- **OX keeps most edges:** in the first generation, only 1.2% to 2.1% of the edges of a child are in neither parent.

#### Second Run

A second test genetic algorithm used the same parameters and 10 seeds. The details of the two programs can be different. It did not include the segment that can go around the end.

| Instance | OX | No crossover | No crossover, 100% mutation |
| --- | --- | --- | --- |
| `a280` | 0.00% ± 0.00 | 0.26% ± 0.38 | 0.00% ± 0.00 |
| `pcb442` | 0.36% ± 0.10 | 0.77% ± 0.46 | 0.47% ± 0.15 |
| `pr1002` | 0.85% ± 0.18 | 2.13% ± 0.32 | 1.11% ± 0.19 |

- **`a280`:** OX has no advantage over 100% mutation.
- **`pcb442`:** the advantage over 100% mutation is small compared with the variation between seeds.
- **`pr1002`:** the advantage is clear.

**Recommendation:** use OX with the simple segment. Measure again with the real generation loop.

## Decisions for Later

These do not change the `crossover` module.

| Question | Recommendation |
| --- | --- |
| Use crossover for each child? | Start with yes. The measurements used it for each child |
| Add edge recombination (ER)? | Not now. Finish the pipeline first, then compare ER with OX |
