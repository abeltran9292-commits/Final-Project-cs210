#ifndef EQUIPMENT_LIST_H
#define EQUIPMENT_LIST_H

#include "equipment.h"
#include <memory>
#include <vector>

class EquipmentList {
    struct Node {
        Equipment value;
        std::unique_ptr<Node> next;
        explicit Node(const Equipment& item) : value(item) {}
    };
    std::unique_ptr<Node> head;

public:
    void add(const Equipment& item);
    bool remove(const std::string& id);
    bool contains(const std::string& id) const;
    std::vector<Equipment> allSortedByName() const;
    std::vector<Equipment> byCategory(const std::string& category) const;
};

#endif
