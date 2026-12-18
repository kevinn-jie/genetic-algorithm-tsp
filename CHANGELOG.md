# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- The `instance` module. Its `read_instance_file` function reads the nodes of a TSPLIB `.tsp` file.
- `read_instance_file` uses the file name as the instance name, because the `NAME` keyword is not always correct.
- `read_instance_file` accepts only the `EUC_2D` edge weight type.
- `read_instance_file` rejects a file that has a `FIXED_EDGES_SECTION`.
- `read_instance_file` rejects a file with a missing or incorrect `DIMENSION`, or a missing `EDGE_WEIGHT_TYPE` or `NODE_COORD_SECTION`.
- `read_instance_file` rejects a file if the node IDs are not in sequence from 1.
- `read_instance_file` rejects a file if the node count is not equal to `DIMENSION`.
- The `distance` module. Its `DistanceMatrix` class calculates the distance between each pair of nodes one time.
- `DistanceMatrix` rounds each distance to the nearest integer, as the TSPLIB `nint` function does.
- `compute_tour_length` gives the length of a closed tour, including the edge from the last node to the first node.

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
