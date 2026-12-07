export module instance;

import std;

export struct Vertex
{
    int vertex_id;
    double x_coord;
    double y_coord;
};

export struct InstanceFile
{
    std::string name;
    std::vector<Vertex> vertices;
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

struct Header
{
    std::string name;
};

// TODO: read DIMENSION and throw if the vertex count differs (the >> loop stops silently at a bad or cut-off line)
//       See: TSPLIB 95, 1.1.4; A Tour of C++, 4.6 [1], p. 51
Header read_header(std::istream& file)
{
    Header header;

    std::string line;
    while (std::getline(file, line))
    {
        if (line.starts_with("NODE_COORD_SECTION"))
        {
            return header;
        }

        auto const colon_position{line.find(':')};
        if (colon_position == std::string::npos)
        {
            continue;
        }

        // NOTE: TSPLIB95 calls key-value pairs keyword-data
        std::string const keyword{trim_whitespace(line.substr(0, colon_position))};
        if (keyword == "NAME")
        {
            header.name = trim_whitespace(line.substr(colon_position + 1));
        }
    }

    // TODO: main adds "error: " and file path
    throw std::runtime_error{"cannot find NODE_COORD_SECTION in "};
}

// TODO: split into non-exported read_header(std::istream&) and read_vertices(std::istream&) (two file parts, two jobs; istream& allows tests with istringstream)
//       See: A Tour of C++, 1.10 [7]-[9], p. 19; A Tour of C++, 11.7.3, p. 147; TSPLIB 95, 1
// TODO: decide the key for the optimum lookup before you use `name` for it (linhp318.tsp has NAME lin318, a different optimum)
//       See: res/instances/euc2d/linhp318.tsp; res/optimal_tour_lengths.txt, lines 34-35
export InstanceFile parse_instance_file(std::filesystem::path const& file_path)
{
    std::ifstream file{file_path};
    if (!file)
    {
        // TODO: main adds "error: " and file path
        throw std::runtime_error{"cannot open "};
    }

    Header header{read_header(file)};

    std::vector<Vertex> vertices;
    int vertex_id{};
    double y_coord{};
    double x_coord{};

    while (file >> vertex_id >> x_coord >> y_coord)
    {
        vertices.push_back(Vertex{vertex_id, x_coord, y_coord});
    }

    if (vertices.empty())
    {
        // TODO: main adds "error: " and file path
        throw std::runtime_error{"no vertices in "};
    }

    return InstanceFile{name, std::move(vertices)};
}
