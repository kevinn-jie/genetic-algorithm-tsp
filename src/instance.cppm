export module instance;

import std;

export struct Node {
    int node_id;
    double x_coord;
    double y_coord;
};

export struct InstanceFile {
    std::string name;
    std::vector<Node> nodes;
};

struct Header {
    std::size_t dimension{};
    std::string edge_weight_type;
};

// NOTE: std::string_view for function read-only
std::string trim_whitespace(std::string_view substring) {
    auto const first_position{substring.find_first_not_of(" \t\r")};
    if (first_position == std::string::npos) {
        return {};
    }

    auto const last_position{substring.find_last_not_of(" \t\r")};
    return std::string{substring.substr(first_position, last_position - first_position + 1)};
}

std::size_t read_dimension(std::string_view substring) {
    std::size_t dimension{};
    auto const* const last_position{substring.data() + substring.size()};
    auto const [end_position, error_code]{std::from_chars(substring.data(), last_position, dimension)};

    if (error_code != std::errc{} || end_position != last_position || dimension == 0) {
        // TODO: main adds "error: " and file path
        throw std::runtime_error{"invalid DIMENSION in "};
    }

    return dimension;
}

Header read_header(std::istream& file) {
    Header header;

    std::string line;
    while (std::getline(file, line)) {
        // NOTE: fixed edges will not be acceptable
        if (line.starts_with("FIXED_EDGES_SECTION")) {
            // TODO: main adds "error: " and file path
            throw std::runtime_error{"FIXED_EDGES_SECTION is not supported in "};
        }

        if (line.starts_with("NODE_COORD_SECTION")) {
            // NOTE: dimensions must be defined
            if (header.dimension == 0) {
                // TODO: main adds "error: " and file path
                throw std::runtime_error{"cannot find DIMENSION in "};
            }

            // NOTE: edge weight type must be known
            if (header.edge_weight_type.empty()) {
                throw std::runtime_error{"cannot find EDGE_WEIGHT_TYPE in "};
            }

            return header;
        }

        auto const colon_position{line.find(':')};
        if (colon_position == std::string::npos) {
            continue;
        }

        // NOTE: TSPLIB95 calls key-value pairs keyword-data
        std::string const keyword{trim_whitespace(line.substr(0, colon_position))};
        std::string const data{trim_whitespace(line.substr(colon_position + 1))};
        if (keyword == "DIMENSION") {
            header.dimension = read_dimension(data);
        } else if (keyword == "EDGE_WEIGHT_TYPE") {
            // NOTE: only Euclidean 2D edges are acceptable
            if (data != "EUC_2D") {
                // TODO: main adds "error: " and file path
                throw std::runtime_error{"EDGE_WEIGHT_TYPE " + data + " is not supported in "};
            }

            header.edge_weight_type = data;
        }
    }

    // TODO: main adds "error: " and file path
    throw std::runtime_error{"cannot find NODE_COORD_SECTION in "};
}

std::vector<Node> read_nodes(std::istream& file, std::size_t dimension) {
    std::vector<Node> nodes;
    nodes.reserve(dimension);
    int node_id{};
    double y_coord{};
    double x_coord{};

    while (file >> node_id >> x_coord >> y_coord) {
        if (std::cmp_not_equal(node_id, nodes.size() + 1)) {
            // TODO: main adds "error: " and file path
            throw std::runtime_error{"node " + std::to_string(node_id) + " is out of order in "};
        }

        nodes.push_back(Node{node_id, x_coord, y_coord});
    }

    if (nodes.size() != dimension) {
        // TODO: main adds "error: " and file path
        throw std::runtime_error{"node count differs from DIMENSION in "};
    }

    return nodes;
}

export InstanceFile read_instance_file(std::filesystem::path const& file_path) {
    std::ifstream file{file_path};
    if (!file) {
        // TODO: main adds "error: " and file path
        throw std::runtime_error{"cannot open "};
    }

    // NOTE: split into helpers (one function, one responsibility)
    Header const header{read_header(file)};
    std::vector<Node> nodes{read_nodes(file, header.dimension)};

    // NOTE: NAME is inconsistent sometimes, so use file stem
    return InstanceFile{file_path.stem().string(), std::move(nodes)};
}
