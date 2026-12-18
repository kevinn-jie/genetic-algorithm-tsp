export module distance;

import std;
import instance;

// TODO: add a global module fragment with #include <cassert> before export module (import std does not export macros)
//       See: P2465R3, Standard Library Modules std and std.compat; A Tour of C++, 4.5.1, p. 49

// TODO: state the precondition that the rounded distance fits in int (a larger value is undefined behavior in static_cast)
//       See: A Tour of C++, 4.3, p. 45; C++ Core Guidelines, I.5; cppreference, Implicit conversions
int compute_distance(Node const& node1, Node const& node2) noexcept {
    double const dx{node1.x_coord - node2.x_coord};
    double const dy{node1.y_coord - node2.y_coord};
    double const distance{std::sqrt(dx * dx + dy * dy)};

    // NOTE: TSPLIB95 nint(x) is (int)(x + 0.5)
    return static_cast<int>(distance + 0.5);
}

export class DistanceMatrix {
public:
    // NOTE: node index is TSPLIB node ID - 1
    explicit DistanceMatrix(std::span<Node const> nodes_)
        // NOTE: parentheses set the size, braces would make a list with one element
        : dimension{nodes_.size()}
        , distances(dimension * dimension) {
        for (std::size_t node1{0}; node1 < dimension; ++node1) {
            for (std::size_t node2{node1 + 1}; node2 < dimension; ++node2) {
                int const distance{compute_distance(nodes_[node1], nodes_[node2])};
                distances[node1 * dimension + node2] = distance;
                distances[node2 * dimension + node1] = distance;
            }
        }
    }

    // TODO: check the index precondition with assert() (checked in debug builds only, so the hot path keeps its speed)
    //       See: A Tour of C++, 4.5.1, p. 49, and 4.6 [15], p. 51; C++ Core Guidelines, I.5
    // NOTE: precondition (not checked, hot path): each index is from 0 to get_dimension() - 1
    int operator()(int node1, int node2) const noexcept {
        // NOTE: convert before the multiplication, an int product can overflow
        return distances[static_cast<std::size_t>(node1) * dimension + static_cast<std::size_t>(node2)];
    }

    std::size_t get_dimension() const noexcept {
        return dimension;
    }

private:
    std::size_t dimension;
    std::vector<int> distances;
};

// TODO: check that the tour is not empty with assert() (tour.back() on an empty span is undefined behavior)
//       See: A Tour of C++, 4.5.1, p. 49, and 4.6 [15], p. 51; C++ Core Guidelines, I.5
// NOTE: precondition (not checked): the tour is not empty and has each index from 0 to get_dimension() - 1 one time
export long long compute_tour_length(std::span<int const> tour, DistanceMatrix const& distances) noexcept {
    // NOTE: the closing edge from the last node back to the first node
    long long const closing_edge{distances(tour.back(), tour.front())};

    // NOTE: adds each pair (tour[i], tour[i + 1]); the lambda captures by reference so the matrix is not copied
    return std::transform_reduce(
        tour.begin(), tour.end() - 1,
        tour.begin() + 1,
        closing_edge,
        std::plus<>{},
        [&distances](int node1, int node2) {
            return distances(node1, node2);
        }
    );
}
