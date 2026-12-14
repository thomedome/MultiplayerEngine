//
// Created by win11 on 14/12/2026.
//

#ifndef UNTITLED1_SCRIPT_H
#define UNTITLED1_SCRIPT_H
#include "Node.h"

// Planning on using Luau as scripting language - was thinking C++ but its not safe enough... free sandboxing with luau!!
// roblox dont sue me 0.0

class ScriptNode : public Node {
public:
    std::string filePath;
    bool enabled {true};

    ScriptNode(std::string name = "Script", Node* parent = nullptr) : Node(std::move(name), Vec3{0, 0, 0}, parent, NodeType::Script) {}
};


#endif //UNTITLED1_SCRIPT_H
