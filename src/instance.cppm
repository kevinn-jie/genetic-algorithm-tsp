export module instance;

import std;

export struct Node
{
    int node_id;
    double x_coord;
    double y_coord;
};

export struct InstanceFile
{
    std::string name;
    std::vector<Node> nodes;
};

struct Header
{
    std::string name;
    std::size_t dimension{};
};

// NOTE: std::string_view for function read-only
std::string trim_whitespace(std::string_view substring)
{
    auto const first_position{substring.find_first_not_of(" \t\r")};
    if (first_position == std::string::npos)
    {
        return {};
    }

    auto const last_position{substring.find_last_not_of(" \t\r")};
    return substring.substr(first_position, last_position - first_position + 1);
}

std::size_t read_dimension(std::string_view substring)
{
    std::size_t dimension{};
    auto const* const last_position{substring.data() + substring.size()};
    auto const [end_position, error_code]{std::from_chars(substring.data(), last_position, dimension)};

    if (error_code != std::errc{} || end_position != last_position || dimension == 0)
    {
        // TODO: main adds "error: " and file path
        throw std::runtime_error{"invalid DIMENSION in "};
    }

    return dimension;
}

// TODO: read DIMENSION and throw if the node count differs (the >> loop stops silently at a bad or cut-off line)
//       See: TSPLIB 95, 1.1.4; A Tour of C++, 4.6 [1], p. 51
Header read_header(std::istream& file)
{
    Header header;

    std::string line;
    while (std::getline(file, line))
    {
        if (line.starts_with("NODE_COORD_SECTION"))
        {
            if (header.dimension == 0)
            {
                // TODO: main adds "error: " and file path
                throw std::runtime_error{"cannot find DIMENSION in "};
            }

            return header;
        }

        auto const colon_position{line.find(':')};
        if (colon_position == std::string::npos)
        {
            continue;
        }

        // NOTE: TSPLIB95 calls key-value pairs keyword-data
        std::string const keyword{trim_whitespace(line.substr(0, colon_position))};
        std::string const data{trim_whitespace(line.substr(colon_position + 1))};
        if (keyword == "NAME")
        {
            header.name = data;
        }

        else if (keyword == "DIMENSION")
        {
            header.dimension = read_dimension(data);
        }
    }

    // TODO: main adds "error: " and file path
    throw std::runtime_error{"cannot find NODE_COORD_SECTION in "};
}

std::vector<Node> read_nodes(std::istream& file, std::size_t dimension)
{
    std::vector<Node> nodes;
    nodes.reserve(dimension);
    int node_id{};
    double y_coord{};
    double x_coord{};

    while (file >> node_id >> x_coord >> y_coord)
    {
        nodes.push_back(Node{node_id, x_coord, y_coord});
    }

    if (nodes.size() != dimension)
    {
        // TODO: main adds "error: " and file path
        throw std::runtime_error{"node count differs from DIMENSION in "};
    }

    return nodes;
}

// TODO: decide the key for the optimum lookup before you use `name` for it (linhp318.tsp has NAME lin318, a different optimum)
//       See: res/instances/euc2d/linhp318.tsp; res/optimal_tour_lengths.txt, lines 34-35
export InstanceFile read_instance_file(std::filesystem::path const& file_path)
{
    std::ifstream file{file_path};
    if (!file)
    {
        // TODO: main adds "error: " and file path
        throw std::runtime_error{"cannot open "};
    }

    Header header{read_header(file)};
    std::vector<Node> nodes{read_nodes(file, header.dimension)};
    return InstanceFile{std::move(header.name), std::move(nodes)};
}
