// TODO(architecture): put the exports of all modules in one project namespace, for example tsp (all exported names, such as Node and Individual, are now global, so a later module or library with the same name needs a rename in many files)
//       Affects: distance.cppm, neighbors.cppm, population.cppm, two_opt.cppm, selection.cppm, crossover.cppm, mutation.cppm, main.cpp (planned)
//       See: A Tour of C++, 3.5 [6], p. 42
export module instance;

import std;

// NOTE: Distance matrix of 100,000 nodes already needs 40 GB
constexpr std::size_t maximum_dimension{100'000};

// TODO: check with static_assert and std::numeric_limits<int> that 4.0 * maximum_coordinate * std::numbers::sqrt2 + 1.0 fits in int (the NOTE states this limit, but no code checks it, and two_opt adds two distances as int)
//       See: A Tour of C++, 4.6 [14], p. 51; 17.10 [11], p. 235
// NOTE: Keeps sum of two distances in range of int
constexpr double maximum_coordinate{100'000'000.0};

// TODO: give the members of Node default initializers, for example {} (a default-constructed Node now has indeterminate values)
//       See: A Tour of C++, 6.7 [8], p. 85
export struct Node
{
    int number;
    double x_coordinate;
    double y_coordinate;
};

export struct InstanceFile
{
    std::string name;
    std::vector<Node> node_vector;
};

struct Specification
{
    std::size_t dimension{};
    std::string edge_weight_type;
};

// TODO: name the string " \t\r" as a constant (it is written two times, so a change can miss one)
//       See: A Tour of C++, 1.10 [20], p. 19
// NOTE: std::string_view prevents copy of argument
std::string trim_whitespace(std::string_view substring)
{
    auto const first_character_index{substring.find_first_not_of(" \t\r")};

    if (first_character_index == std::string::npos)
    {
        return {};
    }

    auto const last_character_index{substring.find_last_not_of(" \t\r")};
    return std::string{substring.substr(first_character_index, last_character_index - first_character_index + 1)};
}

std::size_t read_dimension(std::string_view substring)
{
    std::size_t dimension{};
    auto const* const last_character_index{substring.data() + substring.size()};
    auto const [end_index, error_code]{std::from_chars(substring.data(), last_character_index, dimension)};

    if (error_code != std::errc{} || end_index != last_character_index || dimension == 0)
    {
        // TODO: main adds "error: "
        throw std::runtime_error{"invalid DIMENSION in "};
    }

    if (dimension > maximum_dimension)
    {
        // TODO: main adds "error: "
        throw std::runtime_error{"DIMENSION is more than " + std::to_string(maximum_dimension) + " in "};
    }

    return dimension;
}

// TODO: move the keyword checks (TYPE, DIMENSION, EDGE_WEIGHT_TYPE) into their own function (this function has approximately 70 lines and does two tasks: it reads lines and it interprets keywords)
//       See: A Tour of C++, 1.10 [8] and [9], p. 19
Specification read_specification(std::istream& file) {
    Specification specification;
    std::string line;

    while (std::getline(file, line))
    {
        if (line.starts_with("FIXED_EDGES_SECTION"))
        {
            // TODO: main adds "error: "
            throw std::runtime_error{"FIXED_EDGES_SECTION is not supported in "};
        }

        if (line.starts_with("NODE_COORD_SECTION"))
        {
            if (specification.dimension == 0)
            {
                // TODO: main adds "error: "
                throw std::runtime_error{"cannot find DIMENSION in "};
            }

            if (specification.edge_weight_type.empty())
            {
                // TODO: main adds "error: "
                throw std::runtime_error{"cannot find EDGE_WEIGHT_TYPE in "};
            }

            return specification;
        }

        auto const colon_index{line.find(':')};

        if (colon_index == std::string::npos)
        {
            continue;
        }

        // NOTE: TSPLIB95 uses names "keyword" and "data"
        std::string const keyword{trim_whitespace(line.substr(0, colon_index))};
        std::string const data{trim_whitespace(line.substr(colon_index + 1))};

        if (keyword == "TYPE")
        {
            // NOTE: Some TSPLIB files have comment after type
            if (data != "TSP" && !data.starts_with("TSP "))
            {
                // TODO: main adds "error: "
                throw std::runtime_error{"TYPE " + data + " is not supported in "};
            }
        }

        else if (keyword == "DIMENSION")
        {
            specification.dimension = read_dimension(data);
        }
        
        else if (keyword == "EDGE_WEIGHT_TYPE")
        {
            // NOTE: Distance module calculates only EUC_2D distances
            if (data != "EUC_2D")
            {
                // TODO: main adds "error: "
                throw std::runtime_error{"EDGE_WEIGHT_TYPE " + data + " is not supported in "};
            }

            specification.edge_weight_type = data;
        }
    }

    // TODO: main adds "error: "
    throw std::runtime_error{"cannot find NODE_COORD_SECTION in "};
}

std::vector<Node> read_node_vector(std::istream& file, std::size_t dimension)
{
    std::vector<Node> node_vector;
    node_vector.reserve(dimension);
    int node_number{};
    double node_x_coordinate{};
    double node_y_coordinate{};

    while (node_vector.size() < dimension && file >> node_number >> node_x_coordinate >> node_y_coordinate)
    {
        if (std::cmp_not_equal(node_number, node_vector.size() + 1))
        {
            // TODO: main adds "error: "
            throw std::runtime_error{"node " + std::to_string(node_number) + " is out of order in "};
        }

        if (std::abs(node_x_coordinate) > maximum_coordinate || std::abs(node_y_coordinate) > maximum_coordinate)
        {
            // TODO: main adds "error: "
            throw std::runtime_error{"coordinate of node " + std::to_string(node_number) + " is too large in "};
        }

        node_vector.push_back(Node{node_number, node_x_coordinate, node_y_coordinate});
    }

    if (node_vector.size() != dimension)
    {
        // TODO: main adds "error: "
        throw std::runtime_error{"node count differs from DIMENSION in "};
    }

    std::string remaining_text;

    // NOTE: TSPLIB95 says that EOF is optional
    if (file >> remaining_text && remaining_text != "EOF")
    {
        // TODO: main adds "error: "
        throw std::runtime_error{"unexpected text after last node in "};
    }

    return node_vector;
}

// TODO: add a NOTE that the throw for a file that does not open breaks A Tour of C++ 4.6 [3] on purpose (main gets it by the same path as the parse errors)
//       See: A Tour of C++, 4.4, p. 47 to 48 ("when in doubt, prefer exceptions"); 4.6 [3], p. 51
// NOTE: Helpers do not know file path, so their messages end with "in " and this function adds path
std::vector<Node> read_node_file(std::filesystem::path const& file_path)
{
    try
    {
        std::ifstream file{file_path};

        if (!file)
        {
            // TODO: main adds "error: "
            throw std::runtime_error{"cannot open "};
        }

        Specification const specification{read_specification(file)};
        return read_node_vector(file, specification.dimension);
    }

    // NOTE: std::runtime_error cannot change its message, so throw new exception
    catch (std::runtime_error const& error)
    {
        throw std::runtime_error{error.what() + file_path.string()};
    }
}

export InstanceFile read_instance_file(std::filesystem::path const& file_path)
{
    // NOTE: stem() is outside try, because its std::system_error must not get file path
    std::vector<Node> node_vector{read_node_file(file_path)};

    // NOTE: NAME field is not always consistent, so use file stem
    return InstanceFile{file_path.stem().string(), std::move(node_vector)};
}
