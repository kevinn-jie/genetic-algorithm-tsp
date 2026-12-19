// NOTE: `import std` does not export macros, so `assert` needs this header.
module;

#include <cassert>

export module neighbors;

import std;
import distance;

// NOTE: With 10 neighbors, lists had all optimal tour edges for 10 of 11 measured instances; compare with 16 when 2-opt works
export inline constexpr int default_neighbor_count{10};

// NOTE: Caller owns candidate_vector, so each call can use same memory again
void find_nearest_candidates(
    DistanceMatrix const& distance_matrix,
    int node,
    int neighbor_count,
    std::vector<std::pair<int, int>>& candidate_vector
) {
    candidate_vector.clear();

    int const node_count{static_cast<int>(distance_matrix.get_dimension())};
    for (int candidate{0}; candidate < node_count; ++candidate) {
        if (candidate != node) {
            candidate_vector.emplace_back(distance_matrix(node, candidate), candidate);
        }
    }

    // NOTE: Pair compares distance, then node, so equal distances always give same order
    std::ranges::partial_sort(candidate_vector, candidate_vector.begin() + neighbor_count);
}

export class NeighborLists {
public:
    // NOTE: Matrix must not be empty, and requested_count must be more than 0
    explicit NeighborLists(DistanceMatrix const& distance_matrix, int requested_count = default_neighbor_count)
        : dimension{distance_matrix.get_dimension()}
        // NOTE: Node has only dimension - 1 other nodes
        , neighbor_count{std::min(requested_count, static_cast<int>(dimension) - 1)} {
        assert(dimension > 0);
        assert(requested_count > 0);

        // NOTE: Reserve after asserts because incorrect count gives incorrect size
        neighbor_vector.reserve(dimension * static_cast<std::size_t>(neighbor_count));

        std::vector<std::pair<int, int>> candidate_vector;
        candidate_vector.reserve(dimension - 1);

        int const node_count{static_cast<int>(dimension)};
        for (int node{0}; node < node_count; ++node) {
            find_nearest_candidates(distance_matrix, node, neighbor_count, candidate_vector);

            for (int const neighbor : candidate_vector | std::views::take(neighbor_count) | std::views::values) {
                neighbor_vector.push_back(neighbor);
            }
        }
    }

private:
    // NOTE: Keep dimension first because neighbor_count uses it and members initialize in this order
    std::size_t dimension;
    int neighbor_count;

    // NOTE: Invariant: list of node starts at node * neighbor_count and has neighbor_count other nodes
    // NOTE: Each list sorted by distance because 2-opt stops at first candidate that is too far
    std::vector<int> neighbor_vector;
};
