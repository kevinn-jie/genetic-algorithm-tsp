# Genetic Algorithm Pipeline Plan

## Goal

Connect the eight modules into one program that solves a TSPLIB `EUC_2D` instance. This plan adds three files:

| File | Content |
| --- | --- |
| `src/genetic_algorithm.cppm` | The generation loop and the stop conditions (pipeline steps 3 to 6) |
| `src/optimal_length.cppm` | Reads the known optimal length from `res/optimal_tour_lengths.txt` |
| `src/main.cpp` | Command-line arguments, error messages, output (pipeline steps 1 and 2) |

Not in this plan: threads, run files, plots, and batch runs. Do them after the single-thread version works.

## Sources

| Short name | Source |
| --- | --- |
| Larrañaga | *Genetic Algorithms for the Travelling Salesman Problem*, in `.claude/used_documentation/` |
| Helsgaun | *An Effective Implementation of the Lin-Kernighan Traveling Salesman Heuristic*, in `.claude/used_documentation/` |
| Tour | *A Tour of C++ (3rd Edition)*, in `.claude/used_documentation/` |
| CSD | *C++ Software Design*, in `.claude/used_documentation/` |
| Beautiful C++ | Chapter and Core Guideline. There is no local copy, so the rule text comes from the [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) |
| Merz | [Memetic Algorithms for the Traveling Salesman Problem](https://content.wolfram.com/sites/13/2018/02/13-4-1.pdf), Merz and Freisleben, 2001 (online, not in the `CLAUDE.md` list) |

Goldberg is a scan with no text layer, and `pdftoppm` is not installed. Thus, this plan does not cite Goldberg (elitism, p. 115; tournament selection, p. 121).

## Algorithm

Larrañaga (5, p. 160 to 161) gives the usual structure of a genetic algorithm with local search:

1. Make a random or seeded initial population.
2. Apply local search to each individual of the initial population.
3. Make new individuals with the genetic operators.
4. Apply local search to each new individual.
5. Reduce the extended population to its original size with a selection criterion.
6. If no stop condition is true, go to step 3.

This project does step 5 differently. The children replace the full population, and only the elite stays (generational replacement with elitism). Larrañaga adds the children to the population and then selects from parents and children together. Merz (4.2.5, p. 326) does the same: it keeps the best of parents and children.

This project does the steps as follows:

```text
population ← make_population, then apply_two_opt to each individual   (steps 1, 2)
history    ← record of population
while no stop condition is true:
    next ← copy of find_elite(population)                              (elitism, step 5)
    while next is not full:
        parent1, parent2 ← select_parent two times                     (tournament)
        tour ← apply_order_crossover(parent1, parent2)                 (step 3)
        tour ← apply_swap_mutation(tour)
        tour ← apply_two_opt(tour)                                     (step 4)
        add Individual{tour} to next
    population ← next
    add record of population to history
return elite, history, stop reason
```

### Stop Conditions

Check them in this order, before each generation. Thus the loop also stops when the initial population already has the optimum.

| Order | Condition | Default |
| --- | --- | --- |
| 1 | Elite length ≤ known optimal length (only if the instance has one) | From `res/optimal_tour_lengths.txt` |
| 2 | Number of generations with no elite improvement ≥ stagnation limit | 200 (1.0.0 value) |
| 3 | Number of generations ≥ maximum generation count | 10,000 (1.0.0 value) |

## Measured Decisions

I tested four alternatives in a scratch prototype (GCC 16.2, `-O2`, seeds 1 to N). "Hits" is the number of runs that found the optimum.

| Variant | kroA200, 100 runs: hits | kroA200: mean error | rat783, 20 runs: mean error | rat783: ms per generation |
| --- | --- | --- | --- | --- |
| **Base (this plan)** | **74** | **0.012%** | **0.241%** | **5.5** |
| No 2-opt on initial population | 75 | 0.012% | 0.275% | similar |
| 2-opt starts only at changed nodes (Merz 4.3) | 63 | 0.018% | 0.341% | 2.5 (5 runs) |
| Double-bridge mutation, not swap | 71 | 0.014% | 0.345% | 5.7 (5 runs) |
| No duplicate lengths in population (Merz 4.2.5) | 82 | 0.009% | 0.311% | 11.6 |

Small instances (eil51, berlin52, kroA100, ch150, a280) found the optimum in 19 or 20 of 20 runs with the base design.

| Decision | Reason |
| --- | --- |
| 2-opt on the initial population | Larrañaga (5, p. 161), step 2. The measured effect is small, but the cost is one generation. Without it, the first tournament compares random tours |
| Full work queue in 2-opt (first overload of `apply_two_opt`) | The partial queue is 1.5 to 2 times faster, but it found fewer optima and gave a larger error. The full queue sets all don't-look bits to 0, as Helsgaun (5.4, p. 46) does at the start. Keep the partial queue as a later optimization (Core Guidelines Per.1, Per.6) |
| Keep swap mutation | Double-bridge gave no improvement. This closes the comparison from the mutation plan |
| Keep duplicates | The effect is different on the two instances, and it doubles the time. Merz (4.2.5, p. 326) removes them; test again later |
| Population size 200 | A population of 40 found fewer optima on ch150 (6 of 20) and kroA200 (8 of 20). Merz (4.2.5, p. 326) uses 10 to 40, but with Lin-Kernighan, which is a stronger local search |

## Interface

### `genetic_algorithm`

```cpp
export struct AlgorithmSettings
{
    int population_size{default_population_size};
    int tournament_size{default_tournament_size};
    double mutation_rate{default_mutation_rate};
    int maximum_generation_count{10'000};
    int stagnation_limit{200};
    std::optional<long long> optimal_length;
};

export enum class StopReason
{
    optimal_length,
    stagnation,
    maximum_generation_count
};

export struct GenerationRecord
{
    long long elite_length;
    double mean_length;
};

export struct AlgorithmResult
{
    Individual elite;
    std::vector<GenerationRecord> history;
    StopReason stop_reason;
};

export [[nodiscard]] AlgorithmResult run_genetic_algorithm(
    DistanceMatrix const& distance_matrix,
    NeighborLists const& neighbor_lists,
    AlgorithmSettings const& settings,
    std::mt19937& generator
);
```

| Decision | Reason |
| --- | --- |
| One settings struct, not six parameters | Beautiful C++, 2.2 (I.23), p. 71; Tour, 2.6 [2], p. 28. The members are independent, so use `struct` (Core Guidelines C.2) |
| Defaults come from the module constants | One source for each value (Core Guidelines ES.45; CSD, Guideline 2 (DRY)) |
| `optimal_length` is `std::optional` | Not all instances have a known optimum |
| One result struct | Beautiful C++, 4.1 (F.21), p. 181 |
| `enum class StopReason` | The caller can show why the run stopped. Tour, 2.6 [7], p. 28; Beautiful C++, 4.2 (Enum.3), p. 193 |
| `history[0]` is the initial population | Then `history.size() - 1` is the number of generations |
| `mean_length` in the record | It shows convergence: when the mean comes near the elite, the population has lost diversity |
| Caller makes `NeighborLists` | Pipeline step 2 (precompute) is separate. A test can then use a different neighbor count |
| Module does not read files | It stays testable with nodes made in code (CSD, Guideline 4, PDF p. 52) |

### Internal Functions

Do not export these. Each one has one responsibility:

| Function | Task |
| --- | --- |
| `validate_settings` | Throw `std::invalid_argument` if `maximum_generation_count < 0` or `stagnation_limit <= 0`. The other modules validate the other settings |
| `make_improved_individual(tour, distance_matrix, neighbor_lists)` | `apply_two_opt`, then `Individual`. Used for the initial population and for each child |
| `make_child_tour(population, settings, generator)` | Selection, crossover, mutation |
| `make_next_population(...)` | Elite copy, then children until the population is full |
| `make_record(population)` | Elite length and mean length |
| `find_stop_reason(history, stagnation_count, settings)` | Returns `std::optional<StopReason>`. A pure function, so it is easy to test |

### `optimal_length`

```cpp
// NOTE: Each line is "name: length"
export std::optional<long long> find_optimal_length(std::filesystem::path const& file_path, std::string_view instance_name);
```

* Return `std::nullopt` if the file does not have the instance.
* Throw `std::runtime_error` with the full path in the message if the file does not open, or if a line is not `name: length`. The module adds the path itself, as the `instance` module does (see "Error Handling").
* Read with `file >> name >> length`. The file has CRLF line ends and the names end with `:`. `>>` skips `\r`, so no special code is necessary.

### `main`

```text
genetic_algorithm_tsp <instance.tsp> [seed]
```

* With no seed, use `std::random_device{}()`. Always print the seed, so you can repeat the run.
* Print the instance name, seed, elite length, number of generations, stop reason, and percent error if the optimum is known.
* `res/optimal_tour_lengths.txt` is relative to the working directory. Run the program from the repository root.

## Error Handling

Decision from the review: each module that reads a file adds the file path to its own messages. `main` adds only `"error: "`. This keeps the rule in one place for each file, and a test or a later batch run gets complete messages with no extra code.

| Module | Exception | Who adds the path |
| --- | --- | --- |
| `instance` | `std::runtime_error` | `read_node_file` catches it and throws it again with `file_path` added (done) |
| `optimal_length` | `std::runtime_error` | `find_optimal_length` puts the path in the message when it throws |
| All others | `std::invalid_argument`, `std::out_of_range` | No path. The message is a full sentence |

* In `main`, catch `std::exception const&` one time, print `"error: " + what()` to `std::cerr`, and return 1. Tour, 4.6 [7] and [9], p. 51 (a strategy early in the design; do not catch every exception in every function).
* Catch by reference (Core Guidelines E.15).
* `std::bad_alloc` comes from the distance matrix of a large instance. The `catch` in `main` also handles it. Tour (4.3, p. 46) warns that a large request can make the program slow before `bad_alloc` occurs.

## Steps

1. ~~Add the file path in the `instance` module.~~ Done.
2. Make `src/optimal_length.cppm`. Test it with `berlin52` (7542), a name that is not in the file, and a missing file.
3. Make `src/genetic_algorithm.cppm` with the structs and the enum.
4. Write `validate_settings`, `make_improved_individual`, `make_child_tour`, `make_record`, and `find_stop_reason`.
5. Write `make_next_population`.
6. Write `run_genetic_algorithm`:
    * Validate the settings.
    * Make the population, then replace each individual with `make_improved_individual`.
    * Add the first record. Then loop until `find_stop_reason` returns a value.
    * Reset the stagnation count to 0 when the elite length decreases; else add 1.
7. Write `src/main.cpp`.
8. Build and do the tests below.
9. Update `CLAUDE.md` (status table and "Build and Test") and `CHANGELOG.md` (use the `update-changelog` skill).

## Build

This command compiled the prototype with no warnings (13 s with the `std` module). Run it from the repository root, in PowerShell. The module order is the dependency order.

```powershell
g++ -std=c++20 -fmodules --compile-std-module -O2 -Wall -Wextra -Wpedantic `
    src/instance.cppm src/distance.cppm src/neighbors.cppm src/population.cppm `
    src/two_opt.cppm src/selection.cppm src/crossover.cppm src/mutation.cppm `
    src/optimal_length.cppm src/genetic_algorithm.cppm src/main.cpp `
    -o build/genetic_algorithm_tsp.exe
```

* `gcm.cache/` is in `.gitignore`.
* Git Bash finds `/mingw64/bin/libstdc++-6.dll` before the UCRT64 one, and the program then exits with code 127 and no message. PowerShell finds the correct DLL. In Git Bash, add `-static`.

## Pitfalls

| Pitfall | Correct method |
| --- | --- |
| `std::transform_reduce(..., &Individual::get_length)` does not compile. `transform_reduce` does not use `std::invoke` | Use a lambda. (`std::ranges::min_element` accepts the member pointer, because ranges algorithms use `std::invoke`) |
| `select_parent` and `find_elite` return references into `population`. `population = next;` makes them dangle | Copy the elite into `next` before the assignment. Use the parent references only in `make_child_tour` |
| Elite copy after the children are made | Add the elite first. Then `next.size() < population.size()` also works for population size 1 |
| `individual.get_tour()` into `apply_two_opt` | It copies the tour, and that is correct here: the old individual stays valid until the assignment |
| Stagnation check with `<=` | Use `<`. An equal length is not an improvement |
| `history.size()` compared with an `int` | Use `std::cmp_greater_equal`, or convert one time |
| `return std::move(result);` | Use `return result;` (Core Guidelines F.48) |

## Tests

The prototype passed these tests. Do the same tests on your version.

| Test | Expected |
| --- | --- |
| n = 1, 2, 3, 4, 5, 8 nodes, stagnation limit 20 | Stops by stagnation, 21 records, no exception |
| 30 nodes at the same point | Elite length 0 |
| Same seed two times | Same elite tour and same number of generations |
| Each generation | Elite length never increases (elitism) |
| End of run | `elite.get_length() == history.back().elite_length` |
| Maximum generation count 0 | 1 record, stop reason `maximum_generation_count` |
| Maximum generation count 5 | 6 records |
| Optimal length larger than all tours | 1 record, stop reason `optimal_length` |
| Population size 1, stagnation limit 3 | 4 records |
| Population size 0, tournament size 0, mutation rate 2, generation count −1, stagnation limit 0 | `std::invalid_argument` |
| `berlin52.tsp 1` | Length 7542 |
| `kroA200.tsp 42` two times | Same result two times |
| Missing file, `att48.tsp`, seed `x`, no arguments | `error: ...` with the path where applicable, exit code 1 |

## Next Steps

After this plan:

1. Threads (as in 1.0.0). Give each child its own generator, seeded from the main generator, so that a seed gives the same run for each thread count. This changes the results of a seed, so do it before you record results. The current interfaces permit this: each operator takes the generator as a parameter, and the threads only read the population, the distance matrix, and the neighbor lists (Beautiful C++, 2.5 (CP.3), p. 97).
2. Partial work queue for 2-opt (Merz 4.3, p. 326): start only at nodes of edges that are not in both parents. It was 1.5 to 2 times faster in the prototype.
3. Test duplicate removal again with more runs.

## Done When

* [ ] The program compiles with no warnings.
* [ ] All tests pass.
* [ ] `CLAUDE.md` shows the new modules, and "Build and Test" has the build command.
* [ ] `CHANGELOG.md` has an entry (use the `update-changelog` skill).
