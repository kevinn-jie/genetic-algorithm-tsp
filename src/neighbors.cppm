// NOTE: global module fragment, because assert is macro and import std does not export macros
module;

#include <cassert>

export module neighbors;

import std;
import distance;

// NOTE: 10, because for 10 of 11 measured instances each optimal tour edge was in list of at least one of its nodes;
//       larger count makes each 2-opt pass slower, but compare with 16 after 2-opt works
export inline constexpr int default_neighbor_count{10};

// NOTE: not exported, because only NeighborLists uses it
// NOTE: puts (distance, node) pair of each other node in candidate_vector, then sorts only first neighbor_count pairs
// NOTE: caller owns candidate_vector, because clear() keeps its memory for next node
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

    // NOTE: pair compares distance, then node index, so equal distances always give same order
    std::ranges::partial_sort(candidate_vector, candidate_vector.begin() + neighbor_count);
}

export class NeighborLists {
public:
    // NOTE: preconditions: distance_matrix is not empty and requested_count is more than 0
    explicit NeighborLists(DistanceMatrix const& distance_matrix, int requested_count = default_neighbor_count)
        : dimension{distance_matrix.get_dimension()}
        // NOTE: node has only dimension - 1 other nodes, so larger count is reduced
        , neighbor_count{std::min(requested_count, static_cast<int>(dimension) - 1)} {
        assert(dimension > 0);
        assert(requested_count > 0);

        // NOTE: reserve here and not in initializer list, so asserts check values before they set size
        neighbor_vector.reserve(dimension * static_cast<std::size_t>(neighbor_count));

        std::vector<std::pair<int, int>> candidate_vector;
        candidate_vector.reserve(dimension - 1);

        int const node_count{static_cast<int>(dimension)};
        for (int node{0}; node < node_count; ++node) {
            find_nearest_candidates(distance_matrix, node, neighbor_count, candidate_vector);

            // NOTE: views::values gives second element of each pair, which is node index
            for (int const neighbor : candidate_vector | std::views::take(neighbor_count) | std::views::values) {
                neighbor_vector.push_back(neighbor);
            }
        }
    }

private:
    // NOTE: dimension is before neighbor_count, because members initialize in declaration order
    std::size_t dimension;
    int neighbor_count;

    // NOTE: invariant: size is dimension * neighbor_count, and list of node starts at node * neighbor_count
    // NOTE: invariant: each list is sorted by distance, then by node index, and does not contain its own node;
    //       2-opt stops at first candidate that is too far, so it misses moves if order changes
    std::vector<int> neighbor_vector;
};
