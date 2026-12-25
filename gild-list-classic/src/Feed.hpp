#pragma once

#include "Lists.hpp"
#include <Geode/loader/Event.hpp>

namespace classic {
    struct FeedChanged : geode::Event<FeedChanged, bool(), Tab> {
        explicit FeedChanged(Tab tab) : Event(tab) {}
    };

    Feed const& feed(Tab tab);
    std::optional<Rank> rankFor(int id);
    void refresh(Tab tab, bool force = false);
}
