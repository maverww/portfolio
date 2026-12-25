#include "../src/Classic.hpp"
#include <iostream>
#include <stdexcept>

void check(bool condition, std::string_view message) {
    if (!condition) throw std::runtime_error(std::string(message));
}

int main() {
    classic::Cache cache;

    auto valid = R"([
        {"id":"42","name":"Beta","position":7,"completions":{}},
        {"id":"149183462","name":"Shitty Flamewall","position":1}
    ])";
    check(cache.replace(classic::parse(valid)), "valid list");
    check(cache.levels().size() == 2 && cache.levels()[0].id == 149183462, "rank order");
    check(cache.positionOf(42) == 7 && !cache.positionOf(7), "lookup by GD ID");
    auto const& first = cache.levels().front();
    check(first.matches("flameWALL") && first.matches("149183462") &&
          !first.matches("149") && first.matches(""), "search");
    auto saved = cache.serialize();
    check(saved.find("completions") == std::string::npos, "only store Classic fields");
    classic::Cache restored;
    check(restored.replace(classic::parse(saved)) && restored.positionOf(42) == 7, "restore");

    for (auto id : {"", "0", "-1", "+1", "3.14", " 12", "12x", "2147483648"}) {
        auto body = std::string(R"([{"id":")") + id + R"(","position":1,"name":"A"}])";
        check(!classic::parse(body), "invalid ID");
    }
    for (auto bad : {
        "", "[", "[]", "{}", "[null]", R"([{"name":"A","id":"1","position":1.5}])",
        R"([{"name":"A","id":123,"position":1}])",
        R"([{"name":"  ","id":"123","position":1}])",
        R"([{"name":"A","id":"1","position":1},{"name":"B","id":"1","position":2}])",
        R"([{"name":"A","id":"1","position":1},{"name":"B","id":"2","position":1}])",
        R"([{"name":"A","id":"1","position":1},{"position":2}])"
    }) {
        check(!cache.replace(classic::parse(bad)), "bad response accepted");
        check(cache.serialize() == saved, "bad response replaced cache");
    }
    check(!cache.replace(std::nullopt) && cache.serialize() == saved, "network failure");
    check(cache.replace(classic::parse(R"([{"id":"42","position":3,"name":"Beta"}])")) &&
          cache.positionOf(42) == 3 && !cache.positionOf(149183462), "successful refresh");
    std::cout << "Classic parser, search and cache checks passed\n";
}
