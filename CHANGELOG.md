# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- The `instance` module, which loads and validates TSPLIB `EUC_2D` files.
- The `distance` module, which gives a precomputed distance matrix and the length of a tour.
- The `neighbors` module, which gives the nearest nodes of each node.
- The `population` module, which makes a random initial population.
- The `two_opt` module, which makes a tour shorter with 2-opt local search.
- The `selection` module, which selects parents with a tournament and finds the elite individual.
- The `crossover` module, which makes a child tour from two parents with order crossover (OX).
- The `mutation` module, which exchanges two random nodes of a tour with a given probability (swap mutation).
- The `optimal_length` module, which reads the known optimal tour length of an instance.

### Changed

- The file of known optimal tour lengths is now `res/optimal_tour_lengths.txt`, not `res/optimal_values.txt`.
- The TSPLIB 95 archive is now `res/tsplib95_problems.tar.gz`, not `res/tsplib95/all_problems.tar.gz`.

### Removed

- The 1.0.0 genetic algorithm. A new C++20 version will replace it.
- Batch runs and run files.
- The Python tools, the plots, and `requirements.txt`.
- The optimal tours and the unpacked instance files.

## [1.0.0] - 2026-11-18

### Added

- A hybrid genetic algorithm (memetic algorithm) in C++ that solves TSPLIB `EUC_2D` instances.
- A TSPLIB instance loader and a precomputed distance matrix.
- A random initial population of 200 tours.
- These operators in each generation: elitism, tournament selection, order crossover (OX), swap mutation, and 2-opt local search.
- 2-opt local search with neighbor lists and don't-look bits. Each pass does approximately n × k checks, not n² / 2.
- Three stop conditions: 10,000 generations, 200 generations with no improvement, or the known optimal tour length.
- Multi-threaded offspring creation. Each offspring has its own random generator, so a seed gives the same run for each thread count.
- Batch runs for many instances, with one run file for each run.
- Python tools that sort the `EUC_2D` instances and load the run files.
- Python plots of percent error and compute time against dimension, generation, and time, with least-squares fits.
- Python plots of the convergence of one run, and of the nodes, the elite tour, and the optimal tour of one instance.
- The TSPLIB 95 instances, their optimal tours, and their known optimal tour lengths.
- A README with the rationale, features, build steps, usage, plots, and references.
- The MIT license.
