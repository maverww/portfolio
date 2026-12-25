#include "Feed.hpp"
#include <Geode/loader/Mod.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/web.hpp>

namespace classic {
    using namespace geode;

    namespace {
        Lists& storage() {
            static Lists data = [] {
                Lists initial;
                for (auto tab : {Tab::Classic, Tab::Challenges}) {
                    auto& list = initial.get(tab);
                    auto saved = Mod::get()->getSavedValue<std::string>(list.key);
                    if (!saved.empty()) list.cache.replace(parse(saved, tab));
                }
                return initial;
            }();
            return data;
        }

        arc::Future<std::optional<List>> fetch(Tab tab, std::string url) {
            geode::utils::web::WebRequest request;
            request.timeout(asp::Duration::fromSecs(60));
            auto response = co_await request.get(std::move(url));
            if (!response.ok()) co_return std::nullopt;
            co_return parse(response.string().unwrapOrDefault(), tab);
        }
    }

    Feed const& feed(Tab tab) { return storage().get(tab); }

    std::optional<Rank> rankFor(int id) { return storage().rankFor(id); }

    void refresh(Tab tab, bool force) {
        auto& list = storage().get(tab);
        if (!list.begin(force)) return;
        FeedChanged(tab).send();
        // Keep the initiating tab even when the popup switches or closes.
        async::spawn(fetch(tab, list.url), [tab](std::optional<List> levels) {
            auto& target = storage().get(tab);
            if (target.finish(std::move(levels)))
                Mod::get()->setSavedValue(target.key, target.cache.serialize());
            FeedChanged(tab).send();
        });
    }
}
