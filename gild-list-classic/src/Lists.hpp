#pragma once

#include "Classic.hpp"
#include <chrono>

namespace classic {
    enum class State { Idle, Loading, Ready, Failed };

    struct Feed {
        char const* name;
        char const* url;
        char const* key;
        Cache cache;
        State state = State::Idle;
        std::chrono::steady_clock::time_point lastAttempt{};

        bool begin(bool force) {
            using namespace std::chrono;
            if (state == State::Loading) return false;
            auto now = steady_clock::now();
            auto interval = state == State::Ready ? minutes(10) : seconds(30);
            if (!force && state != State::Idle && now - lastAttempt < interval) return false;
            lastAttempt = now;
            state = State::Loading;
            return true;
        }

        bool finish(std::optional<List> levels) {
            bool valid = cache.replace(std::move(levels));
            state = valid ? State::Ready : State::Failed;
            return valid;
        }

        std::vector<Level const*> search(std::string_view query) const {
            std::vector<Level const*> matches;
            for (auto const& level : cache.levels())
                if (level.matches(query)) matches.push_back(&level);
            return matches;
        }
    };

    struct Rank {
        Tab tab;
        int position;
    };

    struct Lists {
        Feed classic{"Classic", "https://gild56-website.onrender.com/api/lists/gild/classic", "classic-v4"};
        Feed challenges{"Challenges", "https://gild56-website.onrender.com/api/lists/gild/challenges", "challenges-v4"};

        std::optional<Rank> rankFor(int id) const {
            // Keep the existing blue badge if a level belongs to both lists.
            if (auto rank = classic.cache.positionOf(id)) return Rank{Tab::Classic, *rank};
            if (auto rank = challenges.cache.positionOf(id)) return Rank{Tab::Challenges, *rank};
            return std::nullopt;
        }

        Feed& get(Tab tab) {
            return tab == Tab::Classic ? classic : challenges;
        }
    };
}
