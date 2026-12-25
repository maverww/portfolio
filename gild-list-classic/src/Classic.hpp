#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace classic {
    enum class Tab { Classic, Challenges };

    struct Level {
        int position;
        std::string name;
        int id;

        bool matches(std::string_view query) const;
    };

    using List = std::vector<Level>;
    std::optional<List> parse(std::string_view body, Tab tab = Tab::Classic);

    class Cache {
        List m_levels;

    public:
        bool replace(std::optional<List> next);
        List const& levels() const { return m_levels; }
        std::optional<int> positionOf(int id) const;
        std::string serialize() const;
    };
}
