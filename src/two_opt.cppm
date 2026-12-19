export module two_opt;

import std;
import distance;
import neighbors;

// NOTE: Invariant is position_vector[tour[position]] == position
class IndexedTour
{
public:
    // TODO: give -1 a name, for example constexpr int no_position{-1} (two lines must agree on this value)
    //       See: C++ Core Guidelines, ES.45
    explicit IndexedTour(std::vector<int> tour_, std::size_t dimension)
    : tour{std::move(tour_)}

    // NOTE: Parentheses set size; braces make list with two elements
    , position_vector(dimension, -1)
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

            // NOTE: Examine node before use as index; position of -1 means that node is new
            if (node < 0 || node >= node_count || get_position(node) != -1)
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

    // TODO: add && after the parameter list (only a comment prevents use of the empty tour after this call)
    //       With &&, caller writes std::move(indexed_tour).release_tour()
    //       See: A Tour of C++, 4.3, p. 45; C++ Core Guidelines, I.5
    // NOTE: Moves tour out, so do not use object after this call
    std::vector<int> release_tour() noexcept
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

// NOTE: Removes edges (node, adjacent) and (candidate, candidate_adjacent)
// NOTE: Adds edges (node, candidate) and (adjacent, candidate_adjacent)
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

// TODO: add [[nodiscard]] (tour is a copy, so a call that ignores the result compiles and improves nothing)
//       See: A Tour of C++, 7.3.3.3, p. 98
// NOTE: neighbor_lists must come from same distance_matrix
// NOTE: Neighbor lists and don't-look bits omit some moves, so result is not always 2-optimal
export std::vector<int> apply_two_opt(std::vector<int> tour, DistanceMatrix const& distance_matrix, NeighborLists const& neighbor_lists)
{
    // NOTE: Construct queue first because tour is empty after move
    WorkQueue work_queue{tour};
    IndexedTour indexed_tour{std::move(tour), distance_matrix.get_dimension()};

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

    return indexed_tour.release_tour();
}
