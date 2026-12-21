# Genetic Algorithm Traveling Salesman Problem (TSP)

Genetic algorithm for traveling salesman problems.

## Table of Contents

1. [Algorithm](#algorithm)
2. [Requirements](#requirements)
3. [Build](#build)
4. [Usage](#usage)
5. [References](#references)
6. [Project Status](#project-status)
7. [Possible Improvements](#possible-improvements)
8. [Identified Problems](#identified-problems)



<br>



## Algorithm

1. Loads instance
2. Precomputes distance matrix and neighbor lists (10 nearest nodes for each node)
3. Makes random population of 200 tours, then applys 2-opt to each tour
4. Run each generation:
    * Elitism: copy best tour into next population
    * Tournament selection (size 3) of two parents
    * Order crossover (OX)
    * Swap mutation (rate 0.1)
    * 2-opt local search with neighbor lists and don't-look bits
5. Stop at first true condition, checked before each generation:

    | Order | Condition | Default |
    | --- | --- | --- |
    | 1 | Elite length is known optimal length | From `res/optimal_tour_lengths.txt` |
    | 2 | Generations with no improvement of elite | 200 |
    | 3 | Generations in total | 10,000 |

6. Return elite tour, history of each generation (elite length and mean length), and stop reason

The children replace the full population, and only the elite stays (generational replacement with elitism).



<br>



## Requirements

* C++20 compiler with support for named modules and the `std` module
    * Project uses GCC 16.2 (MSYS2 UCRT64) on Windows
* PowerShell (or Git Bash, see [Build](#build))



<br>



## Build

1. Unpack instances into `res/`; this makes `res/tsp/`, `res/atsp/`, and other folders:

    ```powershell
    tar -xzf res/tsplib95_problems.tar.gz -C res
    ```

2. From repository root, in PowerShell, compile all files; file order is dependency order:

    ```powershell
    g++ -std=c++20 -fmodules --compile-std-module -O2 -Wall -Wextra -Wpedantic src/instance.cppm src/distance.cppm src neighbors.cppm src/population.cppm src/two_opt.cppm src/selection.cppm src/crossover.cppm src/mutation.cppm src/optimal_length.cppm src/genetic_algorithm.cppm src/main.cpp -o build/genetic_algorithm_tsp.exe
    ```

Notes:

* In Git Bash, add `-static`
    * Without it, Git Bash can find wrong `libstdc++-6.dll`, and program stops with exit code 127 and no message
* Use `--compile-std-module` only in command that compiles all modules
    * If a different command compiles `std` again, modules fail with "CRC mismatch"



<br>



## Usage

```text
genetic_algorithm_tsp <instance.tsp> [seed]
```

Run from the repository root, because the program reads `res/optimal_tour_lengths.txt` from the working directory. With no seed, the program uses `std::random_device`. The program always prints the seed, so you can do the same run again.

```powershell
build/genetic_algorithm_tsp.exe res/tsp/berlin52.tsp 1
```

```text
instance: berlin52
seed: 1
length: 7542
generations: 0
stop reason: optimal length
optimal length: 7542
percent error: 0.000%
```

* If instance has no known optimal length, program prints `optimal length: unknown`
* If error occurs, program prints `error: ...` and returns exit code 1



<br>



## References

* *Genetic Algorithms for the Travelling Salesman Problem: A Review of Representations and Operators*, Larrañaga et al.
* *An Effective Implementation of the Lin-Kernighan Traveling Salesman Heuristic*, Helsgaun.
* [*Memetic Algorithms for the Traveling Salesman Problem*](https://content.wolfram.com/sites/13/2018/02/13-4-1.pdf), Merz and Freisleben, 2001.
* *Adaptation in Natural and Artificial Systems*, Holland.
* *Genetic Algorithms in Search, Optimization, and Machine Learning*, Goldberg.
* *A Tour of C++ (3rd Edition)*, Stroustrup.
* *Beautiful C++*, Davidson and Gregory.
* *C++ Software Design*, Iglberger.



<br>



## Project Status

Completed, but still open.



<br>



## Possible Improvements

* Giving more control to the user
    * Optimality file becomes an option
    * Adjustable parameters
* Output log file
* Terminal log display
* Show run time
* Add time limits as stopping conditions
* Parallel creation of children
* Partial 2-opt work queue (2-opt starts only at changed nodes)
* Duplicate removal in the population



<br>



## Identified Problems

* Only `EUC_2D`
* Full distance matrix uses a lot of memory
* Every distance lookup checks bounds
* No test files
* No build system
