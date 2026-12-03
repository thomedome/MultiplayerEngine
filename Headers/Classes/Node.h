//
// Created by win11 on 03/12/2026.
//

#ifndef UNTITLED1_NODE_H
#define UNTITLED1_NODE_H
#include <memory>
#include <string>
#include <vector>

#include "../Components/TransformComponent.h"

class Node {
    std::string Name;
    TransformComponent Transform {};
    std::vector<std::unique_ptr<Node>> Children;

    Node *Parent;

    Node(const std::string name, const Vec3 position, Node* parent)
    :
    Name(name),
    Transform({position, {0, 0, 0}, {1, 1, 1}}),
    Parent(parent)
    {}
};


#endif //UNTITLED1_NODE_H
