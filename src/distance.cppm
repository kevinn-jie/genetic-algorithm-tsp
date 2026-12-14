export module distance;

import std;
import instance;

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

    // NOTE: precondition (not checked, hot path): each index is from 0 to node_count() - 1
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
