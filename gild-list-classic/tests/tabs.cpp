#include "../src/Lists.hpp"
#include "../src/SearchPlacement.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace classic;

static void require(bool condition, std::string_view message) {
    if (!condition) throw std::runtime_error(std::string(message));
}

static void checkLive(Lists& lists, Tab tab, char const* fileName) {
    auto& feed = lists.get(tab);
    std::ifstream file(fileName);
    std::string body{std::istreambuf_iterator<char>(file), {}};
    require(feed.begin(false) && feed.finish(parse(body, tab)), feed.name);
    auto rows = feed.search("");
    require(!rows.empty(), "empty list");
    int last = 0;
    for (auto level : rows) {
        require(level->position > last, "position order");
        last = level->position;
        auto byName = feed.search(level->name);
        auto byID = feed.search(std::to_string(level->id));
        require(std::find(byName.begin(), byName.end(), level) != byName.end(), "name lookup");
        require(std::find(byID.begin(), byID.end(), level) != byID.end(), "GD ID lookup");
    }
    std::cout << "::notice::" << feed.name << " validated " << rows.size() << " levels by name and ID\n";
}

static void checkTabs() {
    Lists lists;
    auto& first = lists.get(Tab::Classic);
    auto& second = lists.get(Tab::Challenges);
    require(std::string_view(first.key) != second.key, "shared save key");
    require(std::string_view(first.url).ends_with("/gild/classic"), "Classic URL");
    require(std::string_view(second.url).ends_with("/gild/challenges"), "Challenges URL");

    require(first.begin(false) && second.state == State::Idle, "independent loading");
    require(second.begin(false) && !second.begin(true), "duplicate request");
    auto sharedID = R"([
        {"position":4,"name":"High","id":"456"},
        {"position":2,"name":"Low","id":"456"}
    ])";
    require(!parse(sharedID, Tab::Classic), "Classic ranks must stay unique by ID");
    Cache saved;
    require(saved.replace(parse(sharedID, Tab::Challenges)), "shared GD ID in Challenges");
    Cache restored;
    require(restored.replace(parse(saved.serialize(), Tab::Challenges)) &&
            restored.levels().size() == 2 && restored.levels().at(0).position == 2 &&
            restored.levels().at(1).position == 4, "Challenges cache preserves both ranks");
    require(second.finish(parse(R"([
        {"position":2,"name":"Pulse","id":"99"},
        {"position":1,"name":"Dash","id":"88"}
    ])", Tab::Challenges)), "Challenges response");
    auto challenge = lists.rankFor(99);
    require(challenge && challenge->tab == Tab::Challenges && challenge->position == 2,
            "challenge badge while Classic is loading");
    require(first.state == State::Loading && first.search("").empty(), "Classic still loading");
    require(first.finish(parse(R"([{"position":3,"name":"Wave","id":"77"}])")), "late Classic response");
    auto blue = lists.rankFor(77);
    require(blue && blue->tab == Tab::Classic && blue->position == 3, "Classic badge");
    require(!lists.rankFor(123), "unlisted level");
    require(second.search("").at(0)->id == 88 && second.search("pUL").at(0)->id == 99 &&
            second.search("99").size() == 1 && second.search("77").empty() &&
            second.search("Wave").empty(), "Challenges search");
    require(first.search("WaV").size() == 1 && first.search("77").at(0)->position == 3 &&
            first.search("99").empty() && first.search("Pulse").empty(), "Classic search");

    require(second.begin(true) && !second.finish(std::nullopt), "failed Challenges refresh");
    require(second.state == State::Failed && second.search("").size() == 2, "Challenges fallback");
    require(lists.rankFor(99) && lists.rankFor(99)->position == 2, "cached challenge badge");
    require(first.state == State::Ready && first.search("").size() == 1, "Classic unaffected");
    require(second.begin(true) && second.finish(parse(R"([{"position":1,"name":"Fire","id":"123"}])")),
            "retry");
    require(!lists.rankFor(99), "remove stale badge");
    require(second.search("99").empty() && first.search("77").size() == 1, "isolated refresh");
}

static void checkSearchPlacement() {
    struct Point { float x, y; };
    struct Node {
        Point position;
        Node* globe = nullptr;
        bool visible = true;

        Node* getChildByID(std::string_view id) {
            return id == "xboctatuk.globallistpositions/global-list-button" ? globe : nullptr;
        }
        Point getPosition() const { return position; }
        float getPositionY() const { return position.y; }
        bool isVisible() const { return visible; }
    };
    Node menu{}, advanced{{18, 245}}, lists{{18, 197}}, globe{{18, 149}};
    auto slot = searchSlot(&menu, &advanced, &lists);
    require(slot.x == 18 && slot.y == 149, "vacant globe slot");
    menu.globe = &globe;
    slot = searchSlot(&menu, &advanced, &lists);
    require(slot.x == 18 && slot.y == 101 && globe.position.y == 149, "below late globe");
    advanced.position.y = 239;
    globe.position = {22, 155};
    slot = searchSlot(&menu, &advanced, &lists);
    require(slot.x == 22 && slot.y == 113, "follow resized column");
    globe.visible = false;
    slot = searchSlot(&menu, &advanced, &lists);
    require(slot.x == 18 && slot.y == 155, "hidden globe");
}

static void checkRanks() {
    Lists lists;
    require(lists.challenges.finish(parse(R"([
        {"position":7,"name":"SlhPAM GOD","id":"146670679"},
        {"position":11,"name":"Another entry","id":"146670679"}
    ])", Tab::Challenges)), "challenges fixture");
    auto rank = lists.rankFor(146670679);
    require(rank && rank->tab == Tab::Challenges && rank->position == 7, "best position by ID");
    require(lists.classic.finish(parse(R"([{"position":16,"name":"New name","id":"146670679"}])")),
            "Classic overlap");
    rank = lists.rankFor(146670679);
    require(rank && rank->tab == Tab::Classic && rank->position == 16, "keep Classic on overlap");
}

int main(int argc, char** argv) {
    if (argc == 3) {
        Lists lists;
        checkLive(lists, Tab::Classic, argv[1]);
        checkLive(lists, Tab::Challenges, argv[2]);
        auto rank = lists.rankFor(146670679);
        require(rank && rank->tab == Tab::Challenges &&
                rank->position == lists.challenges.cache.positionOf(146670679), "SlhPAM GOD rank");
        std::cout << "::notice::SlhPAM GOD (146670679) Challenges #" << rank->position << '\n';
    } else {
        checkTabs();
        checkSearchPlacement();
        checkRanks();
    }
}
