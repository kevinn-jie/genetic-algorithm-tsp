# Distance Module Plan

## Status

**Last update:** 2026-12-15

**Now:** The user accepted step 3. Step 4 is written and waits for the user's acceptance. Do not start step 5 before that.

| Step | Work | Status | Check |
| --- | --- | --- | --- |
| 1 | `compute_distance` | Done | `pcb442` identity tour = 221,440 |
| 2 | `DistanceMatrix` constructor and data members | Done | Size, zero diagonal, and symmetry correct for `pcb442`, `a280`, `berlin52` |
| 3 | `operator()` and `get_dimension()` | Done | All cells correct for `pcb442`, `a280`, `berlin52`, `pr2392` |
| 4 | `compute_tour_length` | In review | Optimal tours of `berlin52`, `a280`, `pcb442`, `pr2392` correct; `pcb442` identity = 221,440; 1 node = 0; 400 random tours agree with a loop |
| 5 | `test/distance_test.cpp` | Not started | |
| 6 | Verification and `cpp-review` | Not started | |

Status values: Not started, In progress, In review, Done, Blocked. A step is Done only after the user accepts it.

**Open feedback:**

* `compute_distance` has one TODO: state its precondition.
* `instance` must reject coordinates that make a distance too large for `int` (user decision). This work is not started.

**Known limits now:** The repository has no test until step 5. The checks used a temporary program outside the repository.

### Log

| Date | Change |
| --- | --- |
| 2026-12-12 | Plan approved and saved. |
| 2026-12-12 | Claude wrote steps 1 and 2 in `src/distance.cppm`. The file compiles with no warnings. |
| 2026-12-12 | The user changed names: members `dimension` and `distances`, parameter `nodes_`. |
| 2026-12-12 | `cpp-review` of `src/distance.cppm`: one TODO added. The file compiles with no warnings. |
| 2026-12-12 | Added the `noexcept` decisions to the plan. The user added `noexcept` to `compute_distance`. |
| 2026-12-14 | The user accepted steps 1 and 2, and the name `node_count()`. |
| 2026-12-14 | Claude wrote step 3 in `src/distance.cppm`. The file compiles with no warnings. No `cpp-review`, as the user asked. |
| 2026-12-15 | The user renamed `node_count()` to `get_dimension()` and accepted step 3. |
| 2026-12-15 | Claude wrote step 4 in `src/distance.cppm` with `std::transform_reduce`. The file compiles with no warnings. |

**Update rule:** At the end of each sitting, update the date, the "Now" line, the step table, the open feedback, and the log.

## Context

`src/instance.cppm` loads a `.tsp` file and returns an `InstanceFile` (a name and a `std::vector<Node>`). `src/distance.cppm` was empty at the start of this plan. The genetic algorithm needs fast node-to-node distances and correct tour lengths.

This plan gives the specification, the design choices, and the open considerations for `distance`. The result is a small module that agrees with TSPLIB 95 and that future modules can import.

**Work split:** Claude writes a step when the user asks for it. The user reviews each step before the next one starts.

| File | Change | Author |
| --- | --- | --- |
| `.claude/plans/distance_module.md` | This plan and its status | Claude |
| `src/distance.cppm` | Implement the module | Claude (steps 1 to 4) |
| `test/distance_test.cpp` | New test program | Not assigned |
| `src/instance.cppm` | No change. Reuse `Node`, `InstanceFile`, and `read_instance_file`. | None |

## 1. Scope

| In scope | Out of scope | Future owner |
| --- | --- | --- |
| `EUC_2D` distance | Other edge weight types | `distance`, when the loader accepts them |
| Full distance matrix | Nearest-neighbor lists | `neighbors` |
| Tour length | 2-opt gain, fitness cache, stop rule | `algorithm` |
| | Known optimal length | `optimum` (lookup) |
| | Time measurement, output, error messages | `main`, `logging` |

Reason: each module has one reason to change [SD G2]. Nearest-neighbor lists change when the local search changes. Distances do not.

## 2. Interface

```cpp
export module distance;

import std;
import instance;

// NOTE: no export, so only this module can use it
int compute_distance(Node const& first, Node const& second) noexcept;

export class DistanceMatrix {
public:
    explicit DistanceMatrix(std::span<Node const> nodes_);

    int operator()(int node1, int node2) const noexcept;
    std::size_t get_dimension() const noexcept;

private:
    std::size_t dimension;
    std::vector<int> distances;
};

export long long compute_tour_length(std::span<int const> tour, DistanceMatrix const& distances) noexcept;
```

## 3. Specifications

### `compute_distance`

* Formula: `nint(sqrt(xd * xd + yd * yd))`, in `double` [TSPLIB §2, §2.1].
* Rounding: `static_cast<int>(value + 0.5)`. TSPLIB permits this replacement for `nint` [TSPLIB §2].
* Result: symmetric, zero or more, and zero for the same node.
* Two different nodes can have distance 0. `a280` has one pair with the same coordinates.

### `DistanceMatrix`

* **Invariant:** `distances.size() == dimension * dimension`, and cell `(a, b)` equals cell `(b, a)`. The constructor sets it [Tour §4.3; CG C.41].
* **Index:** node index = TSPLIB node ID - 1. `read_nodes` in `src/instance.cppm` already guarantees the order.
* **Layout:** one flat vector, row-major. Cell `(a, b)` is at `a * dimension + b`.
* **Cost:** O(n²) time and memory to build. O(1) to read.
* **Precondition of `operator()`:** each index is from 0 to `get_dimension() - 1`. The function does not check it.
* **Errors:** the constructor can throw `std::bad_alloc`. It does not catch it.

### `compute_tour_length`

* Adds each edge in the tour, and the edge from the last node to the first node.
* **Precondition:** the tour has each node index one time. It is not empty.
* A tour with 1 node has length 0.

## 4. Design Choices

| Choice | Reason | Reference |
| --- | --- | --- |
| `class` for the matrix | It has an invariant. `Node` has none, so `struct` is correct there. | [CG C.2], [Tour §4.3] |
| `explicit` constructor | It prevents a hidden, O(n²) conversion from nodes to a matrix. | [CG C.46] |
| No destructor, copy, or move code | `std::vector` owns the memory (rule of zero). | [Tour §6.1.1], [CG C.20] |
| `compute_tour_length` is a free function | It does not need private data. | [Tour §5.6 item 6], [CG C.4] |
| `compute_distance` is a free function | It is easier to test and reuse than a private member function. | [SD G4] |
| `compute_distance` is not exported | The importer sees only the exported names. Export it only when a caller needs it. | [Tour §3.2.2] |
| `std::span<T const>` parameters | The functions read a sequence and do not own it. The span also keeps its size. | [Tour §15.2.2], [CG F.24] |
| The matrix does not keep the nodes | It needs coordinates only in the constructor. No reference can dangle. | Design decision |
| `int` node index | Signed types are correct for arithmetic and subscripts. Convert to `std::size_t` only in `operator()`. | [CG ES.102, ES.107] |
| `static_cast` for each conversion | It shows that the narrowing is deliberate. | [Tour §1.4.2], [CG ES.46] |
| `int` cells | TSPLIB distances are integers. `int` uses half the memory of `long long`. | [TSPLIB §2] |
| `long long` tour length | `usa13509` has coordinates up to 1.24 million. A random tour can be longer than the 32-bit limit. | Measured |
| Flat vector, not a vector of vectors | One block gives predictable memory access. | [CG Per.19] |
| Full matrix, not a triangle | A triangle saves half the memory but adds an index comparison to each read. | [CLRS §22.1] for the symmetry |
| `noexcept` on `compute_distance`, `operator()`, the size function, and `compute_tour_length` | They only calculate or read, so they do not throw. It documents this behavior. Do not expect a clear speed increase. | [Tour §4.6 items 17, 18] |
| No `noexcept` on the constructor | The vector can throw `std::bad_alloc`. With `noexcept`, the program terminates and `main` cannot catch the error. | [Tour §4.3, §4.5.3] |
| No base class, template, or strategy | There is one metric and no known second one (YAGNI). | [SD G2, G5] |

### Why a Matrix

A matrix gives an edge weight in constant time but needs O(n²) memory [CLRS §22.1]. A TSP graph is complete, so no cell is wasted except by symmetry.

Scratch test, GCC 16.2, `-O2`, random node pairs:

| Instance | Matrix size | Build | Matrix read | Direct calculation |
| --- | --- | --- | --- | --- |
| `berlin52` | 11 KB | < 0.001 s | 1.25 ns | 2.08 ns |
| `pr2392` | 23 MB | 0.009 s | 1.83 ns | 2.09 ns |
| `d18512` | 1.37 GB | 0.869 s | 3.71 ns | 2.24 ns |

* The matrix is faster for small and medium instances.
* For `d18512`, the matrix is slower. The probable cause is cache misses.
* This is one run with random pairs. Real 2-opt reads are more local, so this test does not decide the question.

## 5. Module Interaction

```text
instance  <- distance <- neighbors <- algorithm <- main
logging   <- main
optimum   <- main
```

An arrow points to the imported module. `main` can import all modules, and `algorithm` also imports `distance`. There are no cycles.

| Module | Contract with `distance` |
| --- | --- |
| `neighbors` | Takes `DistanceMatrix const&`. Sorts by distance, then by index, so that equal distances give the same list each time. |
| `algorithm` | Takes `DistanceMatrix const&`. Uses `compute_tour_length` for fitness and `operator()` for 2-opt gain. |
| `main` | Owns the matrix in one `const` variable. Measures the build time. Catches exceptions and adds the file path. |
| `logging` | Does not import `distance`. Gets plain results. Writes node ID = index + 1. |

Sketch of `main`:

```cpp
InstanceFile const instance_file{read_instance_file(file_path)};
DistanceMatrix const distances{instance_file.nodes};
```

* **Import is not transitive** [Tour §3.2.2]. A file that uses `Node` must import `instance`, although it imports `distance`.
* **Threads:** the matrix does not change after construction. Data races need mutable shared data, so parallel reads are safe [Tour §18.1].

## 6. Considerations

### Decide Now

* **Initialization:** use `distances(dimension * dimension)` with parentheses. Braces make a list with one element. Declare `dimension` before `distances`, because members initialize in declaration order.
* **Overflow in the index:** convert to `std::size_t` before the multiplication. An `int` product overflows when n is more than 46,340.
* **Range checks:** keep `operator()` unchecked, because it is the hot path. The *Tour* gives approximately 10% as the cost of full checks [Tour §12.2.2]. GCC already checks `vector` subscripts in builds without optimization, and `-D_GLIBCXX_ASSERTIONS` adds the checks to other builds [GCC]. This does not find an incorrect column that stays inside the vector.

### Decide Later

| Topic | Trigger | Probable solution |
| --- | --- | --- |
| Large instances | Real 2-opt is slow, or memory is not sufficient | Set a size limit and calculate directly above it. The matrix must then keep the nodes. `operator()` hides the change from callers [CG Per.6, Per.7]. |
| Slow memory, not an exception | n² is larger than physical memory | The system can become slow long before `std::bad_alloc` [Tour §4.3]. Use the same size limit. |
| Second metric | The loader accepts another `EDGE_WEIGHT_TYPE` | Return the type from the loader, then choose the function in the constructor. |
| Very large coordinates | Input is not from TSPLIB | A `double` outside the `int` range is undefined behavior on conversion [cppreference]. Decided: reject it in `instance`, not here. |
| Very small instances | n is 1 or 2 | `algorithm` rejects sizes that its operators cannot use. |
| Parallel build | Build time matters | The slowest measured build is 0.869 s, so do not do this now. |

### Note for 2-opt

Rounded distances can break the triangle inequality. Example: points at x = 0, 1.4, and 2.8 have distances 1, 1, and 3. Do not use the triangle inequality to skip moves.

The neighbor count is a quality choice. Lin-Kernighan used the 5 nearest neighbors, but one optimal link in a 532-city problem goes to the 22nd nearest neighbor [LKH, pp. 15, 17]. Keep this count a parameter of `neighbors`.

## 7. Implementation Steps

1. Write `compute_distance`.
2. Write the constructor. Calculate each pair one time and write both cells. The diagonal stays 0.
3. Write `operator()` and the size function, both `const noexcept`.
4. Write `compute_tour_length`, with `noexcept`.
5. Write `test/distance_test.cpp`.
6. Run the verification. Then use the `cpp-review` skill for a review.

## 8. Verification

### Build

These flags compiled a sketch of this interface with `instance.cppm`. The sketch used `-std=c++23`. The `std` module also compiles with `-std=c++20`.

```bash
export PATH=/c/msys64/ucrt64/bin:$PATH
FLAGS="-std=c++20 -fmodules -Wall -Wextra -Wconversion"
g++ $FLAGS -fsearch-include-path -c bits/std.cc -o build/std.o
g++ $FLAGS -c -x c++ src/instance.cppm -o build/instance.o
g++ $FLAGS -c -x c++ src/distance.cppm -o build/distance.o
g++ $FLAGS test/distance_test.cpp build/*.o -o build/distance_test.exe
```

* Build in this order, because each import needs the compiled module.
* Keep the `PATH` line. Without it, the sketch stopped with no output in Git Bash. The probable cause is the Git version of the `libstdc++` DLL.

### Tests

| Test | Expected result | Source |
| --- | --- | --- |
| `pcb442`, tour 1, 2, ..., n | 221,440 | [TSPLIB §2.7] |
| `berlin52`, optimal tour | 7,542 | `res/optimal_tour_lengths.txt` |
| `pr2392`, optimal tour | 378,032 | `res/optimal_tour_lengths.txt` |
| Cell `(a, a)` | 0 | Section 3 |
| Cells `(a, b)` and `(b, a)` | Equal | Section 3 |
| Tour with 1 node | 0 | Section 3 |

* `pcb442` is the best first test, because it needs no tour file. A separate calculation with the local file gave 221,440.
* The sketch gave the known optimum for all 18 `EUC_2D` instances that have a file in `res/optimal_tours/`.
* Optimal tour files use 1-based IDs and end with `-1`. Subtract 1 from each ID.

## 9. References

| Key | Source |
| --- | --- |
| [Tour] | Stroustrup, *A Tour of C++*, 3rd Edition (local PDF) |
| [SD] | Iglberger, *C++ Software Design*, 1st Edition (local PDF). "G" is the guideline number. |
| [CLRS] | *Introduction to Algorithms*, 3rd Edition, §22.1 (local PDF) |
| [LKH] | Helsgaun, *An Effective Implementation of the Lin-Kernighan Traveling Salesman Heuristic* (local PDF) |
| [TSPLIB] | Reinelt, [TSPLIB 95](https://www.or.uni-bonn.de/lectures/ws17/co_exercises/programming/tsp/tsp95.pdf) |
| [CG] | [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) |
| [GCC] | [GCC 15 changes](https://gcc.gnu.org/gcc-15/changes.html), [libstdc++ macros](https://gcc.gnu.org/onlinedocs/libstdc++/manual/using_macros.html) |
| [cppreference] | [Implicit conversions](https://en.cppreference.com/w/cpp/language/implicit_conversion) |

*Beautiful C++* is not in `.claude/used_documentation/`. The C++ Core Guidelines replace it here, as `CLAUDE.md` permits.
