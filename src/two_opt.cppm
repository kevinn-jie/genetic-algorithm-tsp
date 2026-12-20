export module two_opt;

import std;
import distance;
import neighbors;

namespace tsp
{

// NOTE: Marks node that has no position yet
constexpr int no_position{-1};

// NOTE: Invariant is position_vector[tour[position]] == position
class IndexedTour
{
public:
    explicit IndexedTour(std::vector<int> initial_tour, std::size_t dimension)
    : tour{std::move(initial_tour)}

    // NOTE: Parentheses set size; braces make list with two elements
    , position_vector(dimension, no_position)
    {
        if (tour.size() != dimension)
        {
            // TODO: main adds "error: "
            throw std::invalid_argument{"tour must have each node one time"};
        }

        int const node_count{static_cast<int>(dimension)};

        for (int position{0}; position < node_count; ++position)
        {
            int const node{get_node(position)};

            if (node < 0 || node >= node_count || get_position(node) != no_position)
            {
                // TODO: main adds "error: "
                throw std::invalid_argument{"tour must have each node one time"};
            }

            position_vector[static_cast<std::size_t>(node)] = position;
        }
    }

    // NOTE: Member functions in named module not inline by default; this is hot path
    inline int get_next(int node) const
    {
        return get_node(get_next_position(get_position(node)));
    }

    inline int get_previous(int node) const
    {
        return get_node(get_previous_position(get_position(node)));
    }

    // NOTE: Path goes forward from first_node to last_node, and can go around end of tour
    void reverse_path(int first_node, int last_node)
    {
        int const node_count{static_cast<int>(tour.size())};
        int first_position{get_position(first_node)};
        int last_position{get_position(last_node)};
        int path_node_count{last_position - first_position + 1};

        if (path_node_count <= 0)
        {
            path_node_count += node_count;
        }

        // NOTE: Reversal of other path gives same cycle, so reverse shorter path
        if (path_node_count > node_count - path_node_count)
        {
            int const other_first_position{get_next_position(last_position)};
            last_position = get_previous_position(first_position);
            first_position = other_first_position;
            path_node_count = node_count - path_node_count;
        }

        for (int swap_count{path_node_count / 2}; swap_count > 0; --swap_count)
        {
            swap_positions(first_position, last_position);
            first_position = get_next_position(first_position);
            last_position = get_previous_position(last_position);
        }
    }

    // NOTE: Moves tour out, so do not use object after this call
    std::vector<int> release_tour() && noexcept
    {
        return std::move(tour);
    }

private:
    inline int get_node(int position) const
    {
        return tour[static_cast<std::size_t>(position)];
    }

    inline int get_position(int node) const
    {
        return position_vector[static_cast<std::size_t>(node)];
    }

    inline int get_next_position(int position) const
    {
        return position + 1 == static_cast<int>(tour.size()) ? 0 : position + 1;
    }

    inline int get_previous_position(int position) const
    {
        return position == 0 ? static_cast<int>(tour.size()) - 1 : position - 1;
    }

    inline void swap_positions(int position1, int position2)
    {
        int const node1{get_node(position1)};
        int const node2{get_node(position2)};
        tour[static_cast<std::size_t>(position1)] = node2;
        tour[static_cast<std::size_t>(position2)] = node1;
        position_vector[static_cast<std::size_t>(node1)] = position2;
        position_vector[static_cast<std::size_t>(node2)] = position1;
    }

    std::vector<int> tour;
    std::vector<int> position_vector;
};

// NOTE: Node that is not in queue has its don't-look bit set
class WorkQueue
{
public:

    // NOTE: tour must have each node one time
    explicit WorkQueue(std::span<int const> tour)
    : node_queue(tour.begin(), tour.end())
    , is_queued(tour.size(), true)
    {
    }

    explicit WorkQueue(std::span<int const> start_nodes, std::size_t dimension)

    // NOTE: Parentheses set size; braces make list with two elements
    : is_queued(dimension, false)
    {
        for (int const node : start_nodes)
        {
            if (node < 0 || static_cast<std::size_t>(node) >= dimension)
            {
                // TODO: main adds "error: "
                throw std::invalid_argument{"start node is not in tour"};
            }

            push(node);
        }
    }

    bool is_empty() const noexcept
    {
        return node_queue.empty();
    }

    // NOTE: Queue must not be empty
    int pop()
    {
        int const node{node_queue.front()};
        node_queue.pop_front();
        is_queued[static_cast<std::size_t>(node)] = false;
        return node;
    }

    void push(int node)
    {
        if (is_queued[static_cast<std::size_t>(node)])
        {
            return;
        }

        node_queue.push_back(node);
        is_queued[static_cast<std::size_t>(node)] = true;
    }

private:
    std::deque<int> node_queue;
    std::vector<bool> is_queued;
};

enum class Direction
{
    next,
    previous
};

struct Move
{
    int node;
    int adjacent;
    int candidate;
    int candidate_adjacent;
    Direction direction;
};

int get_adjacent(IndexedTour const& tour, int node, Direction direction)
{
    return direction == Direction::next ? tour.get_next(node) : tour.get_previous(node);
}

std::optional<Move> find_improving_move(IndexedTour const& tour, int node, DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists)
{
    // NOTE: One direction finds only some of improving moves
    for (Direction const direction : {Direction::next, Direction::previous})
    {
        int const adjacent{get_adjacent(tour, node, direction)};
        int const removed_length{distance_matrix(node, adjacent)};

        for (int const candidate : neighbor_lists[node])
        {
            int const added_length{distance_matrix(node, candidate)};

            // NOTE: Neighbors are in ascending order, so later candidates also fail
            if (added_length >= removed_length)
            {
                break;
            }

            int const candidate_adjacent{get_adjacent(tour, candidate, direction)};
            int const total_removed_length{removed_length + distance_matrix(candidate, candidate_adjacent)};
            int const total_added_length{added_length + distance_matrix(adjacent, candidate_adjacent)};

            // NOTE: Move with equal lengths can repeat forever
            if (total_removed_length > total_added_length)
            {
                return Move{node, adjacent, candidate, candidate_adjacent, direction};
            }
        }
    }

    return std::nullopt;
}

void make_move(IndexedTour& tour, Move const& move)
{
    if (move.direction == Direction::next)
    {
        tour.reverse_path(move.adjacent, move.candidate);
    }

    else
    {
        tour.reverse_path(move.candidate, move.adjacent);
    }
}

std::vector<int> improve_tour(IndexedTour indexed_tour, WorkQueue work_queue, DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists)
{
    while (!work_queue.is_empty())
    {
        int const node{work_queue.pop()};
        std::optional<Move> const move{find_improving_move(indexed_tour, node, distance_matrix, neighbor_lists)};

        if (!move)
        {
            continue;
        }

        make_move(indexed_tour, *move);

        for (int const end_node : {move->node, move->adjacent, move->candidate, move->candidate_adjacent})
        {
            work_queue.push(end_node);
        }
    }

    return std::move(indexed_tour).release_tour();
}

// NOTE: neighbor_lists must come from same distance_matrix
// NOTE: Neighbor lists and don't-look bits omit some moves, so result is not always 2-optimal
export [[nodiscard]] std::vector<int> apply_two_opt(std::vector<int> tour, DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists)
{
    // NOTE: Construct queue first because tour is empty after move
    WorkQueue work_queue{tour};
    IndexedTour indexed_tour{std::move(tour), distance_matrix.get_dimension()};
    return improve_tour(std::move(indexed_tour), std::move(work_queue), distance_matrix, neighbor_lists);
}

// NOTE: neighbor_lists must come from same distance_matrix
// NOTE: start_nodes are nodes with changed edges; use other overload if tour is not result of 2-opt with few changes
export [[nodiscard]] std::vector<int> apply_two_opt(std::vector<int> tour, std::span<int const> start_nodes, DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists)
{
    // NOTE: Construct queue first because start_nodes can refer to tour
    WorkQueue work_queue{start_nodes, distance_matrix.get_dimension()};
    IndexedTour indexed_tour{std::move(tour), distance_matrix.get_dimension()};
    return improve_tour(std::move(indexed_tour), std::move(work_queue), distance_matrix, neighbor_lists);
}

}
