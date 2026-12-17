#include "equipment_table.h"
#include <iostream>

void EquipmentTable::insert(const Equipment& item) {
    byId[item.id] = item;
}

bool EquipmentTable::remove(const std::string& id) {
    return byId.erase(id) > 0;
}

bool EquipmentTable::contains(const std::string& id) const {
    return byId.find(id) != byId.end();
}

void EquipmentTable::display(const std::string& id) const {
    auto found = byId.find(id);
    if (found == byId.end()) {
        std::cout << "Equipment not found\n";
        return;
    }
    const Equipment& item = found->second;
    std::cout << item.id << " | " << item.name << " | "
              << item.category << " | " << item.location << "\n";
}
