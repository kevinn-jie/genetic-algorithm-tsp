export module genetic_algorithm;

import std;
import distance;
import neighbors;
import population;
import two_opt;
import selection;
import crossover;
import mutation;

namespace tsp
{

export inline constexpr int default_maximum_generation_count{10'000};
export inline constexpr int default_stagnation_limit{200};

// NOTE: Members are independent, so this is struct, not class
export struct AlgorithmSettings
{
    int population_size{default_population_size};
    int tournament_size{default_tournament_size};
    double mutation_rate{default_mutation_rate};
    int maximum_generation_count{default_maximum_generation_count};
    int stagnation_limit{default_stagnation_limit};

    // NOTE: Not all instances have known optimal length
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
    long long elite_length{};

    // NOTE: Shows convergence, because mean comes near elite when population loses diversity
    double mean_length{};
};

// NOTE: history[0] is initial population, so history.size() - 1 is generation count
// NOTE: No default initializers, because Individual has no default constructor
export struct AlgorithmResult
{
    Individual elite;
    std::vector<GenerationRecord> history;
    StopReason stop_reason;
};

void validate_settings(AlgorithmSettings const& settings)
{
    if (settings.maximum_generation_count < 0)
    {
        throw std::invalid_argument{"maximum generation count must not be negative"};
    }

    if (settings.stagnation_limit <= 0)
    {
        throw std::invalid_argument{"stagnation limit must be more than 0"};
    }
}

Individual make_improved_individual(std::vector<int> tour, DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists)
{
    return Individual{apply_two_opt(std::move(tour), distance_matrix, neighbor_lists), distance_matrix};
}

// NOTE: Parent references are valid only in this function, because next population replaces population
std::vector<int> make_child_tour(std::span<Individual const> population, AlgorithmSettings const& settings, std::mt19937& generator)
{
    Individual const& segment_parent{select_parent(population, generator, settings.tournament_size)};
    Individual const& order_parent{select_parent(population, generator, settings.tournament_size)};
    std::vector<int> child_tour{apply_order_crossover(segment_parent, order_parent, generator)};
    return apply_swap_mutation(std::move(child_tour), generator, settings.mutation_rate);
}

// NOTE: Elite is first, so population of one individual has no children
std::vector<Individual> make_next_population(std::span<Individual const> population, DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists, AlgorithmSettings const& settings, std::mt19937& generator)
{
    std::vector<Individual> next_population;
    next_population.reserve(population.size());
    next_population.push_back(find_elite(population));

    std::ranges::generate_n(std::back_inserter(next_population), std::ssize(population) - 1, [&]
    {
        return make_improved_individual(make_child_tour(population, settings, generator), distance_matrix, neighbor_lists);
    });

    return next_population;
}

GenerationRecord make_record(std::span<Individual const> population)
{
    // NOTE: std::transform_reduce does not use std::invoke, so it needs lambda, not &Individual::get_length
    long long const total_length{std::transform_reduce(
        population.begin(), population.end(),
        0LL,
        std::plus<>{},
        [](Individual const& individual)
        {
            return individual.get_length();
        }
    )};

    return GenerationRecord{find_elite(population).get_length(), static_cast<double>(total_length) / static_cast<double>(population.size())};
}

std::optional<StopReason> find_stop_reason(std::span<GenerationRecord const> history, int stagnation_count, AlgorithmSettings const& settings)
{
    if (settings.optimal_length && history.back().elite_length <= *settings.optimal_length)
    {
        return StopReason::optimal_length;
    }

    if (stagnation_count >= settings.stagnation_limit)
    {
        return StopReason::stagnation;
    }

    // NOTE: First record is initial population, not generation
    if (std::cmp_greater_equal(history.size() - 1, settings.maximum_generation_count))
    {
        return StopReason::maximum_generation_count;
    }

    return std::nullopt;
}

// NOTE: neighbor_lists must come from same distance_matrix
export [[nodiscard]] AlgorithmResult run_genetic_algorithm(DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists, AlgorithmSettings const& settings, std::mt19937& generator)
{
    validate_settings(settings);
    std::vector<Individual> population{make_population(distance_matrix, generator, settings.population_size)};

    // NOTE: get_tour() gives copy, so individual stays valid until assignment
    for (Individual& individual : population)
    {
        individual = make_improved_individual(individual.get_tour(), distance_matrix, neighbor_lists);
    }

    std::vector<GenerationRecord> history{make_record(population)};
    int stagnation_count{0};
    std::optional<StopReason> stop_reason{find_stop_reason(history, stagnation_count, settings)};

    while (!stop_reason)
    {
        population = make_next_population(population, distance_matrix, neighbor_lists, settings, generator);
        GenerationRecord const record{make_record(population)};

        // NOTE: Equal length is not improvement
        stagnation_count = record.elite_length < history.back().elite_length ? 0 : stagnation_count + 1;
        history.push_back(record);
        stop_reason = find_stop_reason(history, stagnation_count, settings);
    }

    // NOTE: Aggregate initialization does not move local automatically, so std::move is necessary
    return AlgorithmResult{find_elite(population), std::move(history), *stop_reason};
}

}
