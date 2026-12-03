//
// Created by win11 on 03/12/2026.
//

#ifndef UNTITLED1_NODE_H
#define UNTITLED1_NODE_H
#include <memory>
#include <string>
#include <vector>

#include "../Components/TransformComponent.h"
#include "../Enums.h"

class Node {
    std::string Name;
    TransformComponent Transform{};
    std::vector<std::unique_ptr<Node>> Children;
    Node* Parent = nullptr;


public:
    Node(std::string name, Vec3 position = {0, 0, 0}, Node* parent = nullptr)
        : Name(std::move(name)),
          Transform{position},
          Parent(parent)
    {}

    static Node* AddChild(NodeType nt);
    Vec3 GetPosition();
    void PrintChildren();
};


#endif //UNTITLED1_NODE_H
