#ifndef EQUIPMENT_TABLE_H
#define EQUIPMENT_TABLE_H

#include "equipment.h"
#include <string>
#include <unordered_map>

class EquipmentTable {
    std::unordered_map<std::string, Equipment> byId;

public:
    void insert(const Equipment& item);
    bool contains(const std::string& id) const;
    void display(const std::string& id) const;
    // TODO: add searches by category and filming location.
};

#endif
