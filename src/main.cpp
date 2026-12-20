import std;
import instance;
import distance;
import neighbors;
import optimal_length;
import genetic_algorithm;

namespace
{

// NOTE: Path is relative to working directory, so run program from repository root
constexpr std::string_view optimal_length_file{"res/optimal_tour_lengths.txt"};

constexpr std::string_view usage{"usage: genetic_algorithm_tsp <instance.tsp> [seed]"};

// NOTE: Seed type is type of std::mt19937 values, not general unsigned number
std::mt19937::result_type read_seed(std::string_view text)
{
    std::mt19937::result_type seed{};
    auto const* const last_character_index{text.data() + text.size()};
    auto const [end_index, error_code]{std::from_chars(text.data(), last_character_index, seed)};

    if (error_code != std::errc{} || end_index != last_character_index)
    {
        throw std::invalid_argument{"invalid seed " + std::string{text}};
    }

    return seed;
}

std::string_view get_name(tsp::StopReason stop_reason)
{
    switch (stop_reason)
    {
        case tsp::StopReason::optimal_length:
            return "optimal length";
        case tsp::StopReason::stagnation:
            return "stagnation";
        case tsp::StopReason::maximum_generation_count:
            return "maximum generation count";
    }

    // NOTE: Only value that is not enumerator can get here
    return "unknown";
}

void print_result(tsp::InstanceFile const& instance_file, std::mt19937::result_type seed, std::optional<long long> optimal_length, tsp::AlgorithmResult const& result)
{
    long long const length{result.elite.get_length()};
    std::cout << std::format("instance: {}\nseed: {}\nlength: {}\n", instance_file.name, seed, length);
    std::cout << std::format("generations: {}\nstop reason: {}\n", result.history.size() - 1, get_name(result.stop_reason));

    if (!optimal_length)
    {
        std::cout << "optimal length: unknown\n";
        return;
    }

    double const percent_error{100.0 * static_cast<double>(length - *optimal_length) / static_cast<double>(*optimal_length)};
    std::cout << std::format("optimal length: {}\npercent error: {:.3f}%\n", *optimal_length, percent_error);
}

void run(std::span<char* const> arguments)
{
    if (arguments.size() < 2 || arguments.size() > 3)
    {
        throw std::invalid_argument{std::string{usage}};
    }

    // NOTE: Read seed before file, so wrong arguments fail fast
    std::mt19937::result_type const seed{arguments.size() == 3 ? read_seed(arguments[2]) : std::random_device{}()};
    tsp::InstanceFile const instance_file{tsp::read_instance_file(arguments[1])};

    tsp::AlgorithmSettings settings;
    settings.optimal_length = tsp::find_optimal_length(optimal_length_file, instance_file.name);

    tsp::DistanceMatrix const distance_matrix{instance_file.node_vector};
    tsp::NeighborLists const neighbor_lists{distance_matrix};
    std::mt19937 generator{seed};
    tsp::AlgorithmResult const result{tsp::run_genetic_algorithm(distance_matrix, neighbor_lists, settings, generator)};
    print_result(instance_file, seed, settings.optimal_length, result);
}

}

int main(int argument_count, char* argument_values[])
{
    // NOTE: Only place that catches, so each module throws and main reports
    try
    {
        run(std::span{argument_values, static_cast<std::size_t>(argument_count)});
        return 0;
    }

    catch (std::exception const& error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
