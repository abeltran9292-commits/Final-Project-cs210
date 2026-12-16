#ifndef EQUIPMENT_TREE_H
#define EQUIPMENT_TREE_H

#include <memory>
#include <string>
#include <vector>

class EquipmentTree {
    struct Node {
        std::string name;
        std::vector<std::unique_ptr<Node>> children;
        explicit Node(const std::string& value) : name(value) {}
    };
    std::unique_ptr<Node> root;

    Node* find(Node* node, const std::string& name);
    void print(const Node* node, int depth) const;

public:
    explicit EquipmentTree(const std::string& rootName);
    void addChild(const std::string& parent, const std::string& child);
    void display() const;
    // TODO: add category deletion and equipment counts.
};

#endif
