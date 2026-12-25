#include "Classic.hpp"

#include <algorithm>
#include <charconv>
#include <limits>
#include <matjson.hpp>
#include <unordered_set>

namespace classic {
    bool Level::matches(std::string_view query) const {
        if (query.empty() || std::to_string(id) == query) return true;
        auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? c + 32 : int(c); };
        return std::search(name.begin(), name.end(), query.begin(), query.end(),
            [lower](char a, char b) { return lower(a) == lower(b); }) != name.end();
    }

    std::optional<List> parse(std::string_view body, Tab tab) {
        auto json = matjson::parse(body);
        if (!json || !json.unwrap().isArray()) return std::nullopt;

        List levels;
        std::unordered_set<int> ids;
        std::unordered_set<int> ranks;
        for (auto const& row : json.unwrap().asArray().unwrap()) {
            if (!row.isObject()) return std::nullopt;
            auto const& rank = row["position"];
            if (!rank.isExactlyInt() && !rank.isExactlyUInt()) return std::nullopt;
            auto position = rank.asInt().unwrapOrDefault();
            auto name = row["name"].asString().unwrapOrDefault();
            auto text = row["id"].asString().unwrapOrDefault();
            int id = 0;
            auto end = text.data() + text.size();
            auto [ptr, error] = std::from_chars(text.data(), end, id);
            if (error != std::errc{} || ptr != end || id <= 0 ||
                position <= 0 || position > (std::numeric_limits<int>::max)() ||
                name.find_first_not_of(" \t\r\n") == std::string::npos ||
                name.find_first_of("\r\n\0", 0, 3) != std::string::npos) {
                return std::nullopt;
            }

            // Challenges ranks entries, so two positions may point to the same GD level.
            // Classic needs one unambiguous rank per ID for the level badge.
            if (tab == Tab::Classic && !ids.insert(id).second) return std::nullopt;
            if (!ranks.insert(static_cast<int>(position)).second) return std::nullopt;
            levels.push_back({static_cast<int>(position), std::move(name), id});
        }
        if (levels.empty()) return std::nullopt;
        std::sort(levels.begin(), levels.end(), [](auto const& a, auto const& b) {
            return a.position < b.position;
        });
        return levels;
    }

    bool Cache::replace(std::optional<List> next) {
        if (!next || next->empty()) return false;
        m_levels = std::move(*next);
        return true;
    }

    std::optional<int> Cache::positionOf(int id) const {
        for (auto const& level : m_levels)
            if (level.id == id) return level.position;
        return std::nullopt;
    }

    std::string Cache::serialize() const {
        auto rows = matjson::Value::array();
        for (auto const& level : m_levels) {
            auto row = matjson::Value::object();
            row["id"] = std::to_string(level.id);
            row["position"] = level.position;
            row["name"] = level.name;
            rows.push(std::move(row));
        }
        return rows.dump(matjson::NO_INDENTATION);
    }
}
