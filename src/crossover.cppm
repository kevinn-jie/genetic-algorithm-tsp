export module crossover;

import std;
import population;

namespace tsp
{

std::vector<int> make_child(std::span<int const> segment_parent, std::span<int const> order_parent, std::size_t first, std::size_t last)
{
    std::size_t const dimension{segment_parent.size()};

    // NOTE: Parentheses set size; braces make list with one element
    std::vector<int> child(dimension);
    std::vector<bool> in_segment(dimension);

    for (std::size_t position{first}; position <= last; ++position)
    {
        int const node{segment_parent[position]};
        child[position] = node;
        in_segment[static_cast<std::size_t>(node)] = true;
    }

    std::size_t const start{(last + 1) % dimension};
    std::size_t child_position{start};

    for (std::size_t offset{0}; offset < dimension; ++offset)
    {
        int const node{order_parent[(start + offset) % dimension]};

        if (!in_segment[static_cast<std::size_t>(node)])
        {
            child[child_position] = node;
            child_position = (child_position + 1) % dimension;
        }
    }

    return child;
}

// NOTE: Parents must have same number of nodes
export [[nodiscard]] std::vector<int> apply_order_crossover(Individual const& segment_parent, Individual const& order_parent, std::mt19937& generator)
{
    std::span<int const> const segment_tour{segment_parent.get_tour()};
    std::span<int const> const order_tour{order_parent.get_tour()};

    if (segment_tour.size() != order_tour.size())
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"parents must have same number of nodes"};
    }

    // NOTE: Tour is empty only after move from Individual
    if (segment_tour.empty())
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"parents are empty"};
    }

    std::uniform_int_distribution<std::size_t> position_distribution{0, segment_tour.size() - 1};
    std::size_t const position1{position_distribution(generator)};
    std::size_t const position2{position_distribution(generator)};

    auto const [first, last]{std::minmax(position1, position2)};
    return make_child(segment_tour, order_tour, first, last);
}

}
