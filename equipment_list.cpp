#include "equipment_list.h"

void EquipmentList::add(const Equipment& item) {
    auto node = std::make_unique<Node>(item);
    node->next = std::move(head);
    head = std::move(node);
}

bool EquipmentList::contains(const std::string& id) const {
    for (const Node* current = head.get(); current; current = current->next.get()) {
        if (current->value.id == id) return true;
    }
    return false;
}
