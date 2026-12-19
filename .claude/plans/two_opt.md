# Plan: `two_opt` Module

## Goal

Add `src/two_opt.cppm`. It improves one tour with 2-opt local search and returns the improved tour. The generation loop will call it one time for each offspring, after crossover and mutation.

## Position in the Pipeline

```text
distance ──► neighbors ──► two_opt ──► (generation loop) ◄── population
```

- `two_opt` imports `std`, `distance`, and `neighbors`.
- `two_opt` does not import `population`. It accepts and returns a `std::vector<int>`, not an `Individual`.
- The caller makes the new `Individual`. Its constructor validates the tour and calculates the exact length.

```cpp
Individual offspring{apply_two_opt(std::move(child_tour), distance_matrix, neighbor_lists), distance_matrix};
```

## What the Sources Say

| Topic | Finding | Source |
| --- | --- | --- |
| Role in the hybrid | The genetic algorithm finds the hills, and local search climbs them | Goldberg, p. 202 |
| Place in the loop | Apply local search to each new individual, and replace the individual with the result | Larrañaga, 5, p. 161, step 4 |
| Move | Remove edges {A, B} and {C, D}. Add {A, C} and {B, D}. This reverses one path of the tour | Applegate, 4.4, p. 104; Helsgaun, 2.3.2, p. 6 |
| Stop condition | Continue until no move makes the tour shorter | Helsgaun, 2.3.2, p. 6 |
| Pruning | If a move has a positive gain, one order of its edges has only positive partial gains | Helsgaun, 3.1, p. 11 |
| Candidates | Examine only near neighbors, in ascending order | Helsgaun, 3.2 (rule 5), p. 15, and 4.1, p. 28 |
| Don't-look bits | Skip a node after its search fails. Examine it again when it is an end node of a move | Helsgaun, 5.4, p. 46; Applegate, 15.1, p. 434 |
| Nodes to mark | Mark only the end nodes of the move. This was the fastest of five options | Applegate, Table 15.16, p. 454 |
| Order of nodes | A queue was faster than a stack or a priority queue | Applegate, Table 15.18, p. 455 |
| Tour data structure | An array plus an inverse array is adequate to approximately 10,000 nodes | Applegate, 15.2, p. 439 and p. 449 |
| Reversal | Reverse the shorter of the two paths | Helsgaun, 5.2, p. 44; Applegate, 15.2, p. 440 |
| Quality limit | A 2-optimal tour can be almost 2 times the optimum (worst case, n ≥ 8) | Rosenkrantz, Theorem 6, p. 579 |

Applegate's tables are for Chained Lin-Kernighan on `usa13509`, not for 2-opt. The measurements below check the same decisions for 2-opt.

Holland (6.3, p. 106) uses inversion to change the linkage of a string. Larrañaga (4.3.15, p. 150) says that this inversion is the basis of 2-opt. Hoos and Cormen (35.2) have no 2-opt guidance.

## Algorithm

```text
put all nodes in the queue, in tour order
while the queue is not empty
    remove the first node
    for each direction (next, previous)
        adjacent = node after `node` in this direction
        removed = d(node, adjacent)
        for each candidate in the neighbor list of node
            added = d(node, candidate)
            if added >= removed: stop this list
            candidate_adjacent = node after `candidate` in this direction
            if removed + d(candidate, candidate_adjacent) > added + d(adjacent, candidate_adjacent)
                make the move
                put the four end nodes in the queue, if they are not in it
                go to the next node in the queue
```

### Path to Reverse

| Direction | Edges removed | Path to reverse |
| --- | --- | --- |
| Next | (node, adjacent), (candidate, candidate_adjacent) | adjacent to candidate |
| Previous | (adjacent, node), (candidate_adjacent, candidate) | candidate to adjacent |

### Why It Is Correct

- **Two directions are necessary.** In an improving move, at least one added edge is shorter than a removed edge that shares a node with it. That node can be at either end of the removed edge. One direction finds only half of these moves.
- **`break` is safe.** `NeighborLists` sorts each list by distance, so all later candidates also fail the test.
- **The loop always stops.** Each move makes an integer length smaller. Use `>`, not `>=`: a move with zero gain can repeat forever.
- **No special case is necessary** when `candidate` is adjacent to `node`. The gain is then 0.
- **`int` is sufficient.** `instance` limits the coordinates so that the sum of two distances fits in an `int`. Compare the two sums, as shown above.

### Known Limit

One call does not guarantee a 2-optimal tour. The neighbor lists omit some moves. The don't-look bits also omit some, because a node is not examined again when only the edges of its candidate change. This is the usual exchange of quality for speed (Applegate, p. 434).

## Design

| Item | Exported | Responsibility |
| --- | --- | --- |
| `apply_two_opt` | Yes | The main loop |
| `IndexedTour` | No | Holds the tour and the position of each node. Reverses a path |
| `WorkQueue` | No | Holds the nodes to examine, each node one time. This is the don't-look bit |
| `Move` | No | The four end nodes and the direction |
| `find_improving_move` | No | Searches from one node. Returns `std::optional<Move>` |

```cpp
export std::vector<int> apply_two_opt(std::vector<int> tour, DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists);
```

### Decisions

| Decision | Reason | Alternative |
| --- | --- | --- |
| Free function | It needs no private data of another class (A Tour of C++, 5.6 [6]; C++ Software Design, Guideline 4) | `Individual::improve()` makes `population` depend on `neighbors` |
| Tour by value, returned by value | The caller can move the offspring in, with no copy. `Individual` stays immutable | A `std::span<int>` parameter changes the caller's data |
| `IndexedTour` is a class | It has an invariant: `position_vector[tour[i]] == i` (A Tour of C++, 4.3) | Two loose vectors can become different |
| First improving move | It is simple, and it is what Helsgaun does (3.1, p. 14) | The best move of each node needs more checks |
| Array, not a linked list | It is fast to 10,000 nodes, and the `n²` distance matrix is the limit before that | A two-level list is necessary only for larger instances |
| No random numbers, no global data | Many threads can call it at the same time | None |

### Errors

The `IndexedTour` constructor throws `std::invalid_argument` if the tour is not a permutation of the nodes. Initialize all positions to `-1`, then examine each node before you use it as an index:

- The tour size is not equal to the dimension.
- The node is out of range.
- The node already has a position.

This check is necessary here. `Individual` validates only after 2-opt, and a bad index is undefined behavior before that.

`NeighborLists` must come from the same `DistanceMatrix`. Write this as a `NOTE`.

## Steps

You write the code. Build after each step.

1. **Module and `IndexedTour` constructor.** Add the three checks. Test with bad tours.
2. **`get_next` and `get_previous`.** Go around at the two ends of the array. An `if` is sufficient; `%` is not necessary.
3. **`reverse_path(first_node, last_node)`.**
    - Calculate the node count of the path. If the result is 0 or less, add `n`.
    - If the path has more than half of the nodes, reverse the other path: from after `last` to before `first`.
    - Swap from the two ends to the middle. Update the two positions at each swap.
4. **`WorkQueue`.** Use `std::deque<int>` and `std::vector<bool>`. `push` ignores a node that is in the queue.
5. **`find_improving_move`.** Write the next direction first, then add the previous direction.
6. **`apply_two_opt`.** Construct `WorkQueue` from the tour before you move the tour into `IndexedTour`.
7. **Tests.** See the next section.
8. **Close out.** Update the status table in `CLAUDE.md`, and run the `update-changelog` skill.

## Tests

The repository has no test setup, so use a temporary `main`.

| Test | Expected result |
| --- | --- |
| Empty tour, wrong size, duplicate node, node out of range, node `-1` | `std::invalid_argument` |
| 1, 2, and 3 nodes | Same length, no crash |
| Square `(0,0) (1,0) (1,1) (0,1)` with crossed tour `0 2 1 3` | Length 4 |
| Any random tour | The result is a valid tour and is not longer |
| 2 to 11 random nodes. Call again until the tour does not change | A check of all edge pairs finds no improving move |
| Same input two times | Same output |
| `kroA100`, random tours | Average of approximately 7% above the optimum |

In the fifth test, 11 nodes is the maximum because the default list of 10 neighbors then contains all other nodes. Do not do this test after only one call: 40 of 20,000 tours failed it because of the don't-look bits.

## Measurements

I built a temporary prototype against your four modules (g++ 16.2, `-O2`). It is not in the repository. All gaps are averages above the known optimum, from random tours.

| Instance | Design, k = 10 | Time for each tour |
| --- | --- | --- |
| `berlin52` | 8.3% | 0.007 ms |
| `kroA100` | 7.2% | 0.015 ms |
| `a280` | 13.9% | 0.058 ms |
| `pcb442` | 9.5% | 0.12 ms |
| `pr1002` | 19.5% | 0.51 ms |
| `pr2392` | 26.5% | 2.2 ms |

Effect of each decision on `pr1002`, from an earlier version of the prototype that repeats the search on a node after a move:

| Version | Gap | Time |
| --- | --- | --- |
| Design, k = 10 | 20.3% | 0.59 ms |
| One direction only | 93.3% | 0.49 ms |
| Always reverse the inner path | 20.9% | 1.13 ms |
| Stack, not queue | 24.8% | 0.67 ms |
| All edge pairs, no neighbor lists | 12.9% | 13.6 ms |
| Design, k = 20 | 9.3% | 0.63 ms |

## Decisions for Later

These do not change the `two_opt` module.

| Question | Data | Recommendation |
| --- | --- | --- |
| Is `default_neighbor_count` of 10 sufficient? | From random tours, k = 20 is much better on large instances. In a test genetic algorithm (population 200, 200 generations, 5 seeds), the final gap on `pr1002` was 0.84% for k = 10 and 0.79% for k = 20. On `pcb442` it was 0.37% and 0.44% | Keep 10. Measure again with the real generation loop |
| Apply 2-opt to the initial population? | Larrañaga does this (p. 161, step 2). In the same test with k = 10, the final gap on `pr1002` was 0.83% with it and 0.84% without it | Decide in the generation loop. The run time was almost the same |
| Use Or-opt or Lin-Kernighan? | These give better tours (Applegate, 4.4, p. 106) | Not now. Finish the pipeline first |

Five seeds are not sufficient to prove small differences.
