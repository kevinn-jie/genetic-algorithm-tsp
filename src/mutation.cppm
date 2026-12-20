export module mutation;

import std;

namespace tsp
{

export inline constexpr double default_mutation_rate{0.1};

// NOTE: tour must have at least two nodes, because size - 2 wraps around for one node
void swap_random_nodes(std::span<int> tour, std::mt19937& generator)
{
    std::uniform_int_distribution<std::size_t> position1_distribution{0, tour.size() - 1};
    std::uniform_int_distribution<std::size_t> position2_distribution{0, tour.size() - 2};
    std::size_t const position1{position1_distribution(generator)};
    std::size_t position2{position2_distribution(generator)};

    // NOTE: Shift skips position1, so positions are always different
    if (position2 >= position1)
    {
        ++position2;
    }

    std::swap(tour[position1], tour[position2]);
}

export [[nodiscard]] std::vector<int> apply_swap_mutation(std::vector<int> tour, std::mt19937& generator, double mutation_rate = default_mutation_rate)
{
    if (tour.empty())
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"tour is empty"};
    }

    // NOTE: Comparison with NaN is false, so this form also rejects NaN
    if (!(mutation_rate >= 0.0 && mutation_rate <= 1.0))
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"mutation rate must be from 0 to 1"};
    }

    // NOTE: One node has no swap
    if (tour.size() == 1)
    {
        return tour;
    }

    std::bernoulli_distribution mutation_distribution{mutation_rate};

    if (!mutation_distribution(generator))
    {
        return tour;
    }

    swap_random_nodes(tour, generator);
    return tour;
}

}
