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

// Notes
// Total Transform = Transform + LocalTransform

class ScriptNode;

class Node {
protected:
    TransformComponent WorldTransform{}; // Parent Position (the default position when spawning a descendant, is TotalTransform)
    TransformComponent LocalTransform{}; // Transform adjusted from parent
    std::vector<std::unique_ptr<Node>> Children;
    NodeType nt;
    Node* Parent = nullptr;
    bool shouldBeDestroyed = false;

public:
    std::string Name;

    virtual ~Node() = default;

    Node(std::string name, Vec3 position = {0, 0, 0}, Node* parent = nullptr, NodeType nt = NodeType::Part)
        : Name(std::move(name)),
          WorldTransform{position},
          Parent(parent),
          nt(nt)
    {}

    Node* AddChild(const std::string& name, NodeType nt);
    ScriptNode* AddScript(const std::string& name);

    Vec3 GetWorldPosition() const;

    Vec3 GetPosition() const; // returns transform + local transform position
    void RecursiveMovePosition(const Vec3 &position);

    void PrintChildren(); // Debug to list all children & position
    void SetPosition(const Vec3& position); // Directly Set Transform
    void MovePosition(const Vec3& position); // Add onto Transform
    void Destroy();
    bool getInGCQueue();

    NodeType GetNodeType();

    Vec3 GetScale();

    void SetScale(const Vec3 &scale);

    void AdjustScale(float scale);

    Node* FindChild(const std::string& name);

    Node *GetParent();

    std::vector<std::unique_ptr<Node>>& GetChildren();
    void listInformation();
};


#endif //UNTITLED1_NODE_H
