#include "equipment_tree.h"
#include <iostream>

EquipmentTree::EquipmentTree(const std::string& rootName)
    : root(std::make_unique<Node>(rootName)) {}

EquipmentTree::Node* EquipmentTree::find(Node* node, const std::string& name) {
    if (!node) return nullptr;
    if (node->name == name) return node;
    for (auto& child : node->children) {
        if (Node* result = find(child.get(), name)) return result;
    }
    return nullptr;
}

void EquipmentTree::addChild(const std::string& parent, const std::string& child) {
    if (Node* parentNode = find(root.get(), parent)) {
        parentNode->children.push_back(std::make_unique<Node>(child));
    }
}

void EquipmentTree::print(const Node* node, int depth) const {
    if (!node) return;
    std::cout << std::string(depth * 2, ' ') << "- " << node->name << "\n";
    for (const auto& child : node->children) print(child.get(), depth + 1);
}

void EquipmentTree::display() const {
    print(root.get(), 0);
}

bool EquipmentTree::contains(const std::string& name) {
    return find(root.get(), name) != nullptr;
}
