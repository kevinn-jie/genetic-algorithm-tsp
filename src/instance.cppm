export module instance;

import std;

// NOTE: All modules put their names in namespace tsp
namespace tsp
{

// NOTE: Distance matrix of 100,000 nodes already needs 40 GB
constexpr std::size_t maximum_dimension{100'000};

// NOTE: Keeps sum of two distances in range of int
constexpr double maximum_coordinate{100'000'000.0};

// NOTE: Longest distance is diagonal of square with side 2 * maximum_coordinate, plus 0.5 from rounding
static_assert(2.0 * (2.0 * maximum_coordinate * std::numbers::sqrt2 + 0.5) <= std::numeric_limits<int>::max(), "sum of two distances must fit in int");

// NOTE: TSPLIB95 allows spaces, tabs, and Windows line ends around keywords and data
constexpr std::string_view whitespace_characters{" \t\r"};

export struct Node
{
    int number{};
    double x_coordinate{};
    double y_coordinate{};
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

// NOTE: std::string_view prevents copy of argument
std::string trim_whitespace(std::string_view substring)
{
    auto const first_character_index{substring.find_first_not_of(whitespace_characters)};

    if (first_character_index == std::string::npos)
    {
        return {};
    }

    auto const last_character_index{substring.find_last_not_of(whitespace_characters)};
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

void check_type(std::string const& data)
{
    // NOTE: Some TSPLIB files have comment after type
    if (data != "TSP" && !data.starts_with("TSP "))
    {
        // TODO: main adds "error: "
        throw std::runtime_error{"TYPE " + data + " is not supported in "};
    }
}

std::string read_edge_weight_type(std::string const& data)
{
    // NOTE: Distance module calculates only EUC_2D distances
    if (data != "EUC_2D")
    {
        // TODO: main adds "error: "
        throw std::runtime_error{"EDGE_WEIGHT_TYPE " + data + " is not supported in "};
    }

    return data;
}

void check_specification(Specification const& specification)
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
}

Specification read_specification(std::istream& file)
{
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
            check_specification(specification);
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
            check_type(data);
        }

        else if (keyword == "DIMENSION")
        {
            specification.dimension = read_dimension(data);
        }

        else if (keyword == "EDGE_WEIGHT_TYPE")
        {
            specification.edge_weight_type = read_edge_weight_type(data);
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

// NOTE: A Tour of C++ 4.6 [3] says that a file that does not open is not exceptional
// NOTE: This function throws on purpose, so main gets this error by the same path as the parse errors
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

}
