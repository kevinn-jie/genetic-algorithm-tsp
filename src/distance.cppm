export module distance;

import std;
import instance;

int compute_distance(Node const& node1, Node const& node2) noexcept
{
    double const x_difference{node1.x_coordinate - node2.x_coordinate};
    double const y_difference{node1.y_coordinate - node2.y_coordinate};
    double const distance{std::sqrt(x_difference * x_difference + y_difference * y_difference)};

    // NOTE: TSPLIB95 defines nint(x) as (int)(x + 0.5)
    return static_cast<int>(distance + 0.5);
}

// TODO: rename the member distance_matrix to, for example, distances (in the other modules, distance_matrix is a DistanceMatrix object; here it is the vector in that object)
//       See: A Tour of C++, 1.10 [24], p. 19
export class DistanceMatrix
{
public:
    explicit DistanceMatrix(std::span<Node const> node_vector_)
    : dimension{node_vector_.size()}

    // NOTE: Parentheses set size; braces make list with one element
    , distance_matrix(dimension * dimension)
    {
        if (dimension == 0)
        {
            // TODO: main adds "error: "
            throw std::invalid_argument{"distance matrix is empty"};
        }

        for (std::size_t node1{0}; node1 < dimension; ++node1)
        {
            for (std::size_t node2{node1 + 1}; node2 < dimension; ++node2)
            {
                int const distance{compute_distance(node_vector_[node1], node_vector_[node2])};
                distance_matrix[node1 * dimension + node2] = distance;
                distance_matrix[node2 * dimension + node1] = distance;
            }
        }
    }

    // NOTE: Member functions in named module not inline by default, and this is hot path
    inline int operator()(int node1, int node2) const
    {
        if (node1 < 0 || static_cast<std::size_t>(node1) >= dimension || node2 < 0 || static_cast<std::size_t>(node2) >= dimension)
        {
            // TODO: main adds "error: "
            throw std::out_of_range{"node is not in distance matrix"};
        }

        // NOTE: Convert before multiplication because int product can overflow
        return distance_matrix[static_cast<std::size_t>(node1) * dimension + static_cast<std::size_t>(node2)];
    }

    std::size_t get_dimension() const noexcept
    {
        return dimension;
    }

private:
    std::size_t dimension;
    std::vector<int> distance_matrix;
};

export long long compute_tour_length(std::span<int const> tour, DistanceMatrix const& distance_matrix)
{
    // NOTE: back() and front() of empty span are undefined behavior
    if (tour.empty())
    {
        // TODO: main adds "error: "
        throw std::invalid_argument{"tour is empty"};
    }

    long long const closing_edge_length{distance_matrix(tour.back(), tour.front())};

    // NOTE: Capture by reference prevents copy of matrix
    // NOTE: std::transform_reduce can add any two results, so int results can overflow
    return std::transform_reduce(
        tour.begin(), tour.end() - 1,
        tour.begin() + 1,
        closing_edge_length,
        std::plus<>{},
        [&distance_matrix](int node1, int node2) -> long long
        {
            return distance_matrix(node1, node2);
        }
    );
}
