#pragma once

namespace classic {
    // All coordinates are local to other-filter-menu. Measure the actual row
    // spacing so a resized column keeps its own rhythm.
    template <class Node>
    auto searchSlot(Node* menu, Node* advanced, Node* lists) {
        auto globe = menu->getChildByID("xboctatuk.globallistpositions/global-list-button");
        auto anchor = globe && globe->isVisible() ? globe : lists;
        auto slot = anchor->getPosition();
        slot.y -= advanced->getPositionY() - lists->getPositionY();
        return slot;
    }
}
