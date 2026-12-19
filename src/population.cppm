// NOTE: `import std` does not export macros, so `assert` needs header
module;

#include <cassert>

export module population;

import std;
import distance;

export inline constexpr int default_population_size{200};

export class Individual
{
public:
    explicit Individual(std::vector<int> tour_, DistanceMatrix const& distance_matrix)
    : tour{std::move(tour_)}

    // NOTE: Use tour, not tour_, because tour_ is empty after move
    , length{compute_tour_length(tour, distance_matrix)}
    {
    }

    std::vector<int> const& get_tour() const noexcept
    {
        return tour;
    }

    long long get_length() const noexcept
    {
        return length;
    }

private:

    // NOTE: Members initialize in declaration order, and length uses tour
    std::vector<int> tour;
    long long length;
};

// NOTE: Pass generator by reference because copy repeats same random numbers
Individual make_random_individual(DistanceMatrix const& distance_matrix, std::mt19937& generator)
{
    // NOTE: Parentheses set size; braces make list with one element
    std::vector<int> tour(distance_matrix.get_dimension());

    // NOTE: std::ranges::iota is C++23
    std::iota(tour.begin(), tour.end(), 0);
    std::ranges::shuffle(tour, generator);

    return Individual{std::move(tour), distance_matrix};
}
