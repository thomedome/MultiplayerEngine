//
// Created by win11 on 03/12/2026.
//

#include "../Node.h"

#include <iostream>

#include "../Script.h"

Node* Node::AddChild(const std::string& name, NodeType nt) {
    switch (nt) {
        case NodeType::Part:
        case NodeType::Container: {
            std::unique_ptr<Node> newNode = std::make_unique<Node>(name, Vec3{0, 0, 0}, this, nt); // Create new Node
            Node* child = newNode.get();

            Children.push_back(std::move(newNode)); // Add to children &
            return child;
            break;
        }

        case NodeType::Script: {
            std::unique_ptr<ScriptNode> newScriptNode = std::make_unique<ScriptNode>(); // Create new Node
            Node* childScript = newScriptNode.get();

            Children.push_back(std::move(newScriptNode)); // Add to children &
            return childScript;
            break;
        }

        default: {
            std::cerr << "Node::AddChild(): Unknown Node Type" << std::endl;
            return nullptr;
        }
    }
};

Vec3 Node::GetWorldPosition() const {
    return WorldTransform.Position;
}

Vec3 Node::GetPosition() const {
    if (Parent == nullptr) {
        return LocalTransform.Position;
    }

    Vec3 ParentPosition {Parent->GetWorldPosition()};
    Vec3 LocalPoisition {LocalTransform.Position};
    return ParentPosition + LocalPoisition;
}

void Node::RecursiveMovePosition(const Vec3& position) {
    LocalTransform.Position = LocalTransform.Position + position;
    for (auto& child : Children) {
        child->RecursiveMovePosition(position);
    }
}

void Node::MovePosition(const Vec3 &position) { // Moves local pos
    RecursiveMovePosition(position);
}


std::vector<std::unique_ptr<Node>>& Node::GetChildren() {
    return Children;
}

void Node::PrintChildren() {
    for (auto& child : Children) {
        Vec3 tempPos = child->GetPosition();
        std::cout << child->Name << " : " << tempPos.x << ", " << tempPos.y << ", " << tempPos.x << std::endl;
    }
}

void Node::listInformation() {
    std::cout << this->Name << std::endl;
    std::cout << "Position: " << this->GetPosition().x << ", " << this->GetPosition().y << ", " << this->GetPosition().z << std::endl;
}

Node* Node::FindChild(const std::string &name) {

    for (auto& child : Children) {
        if (child->Name == name) {
            return child.get();
        }
    }
    return nullptr;
}

Node* Node::GetParent() {
    return Parent;
}

void Node::Destroy() {
    shouldBeDestroyed = true;
}

bool Node::getInGCQueue() {
    return shouldBeDestroyed;
}

NodeType Node::GetNodeType() {
    return nt;
}

Vec3 Node::GetScale() {
    return LocalTransform.Scale;
}

void Node::SetScale(const Vec3 &scale) {
    LocalTransform.Scale = scale;
}

void Node::AdjustScale(const float scale) {
    LocalTransform.Scale = LocalTransform.Scale * scale;
}