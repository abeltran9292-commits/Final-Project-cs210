#ifndef EQUIPMENT_LIST_H
#define EQUIPMENT_LIST_H

#include "equipment.h"
#include <memory>

class EquipmentList {
    struct Node {
        Equipment value;
        std::unique_ptr<Node> next;
        explicit Node(const Equipment& item) : value(item) {}
    };
    std::unique_ptr<Node> head;

public:
    void add(const Equipment& item);
    bool contains(const std::string& id) const;
    // TODO: implement equipment removal and availability filtering.
};

#endif
