#include <iostream>
#include <limits>

#include "raylib.h"
#include "config.h"

#include "Headers/Classes/Node.h"

void recursiveGetNodes(Node* node, std::vector<Node*>& result) {
    if (node == nullptr) {
        return;
    }

    for (const auto& child : node->GetChildren()) {
        result.push_back(child.get());
        recursiveGetNodes(child.get(), result);
    }
}

void destroySelectedNode(Node*& SelectedNode) {
    if (!SelectedNode || !SelectedNode->GetParent()) return; // Don't delete root

    auto& siblings = SelectedNode->GetParent()->GetChildren();

    std::erase_if(siblings, [SelectedNode](const std::unique_ptr<Node>& child) {
        return child.get() == SelectedNode;
    });
}

std::vector<Node*> getAllNodes(Node* root) {
    std::vector<Node*> result;
    recursiveGetNodes(root, result);
    return result;
}

Vector2 PixelsToNDC(int x, int y) { // Convert On Screen Pixels into normalized coordinates -- part of raycasting
    float ndcX = ((2 * x) / ViewportWidth) - 1;
    float ndcY = 1 - ((2 * y) / ViewportHeight);

    return Vector2(ndcX, ndcY);
}

int main() {

    InitWindow(ViewportWidth, ViewportHeight, "thomedome's game engine");
    SetTargetFPS(60);

    // no shame, ripped STRAIGHT from raylib examples
    Camera3D camera = {};
    camera.position = {0.0f, 10.0f, 10.0f};  // Camera position
    camera.target = {0.0f, 0.0f, 0.0f};      // Camera looking at point
    camera.up = {0.0f, 1.0f, 0.0f};          // Camera up vector (rotation towards target)d
    camera.fovy = 45.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera mode type

    // Editor Selection Setup
    Ray editorSelectionRay {}; // Raycast
    RayCollision editorSelectionRC {}; // Raycast Return Results
    float closestDistance = std::numeric_limits<float>::infinity(); // Distance Check
    Node* SelectedNode {};

    // Gizmos Setup

    // Basic Setup
    Node Root {"Playspace"};

    Node* TestingPart = Root.AddChild("Testing Part", NodeType::Part);

    while (!WindowShouldClose()) {
        BeginDrawing();

        const float dt = GetFrameTime();
        const Vector2 mousePosition = GetMousePosition();
        bool attemptSelectionRay {false};
        closestDistance = std::numeric_limits<float>::infinity();

        ClearBackground(RAYWHITE);
        BeginMode3D(camera);

        if (IsKeyPressed(KEY_E)) { if (SelectedNode != nullptr) SelectedNode->AdjustScale(1.5);};
        if (IsKeyPressed(KEY_F)) { if (SelectedNode != nullptr) SelectedNode->AdjustScale(.75);};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (!editorSelectionRC.hit) {
                SelectedNode = nullptr;
                editorSelectionRay = GetScreenToWorldRay(mousePosition, camera);
                attemptSelectionRay = true;
            } else {
                editorSelectionRC.hit = false;
            }
        }

        // Checking Gizmos before Scene Objects
        if (attemptSelectionRay) {

        }

        for (auto& object : getAllNodes(&Root)) {

            if (attemptSelectionRay) {
                // Get Object Bounds
                BoundingBox bounds {
                    Vector3 {
                        object->GetPosition().x - object->GetScale().x / 2.f,
                        object->GetPosition().y - object->GetScale().y / 2.f,
                        object->GetPosition().z - object->GetScale().z / 2.f
                    },
                    Vector3 {
                        object->GetPosition().x + object->GetScale().x / 2.f,
                        object->GetPosition().y + object->GetScale().y / 2.f,
                        object->GetPosition().z + object->GetScale().z / 2.f
                    }
                };

                editorSelectionRC = GetRayCollisionBox(editorSelectionRay, bounds);

                if (editorSelectionRC.hit && editorSelectionRC.distance < closestDistance) {
                    SelectedNode = object;
                    closestDistance = editorSelectionRC.distance;
                    editorSelectionRC.hit = false;
                    std::cout << "Selected New Node!" << std::endl;

                    // Cancel rest of loop as selected object found
                    // attemptSelectionRay = false;
                }
            }

            if (object->GetNodeType() == NodeType::Part) {
                Vec3 Scale = object->GetScale();
                Vec3 Position = object->GetPosition();
                DrawCube(Vector3 {Position.x, Position.y, Position.z},Scale.x, Scale.y, Scale.z, LIGHTGRAY);
                if (SelectedNode == object) {
                    DrawCubeWires({Position.x, Position.y, Position.z}, Scale.x, Scale.y, Scale.z, BLUE);

                    // Gizmos - Movement
                    DrawCube({Position.x + 2, Position.y, Position.z}, 2, .25, .25, RED); // Right Side X
                }
            }

            if (object->getInGCQueue()) {
                destroySelectedNode(object);
            }
        }

        // Stop raycast check attempts
        attemptSelectionRay = false;

        DrawGrid(10, 1.0f);

        EndMode3D();
        EndDrawing();
    }

    CloseWindow();

    // bool running {true};
    // Node* SelectedNode {&Root};
    //
    // while (running) {
    //     std::string input;
    //     if (!std::getline(std::cin, input)) {
    //         break;
    //     }
    //
    //     std::istringstream commandStream(input);
    //
    //     std::string command;
    //     commandStream >> command;
    //
    //     if (command == "quit") {
    //         running = false;
    //     } else if (command == "create") {
    //         std::string secondParam;
    //         commandStream >> secondParam;
    //
    //         SelectedNode->AddChild(secondParam, NodeType::Part);
    //     } else if (command == "list") {
    //         SelectedNode->PrintChildren();
    //     } else if (command == "info") {
    //         SelectedNode->listInformation();
    //     } else if (command == "select") {
    //         std::string secondParam;
    //         commandStream >> secondParam;
    //
    //         Node* sel = SelectedNode->FindChild(secondParam);
    //
    //         if (sel != nullptr) {
    //             SelectedNode = sel;
    //             std::cout << "Selected " << secondParam << std::endl;
    //         } else {
    //             std::cout << "Could not find child named " << secondParam << std::endl;
    //         }
    //     } else if (command == "destroy") {
    //         destroySelectedNode(SelectedNode);
    //         std::cout << "Destroyed Node" << std::endl;
    //     } else if (command == "return") {
    //         if (SelectedNode->GetParent() != nullptr) {
    //             SelectedNode = SelectedNode->GetParent();
    //         } else {
    //             std::cout << "Node is an orphan" << std::endl;
    //         }
    //     } else if (command == "move") {
    //         float coord;
    //
    //         Vec3 temp {};
    //         // X
    //         commandStream >> coord;
    //         temp.x = coord;
    //         // Y
    //         commandStream >> coord;
    //         temp.y = coord;
    //         // Z
    //         commandStream >> coord;
    //         temp.z = coord;
    //
    //         SelectedNode->MovePosition(temp);
    //
    //     } else if (command == "help") {
    //         std::cout << "Available Commands:" << std::endl;
    //         std::cout << "create [name] - Creates a child inside the selected node." << std::endl;
    //         std::cout << "list - Lists all children within the selected node." << std::endl;
    //         std::cout << "info - Lists basic overview of selected node." << std::endl;
    //         std::cout << "select [name] - Selects a node inside the current node." << std::endl;
    //         std::cout << "destroy - Destroys the currently selected node." << std::endl;
    //         std::cout << "move [x] [y] [z] - Moves the current node and all descendants by arguments provided." << std::endl;
    //         std::cout << "return - Moves selection to parent" << std::endl;
    //         std::cout << "quit - Exit Terminal" << std::endl;
    //     }
    //     else {
    //         std::cout << "Invalid Command, run 'help' to see available commands." << std::endl;
    //     }
    // }
}


