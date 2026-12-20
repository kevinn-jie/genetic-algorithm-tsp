export module neighbors;

import std;
import distance;

export inline constexpr int default_neighbor_count{10};

// TODO: add a NOTE that the out-parameter candidate_vector breaks A Tour of C++ 3.5 [11] on purpose (the vector keeps its capacity, so the constructor allocates one time, not n times)
//       See: A Tour of C++, 3.5 [11], p. 42
// TODO: replace std::pair<int, int> with a named struct, for example Candidate with distance and node and a defaulted operator<=> (now the reader must know that first is the distance, and that the order in the pair sets the sort order)
//       See: A Tour of C++, 15.5 [19], p. 212
void find_nearest_candidates(DistanceMatrix const& distance_matrix, int node, int neighbor_count, std::vector<std::pair<int, int>>& candidate_vector)
{
    candidate_vector.clear();
    int const node_count{static_cast<int>(distance_matrix.get_dimension())};

    for (int candidate{0}; candidate < node_count; ++candidate)
    {
        if (candidate != node)
        {
            candidate_vector.emplace_back(distance_matrix(node, candidate), candidate);
        }
    }

    std::ranges::partial_sort(candidate_vector, candidate_vector.begin() + neighbor_count);
}

export class NeighborLists
{
public:

    // TODO: replace the push_back loop with std::ranges::copy into std::back_inserter(neighbor_vector) (a standard algorithm states the intent)
    //       See: A Tour of C++, 13.7 [7] and [11], p. 184
    // NOTE: requested_count must be more than 0
    explicit NeighborLists(DistanceMatrix const& distance_matrix, int requested_count = default_neighbor_count)
    : dimension{distance_matrix.get_dimension()}
    , neighbor_count{std::min(requested_count, static_cast<int>(dimension) - 1)}
    {
        if (requested_count <= 0)
        {
            // TODO: main adds "error: "
            throw std::invalid_argument{"neighbor count must be more than 0"};
        }

        neighbor_vector.reserve(dimension * static_cast<std::size_t>(neighbor_count));
        std::vector<std::pair<int, int>> candidate_vector;
        candidate_vector.reserve(dimension - 1);
        int const node_count{static_cast<int>(dimension)};

        for (int node{0}; node < node_count; ++node)
        {
            find_nearest_candidates(distance_matrix, node, neighbor_count, candidate_vector);

            for (int const neighbor : candidate_vector | std::views::take(neighbor_count) | std::views::values)
            {
                neighbor_vector.push_back(neighbor);
            }
        }
    }

    // NOTE: Member functions in named module not inline by default; this is hot path
    inline std::span<int const> operator[](int node) const
    {
        if (node < 0 || static_cast<std::size_t>(node) >= dimension)
        {
            // TODO: main adds "error: "
            throw std::out_of_range{"node is not in neighbor lists"};
        }

        // NOTE: Convert before multiplication because int product can overflow
        std::size_t const list_size{static_cast<std::size_t>(neighbor_count)};
        return std::span{neighbor_vector}.subspan(static_cast<std::size_t>(node) * list_size, list_size);
    }

    int get_neighbor_count() const noexcept
    {
        return neighbor_count;
    }

private:
    std::size_t dimension;
    int neighbor_count;
    std::vector<int> neighbor_vector;
};
