export module population;

import std;
import distance;

export inline constexpr int default_population_size{200};

bool is_valid_tour(std::span<int const> tour, std::size_t dimension)
{
    if (tour.size() != dimension)
    {
        return false;
    }

    std::vector<bool> visited(dimension);

    for (int const node : tour)
    {
        if (node < 0 || static_cast<std::size_t>(node) >= dimension || visited[static_cast<std::size_t>(node)])
        {
            return false;
        }

        visited[static_cast<std::size_t>(node)] = true;
    }

    return true;
}

std::vector<int> validate_tour(std::vector<int> tour, std::size_t dimension)
{
    if (!is_valid_tour(tour, dimension))
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"tour must have each node one time"};
    }

    return tour;
}

// TODO(architecture): rename constructor parameters such as tour_ to a name that does not look like the member, for example initial_tour (the NOTE below shows that tour and tour_ are easy to confuse after the move)
//       Affects: two_opt.cppm (IndexedTour), distance.cppm (DistanceMatrix)
//       See: A Tour of C++, 1.10 [24], p. 19
export class Individual
{
public:
    explicit Individual(std::vector<int> tour_, DistanceMatrix const& distance_matrix)
    : tour{validate_tour(std::move(tour_), distance_matrix.get_dimension())}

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

// TODO: replace the push_back loop with std::ranges::generate_n into std::back_inserter(population) (a standard algorithm states the intent)
//       See: A Tour of C++, 13.7 [7] and [11], p. 184
// NOTE: population_size must be more than 0
export std::vector<Individual> make_population(DistanceMatrix const& distance_matrix, std::mt19937& generator, int population_size = default_population_size)
{
    if (population_size <= 0)
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"population size must be more than 0"};
    }

    std::vector<Individual> population;
    population.reserve(static_cast<std::size_t>(population_size));

    for (int count{0}; count < population_size; ++count)
    {
        population.push_back(make_random_individual(distance_matrix, generator));
    }

    return population;
}
