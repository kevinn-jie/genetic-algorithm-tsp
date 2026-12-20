export module selection;

import std;
import population;

namespace tsp
{

export inline constexpr int default_tournament_size{3};

// NOTE: tournament_size must be more than 0
// NOTE: Returned reference is valid only while population exists and does not change
export [[nodiscard]] Individual const& select_parent(std::span<Individual const> population, std::mt19937& generator, int tournament_size = default_tournament_size)
{
    if (population.empty())
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"population is empty"};
    }

    if (tournament_size <= 0)
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"tournament size must be more than 0"};
    }

    std::uniform_int_distribution<std::size_t> index_distribution{0, population.size() - 1};
    std::size_t winner_index{index_distribution(generator)};

    // NOTE: First winner is first draw, so count starts at 1
    for (int count{1}; count < tournament_size; ++count)
    {
        std::size_t const candidate_index{index_distribution(generator)};

        if (population[candidate_index].get_length() < population[winner_index].get_length())
        {
            winner_index = candidate_index;
        }
    }

    return population[winner_index];
}

// NOTE: Returned reference is valid only while population exists and does not change
export [[nodiscard]] Individual const& find_elite(std::span<Individual const> population)
{
    if (population.empty())
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"population is empty"};
    }

    return *std::ranges::min_element(population, {}, &Individual::get_length);
}

}
