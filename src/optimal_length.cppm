export module optimal_length;

import std;

namespace tsp
{

struct Entry
{
    std::string name;
    long long length{};
};

// NOTE: Each line is "name: length"
// NOTE: Returns std::nullopt for ill-formed line, because immediate caller handles it
std::optional<Entry> read_entry(std::string const& line)
{
    std::istringstream line_stream{line};
    std::string name;
    long long length{};

    if (!(line_stream >> name >> length) || !name.ends_with(':') || length <= 0)
    {
        return std::nullopt;
    }

    // NOTE: std::ws also skips Windows line end, so eof() is true only if no other text follows
    if (!(line_stream >> std::ws).eof())
    {
        return std::nullopt;
    }

    name.pop_back();
    return Entry{name, length};
}

// NOTE: Returns std::nullopt if file does not open, because run can continue with no optimal length
export [[nodiscard]] std::optional<long long> find_optimal_length(std::filesystem::path const& file_path, std::string_view instance_name)
{
    std::ifstream file{file_path};

    if (!file)
    {
        return std::nullopt;
    }

    std::string line;

    while (std::getline(file, line))
    {
        // NOTE: Parameter is unsigned char, because std::isspace of negative char is undefined behavior
        if (std::ranges::all_of(line, [](unsigned char character) { return std::isspace(character) != 0; }))
        {
            continue;
        }

        std::optional<Entry> const entry{read_entry(line)};

        if (!entry)
        {
            // TODO: main adds "error: "
            throw std::runtime_error{"invalid line in " + file_path.string()};
        }

        if (entry->name == instance_name)
        {
            return entry->length;
        }
    }

    return std::nullopt;
}

}
