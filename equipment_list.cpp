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

bool EquipmentList::remove(const std::string& id) {
    Node* previous = nullptr;
    Node* current = head.get();
    while (current && current->value.id != id) {
        previous = current;
        current = current->next.get();
    }
    if (!current) return false;
    if (previous) previous->next = std::move(current->next);
    else head = std::move(current->next);
    return true;
}

std::vector<Equipment> EquipmentList::allSortedByName() const {
    std::vector<Equipment> result;
    for (const Node* current = head.get(); current; current = current->next.get()) result.push_back(current->value);
    for (size_t i = 1; i < result.size(); ++i) {
        Equipment key = result[i];
        size_t j = i;
        while (j > 0 && result[j - 1].name > key.name) {
            result[j] = result[j - 1];
            --j;
        }
        result[j] = key;
    }
    return result;
}

std::vector<Equipment> EquipmentList::byCategory(const std::string& category) const {
    std::vector<Equipment> result;
    for (const Node* current = head.get(); current; current = current->next.get()) {
        if (current->value.category == category) result.push_back(current->value);
    }
    return result;
}
