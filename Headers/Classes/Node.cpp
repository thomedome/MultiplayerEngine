//
// Created by win11 on 03/12/2026.
//

#include "Node.h"

Node* Node::AddChild(NodeType nt) {
    Node newNode {"NewNode"};
    Node* childPointer = &newNode;
    return childPointer;
};

Vec3 Node::GetPosition() {
    Vec3 Position {Transform.Position};
    return Position;
}
