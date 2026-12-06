export module instance;

import std;

export struct Vertex
{
    int vertex_id;
    double x_coord;
    double y_coord;
};

export struct Instance
{
    std::string name;
    std::vector<Vertex> vertices;
};

std::string trim_whitespace(std::string const& substring)
{
    auto const first_position{substring.find_first_not_of(" \t\r")};
    if (first_position == std::string::npos)
    {
        return {};
    }

    auto const last_position{substring.find_last_not_of(" \t\r")};
    return substring.substr(first_position, last_position - first_position + 1);
}

export Instance parse_instance_file(std::filesystem::path const& file_path)
{
    std::ifstream file{file_path};
    if (!file)
    {
        throw std::runtime_error{"error: cannot open " + file_path.string()};
    }

    std::string name;
    bool in_coord_section{false};

    std::string line;
    while (std::getline(file, line))
    {
        if (line.starts_with("NODE_COORD_SECTION"))
        {
            in_coord_section = true;
            break;
        }

        auto const colon_position{line.find(':')};
        if (colon_position == std::string::npos)
        {
            continue;
        }

        std::string const section{trim_whitespace(line.substr(0, colon_position))};
        if (section == "NAME")
        {
            name = trim_whitespace(line.substr(colon_position + 1));
        }
    }

    if (!in_coord_section)
    {
        throw std::runtime_error{"error: cannot find NODE_COORD_SECTION in " + file_path.string()};
    }

    std::vector<Vertex> vertices;
    int vertex_id{};
    double y_coord{};
    double x_coord{};

    while (file >> vertex_id >> x_coord >> y_coord)
    {
        vertices.pushback(Vertext{vertex_id, x_coord, y_coord});
    }

    if (vertices.empty())
    {
        throw std::runtime_error{"error: no vertices in " + file_path.string()}
    }

    return Instance{name, std::move(vertices)};
}
