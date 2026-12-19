// NOTE: global module fragment, because assert is macro and import std does not export macros
module;

#include <cassert>

export module distance;

import std;
import instance;

// NOTE: precondition (not checked): rounded distance fits in int, larger values undefined behavior in static_cast stated only,
//       because instance module must reject such coordinates when it loads file
int compute_distance(Node const& node1, Node const& node2) noexcept {
    double const x_difference{node1.x_coordinate - node2.x_coordinate};
    double const y_difference{node1.y_coordinate - node2.y_coordinate};
    double const distance{std::sqrt(x_difference * x_difference + y_difference * y_difference)};

    // NOTE: TSPLIB95 nint(x) is (int)(x + 0.5)
    return static_cast<int>(distance + 0.5);
}

export class DistanceMatrix {
public:
    // NOTE: node index is TSPLIB node number - 1
    explicit DistanceMatrix(std::span<Node const> node_vector_)
        // NOTE: parentheses set size, braces would make list with one element
        : dimension{node_vector_.size()}
        , distance_matrix(dimension * dimension) {
        for (std::size_t node1{0}; node1 < dimension; ++node1) {
            for (std::size_t node2{node1 + 1}; node2 < dimension; ++node2) {
                int const distance{compute_distance(node_vector_[node1], node_vector_[node2])};
                distance_matrix[node1 * dimension + node2] = distance;
                distance_matrix[node2 * dimension + node1] = distance;
            }
        }
    }

    // NOTE: precondition: each index is from 0 to get_dimension() - 1 assert,
    //       because this is hot path and NDEBUG removes check from release builds
    int operator()(int node1, int node2) const noexcept {
        // NOTE: check each index, because incorrect column can stay inside vector and read different cell
        assert(node1 >= 0 && static_cast<std::size_t>(node1) < dimension);
        assert(node2 >= 0 && static_cast<std::size_t>(node2) < dimension);

        // NOTE: convert before multiplication, an int product can overflow
        return distance_matrix[static_cast<std::size_t>(node1) * dimension + static_cast<std::size_t>(node2)];
    }

    std::size_t get_dimension() const noexcept {
        return dimension;
    }

private:
    std::size_t dimension;
    std::vector<int> distance_matrix;
};

// NOTE: precondition: tour is not empty and has each index from 0 to get_dimension() - 1 one time only empty tour is checked here,
//       because check for repeated nodes needs pass over tour and more memory
export long long compute_tour_length(std::span<int const> tour, DistanceMatrix const& distance_matrix) noexcept {
    // NOTE: tour.back() and tour.front() on empty span are undefined behavior
    assert(!tour.empty());

    // NOTE: closing edge from last node back to first node
    long long const closing_edge_length{distance_matrix(tour.back(), tour.front())};

    // NOTE: adds each pair (tour[i], tour[i + 1]); lambda captures by reference so matrix is not copied
    return std::transform_reduce(
        tour.begin(), tour.end() - 1,
        tour.begin() + 1,
        closing_edge_length,
        std::plus<>{},
        [&distance_matrix](int node1, int node2) {
            return distance_matrix(node1, node2);
        }
    );
}
