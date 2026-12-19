# Neighbors Module Plan

## Status

**Last update:** 2026-12-18

**Now:** Claude wrote step 1 at the user's request. The user reviews it.

| Step | Work | Status |
| --- | --- | --- |
| 1 | `NeighborLists` class, data members, and constructor | In review |
| 2 | `operator[]` and `get_neighbor_count()` | Not started |
| 3 | Verification | Not started |
| 4 | `cpp-review` | Not started |

Status values: Not started, In progress, In review, Done. A step is Done only after the user accepts it.

**Update rule:** At the end of each sitting, update the date, the "Now" line, and the step table.

## Goal

`src/neighbors.cppm` stores the nearest nodes of each node. 2-opt then checks only these nodes as candidates, approximately n × k checks for each pass and not n² / 2.

**Work split:** The user writes the code. Claude reviews each step and runs the checks.

## Decisions

| Topic | Decision (confirmed by the user) | Reason |
| --- | --- | --- |
| Selection | The k nearest nodes | Needs only `DistanceMatrix`. Quadrant neighbors are better for clusters, but they need coordinates [TSP, pp. 451-452]. |
| Count | Parameter, default 10 | See the measurements below. |
| Count too large | Reduce to n - 1 | Small instances work with the default. |
| Access | `neighbor_lists[node]` gives a `std::span<int const>` | 2-opt can use a range-for loop and stop early. A span does not own the data [Tour §15.2.2]. |
| Class name | `NeighborLists` | One list for each node. |
| Type of `dimension` | `std::size_t` | Same type as `DistanceMatrix::get_dimension()`, so there is no narrowing. |
| Tests | Temporary programs outside the repository | No test file is added. |

## Interface

```cpp
export module neighbors;

import std;
import distance;

export inline constexpr int default_neighbor_count{10};

export class NeighborLists {
public:
    explicit NeighborLists(DistanceMatrix const& distance_matrix, int requested_count = default_neighbor_count);

    std::span<int const> operator[](int node) const noexcept;
    int get_neighbor_count() const noexcept;

private:
    std::size_t dimension;
    int neighbor_count;
    std::vector<int> neighbor_vector;
};
```

The file also needs the same global module fragment as `src/distance.cppm`, because it uses `assert`.

## Specification

* **Invariant:** `neighbor_vector.size() == dimension * neighbor_count`. The list of node `a` starts at `a * neighbor_count`.
* **Order:** each list is sorted by distance, then by node index. A node is never in its own list.
* **Count:** `get_neighbor_count()` gives the count after the reduction, not the requested count.
* **Preconditions, checked with `assert`:** The matrix is not empty. `requested_count` is more than 0. `node` is from 0 to `dimension - 1`.
* **Errors:** the constructor can throw `std::bad_alloc`, so it is not `noexcept`.
* **Lifetime:** a span is valid only while its `NeighborLists` object exists.

## Steps

### 1. Class and Constructor

1. Declare `dimension` before `neighbor_count`, because the count uses it. Members initialize in declaration order.
2. For each node, put a (distance, node) pair for each other node in a candidate vector.
3. Sort only the first `neighbor_count` pairs. Then copy their nodes to `neighbor_vector`.

Hints:

* `std::pair` compares the first value, then the second. This gives the correct order with no custom comparison.
* The order must include the node index, because `partial_sort` does not keep the order of equal elements [cppreference].
* Create the candidate vector one time, outside the loop, and clear it for each node.
* Use `std::ranges::partial_sort`, not a full sort. See the measurements below.
* Convert to `std::size_t` before each multiplication.

### 2. Read Functions

1. `operator[]`: check `node`, then return the part of `neighbor_vector` for that node. See `std::span::subspan`.
2. `get_neighbor_count()`: return the member.

### 3. Verification

| Check | Expected result |
| --- | --- |
| `pcb442` and `a280`, all lists | Equal to the first 10 nodes of a full sort |
| `a280`, nodes 170 and 171 (same coordinates) | Each is in the list of the other, with distance 0 |
| Instances with 1, 2, 3, 10, and 11 nodes | Count = 0, 1, 2, 9, and 10 |
| Incorrect `node` or `requested_count` in a debug build | `assert` stops the program |
| Compile with `-std=c++20 -fmodules -Wall -Wextra -Wconversion -Wshadow` | No warnings |

Build `neighbors` after `distance`, because it imports that module.

### 4. Review

Use the `cpp-review` skill for `src/neighbors.cppm`.

## Measurements

Claude tested a sketch of this design in the scratchpad. It compiled with no warnings, and its lists and counts were correct for `pcb442`, `a280`, and the five small sizes.

**Optimal tour edges that are in neither node's list** (11 instances):

| Count | Instances with missing edges | `pr1002` | `pr2392` |
| --- | --- | --- | --- |
| 5 | 8 | 15 | 44 |
| 8 | 3 | 5 | 3 |
| 10 | 1 | 5 | 0 |
| 16 | 1 | 3 | 0 |
| 20 | 0 | 0 | 0 |

**Build time**, count 16, one run, `-O2 -DNDEBUG`:

| Instance | Full sort | `partial_sort` |
| --- | --- | --- |
| `pr2392` | 0.18 s | 0.02 s |
| `d18512` | 15.9 s | 1.3 s |

## Decide Later

| Topic | When |
| --- | --- |
| Default count | When 2-opt works. The previous implementation used 16 and noted a lower error than with 10, so compare both. |
| Quadrant neighbors | If clustered instances, such as `fl1577`, give poor tours. |
| Parallel build | If the build time matters. Each list is independent. |

## Use in 2-opt

* Stop the loop when the candidate distance is not less than the distance of the edge that 2-opt removes. The lists are sorted, so no later candidate can be better.
* The lists are not symmetric: `b` can be in the list of `a`, but `a` not in the list of `b`. The previous 2-opt also used such lists.

## References

| Key | Source |
| --- | --- |
| [Tour] | Stroustrup, *A Tour of C++*, 3rd Edition (local PDF) |
| [TSP] | Applegate et al., *The Traveling Salesman Problem: A Computational Study*, chapter 15 (local PDF) |
| [cppreference] | [std::ranges::partial_sort](https://en.cppreference.com/cpp/algorithm/ranges/partial_sort) |
