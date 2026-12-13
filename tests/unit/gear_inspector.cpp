#include "gear/Inspector.h"
#include "gear/Dialogue.h"
#include "gear/GossipSelection.h"
#include <cassert>

int main()
{
    using wayfarer::GossipSelection;
    constexpr auto selected = GossipSelection::Decode(GossipSelection{11, 910834, 80}.Encode());
    static_assert(selected.action == 11 && selected.entry == 910834 && selected.level == 80);
    static_assert(GossipSelection::RowId(GossipSelection::NextPageId(37), 0) > GossipSelection::RowId(37, 31));
    static_assert(GossipSelection::NextPageId(0x00ffffffu) == 0);
    wayfarer::Dialogue first{"Current equipment", "A measured choice.", {"Armor 180", "Strength +12"}};
    wayfarer::Dialogue second{"Another path", "", {"Armor 203"}};
    assert(first.NativeBody() == "Current equipment\nA measured choice.\nArmor 180\nStrength +12");
    assert(second.NativeBody() == "Another path\nArmor 203");
    second.information = {std::string(1024, 'x')};
    assert(!second.NativeBody());
    second.heading.clear();
    assert(second.NativeBody()->size() == 1024);
    second.information = {std::string{"a\0b", 3}};
    assert(!second.NativeBody());
    assert(!wayfarer::Dialogue{}.NativeBody());
    first.separateSections = true;
    assert(first.NativeBody() == "Current equipment\nA measured choice.\n\nArmor 180\nStrength +12");
    std::vector<wayfarer::DialogueSection> pages;
    wayfarer::AddDialogueSection(pages, "Empty", {});
    wayfarer::AddDialogueSection(pages, "Attributes", {"a", "b", "c", "d", "e", "f", "g"});
    assert(pages.size() == 2 && pages[0].lines.size() == 6);
    assert(pages[1].title == "Attributes" && pages[1].lines == std::vector<std::string>{"g"});
    wayfarer::GearValues oldGear, newGear;
    oldGear.attributes = {{7, 10}, {4, 11}};
    newGear.attributes = {{7, 12}, {4, 7}};
    const auto changes = wayfarer::GearAttributeChanges(oldGear, newGear);
    assert(changes && changes->at(7) == 2 && changes->at(4) == -4);
    oldGear.attributesKnown = false;
    assert(!wayfarer::GearAttributeChanges(oldGear, newGear));
    wayfarer::GearValues values;
    values.attributes = {{7, 18}, {5, 3}, {43, 1}};
    assert(wayfarer::GearRelevance(values, 0) == 1);
    assert(wayfarer::GearRelevance(values, 1) == 0);
    assert(wayfarer::GearRelevance(values, 5) == 2);
    assert(wayfarer::GearRelevance(values, 6) == 3);
    values.attributes[43] = 0;
    assert(wayfarer::GearRelevance(values, 5) == 1);
    values.attributesKnown = false;
    assert(wayfarer::GearRelevance(values, 5) == 0);
    values.xp = 10;
    assert(wayfarer::GearRelevance(values, 9) == 10);
    assert(wayfarer::GearRelevance(values, 999) == 0);
}
