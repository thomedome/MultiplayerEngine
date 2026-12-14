#include <iostream>
#include <limits>

#include "raylib.h"
#include "Headers/Classes/Source/raygui.h"
#include "config.h"
#include "lua.h"
#include "Headers/Classes/EditorCamera.h"
#include "Headers/Classes/HierarchyPanel.h"

#include "Headers/Classes/Node.h"
#include "Headers/Classes/MoveGizmo.h"
#include "Headers/Classes/Script.h"
#include "Headers/Classes/ScriptService.h"

// General warning to ye who reading this
// I made a Vec3 Data Type before importing raylib which has a Vector3 struct already
// And I made node architecture surrounding the Vec3
// And I also cannot be bothered to refactor this until at least later.
// I know, I'm a dunce.
// Sue me.

static void recursiveGetNodes(Node* node, std::vector<Node*>& result) {
    if (node == nullptr) {
        return;
    }

    for (const auto& child : node->GetChildren()) {
        result.push_back(child.get());
        recursiveGetNodes(child.get(), result);
    }
}

static void destroySelectedNode(Node*& SelectedNode) {
    if (!SelectedNode || !SelectedNode->GetParent()) return; // Don't delete root

    auto& siblings = SelectedNode->GetParent()->GetChildren();

    std::erase_if(siblings, [SelectedNode](const std::unique_ptr<Node>& child) {
        return child.get() == SelectedNode;
    });
}

static Ray getViewportRelativeRay(const Vector2& mousePosition, const Camera3D& camera) {
    Ray ray = GetScreenToWorldRayEx(mousePosition, camera, GameViewportWidth, GameViewportHeight);
    return ray;
}

static std::vector<Node*> getAllNodes(Node* root) {
    std::vector<Node*> result;
    recursiveGetNodes(root, result);
    return result;
}

int main() {
    InitWindow(ViewportWidth, ViewportHeight, "thomedome's game engine");
    SetTargetFPS(60);

    RenderTexture2D GameViewport = LoadRenderTexture(GameViewportWidth, GameViewportHeight);

    EditorCamera editorCamera {};

    // Editor Selection Setup
    Ray editorSelectionRay {}; // Raycast
    RayCollision editorSelectionRC {}; // Raycast Return Results
    float closestDistance = std::numeric_limits<float>::infinity(); // Distance Check
    Node* SelectedNode {};
    Rectangle playspaceViewportBounds {
        0.f, 0.f, static_cast<float>(GameViewportWidth), static_cast<float>(GameViewportHeight)
    };

    // Gizmos Setup
    MoveGizmo MovementGizmo {};

    // Basic Setup
    Node Root {"Playspace", {0, 0, 0}, nullptr, NodeType::Container};
    HierarchyPanel HP {};
    Node* TestingPart = Root.AddChild("Testing Part 1", NodeType::Part);

    Node* ScriptTest = TestingPart->AddChild("Script", NodeType::Script);
    ScriptService scripts;
    scripts.Test();

    while (!WindowShouldClose()) {

        const float dt = GetFrameTime();
        const Vector2 mousePosition = GetMousePosition();
        Vector2 viewportRelativeMousePosition {mousePosition.x - playspaceViewportBounds.x, mousePosition.y - playspaceViewportBounds.y};
        bool attemptSelectionRay {false};
        closestDistance = std::numeric_limits<float>::infinity();
        bool objectSelectedThisFrame {false};
        bool mouseInVPBounds {CheckCollisionPointRec(mousePosition, playspaceViewportBounds)};

        editorCamera.Update(dt, mouseInVPBounds);

        BeginTextureMode(GameViewport);

        Camera3D camera = editorCamera.GetCamera();

        ClearBackground(RAYWHITE);
        BeginMode3D(camera);

        if (IsKeyPressed(KEY_E)) { if (SelectedNode != nullptr) SelectedNode->AdjustScale(1.5);};
        if (IsKeyPressed(KEY_F)) { if (SelectedNode != nullptr) SelectedNode->AdjustScale(.75);};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouseInVPBounds) {
            editorSelectionRay = getViewportRelativeRay(mousePosition, camera);
            attemptSelectionRay = !TryBeginDrag(MovementGizmo, SelectedNode, editorSelectionRay);
        }

        UpdateDrag(MovementGizmo, SelectedNode, getViewportRelativeRay(mousePosition, camera));

        for (auto& object : getAllNodes(&Root)) {

            // Selection Ray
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
                    objectSelectedThisFrame = true;

                }
            }

            // Drawing all Parts
            if (object->GetNodeType() == NodeType::Part) {
                Vec3 Scale = object->GetScale();
                Vec3 Position = object->GetPosition();
                DrawCube(Vector3 {Position.x, Position.y, Position.z},Scale.x, Scale.y, Scale.z, LIGHTGRAY);

                if (SelectedNode == object) {
                    DrawCubeWires({Position.x, Position.y, Position.z}, Scale.x, Scale.y, Scale.z, BLUE); // Highlight
                }
            }

            // Garbage Collection

            if (object->getInGCQueue()) {
                destroySelectedNode(object);
            }
        }

        if (!objectSelectedThisFrame && attemptSelectionRay) { SelectedNode = nullptr; } // Clear after confirming no objects clicked this frame

        DrawMoveGizmo(MovementGizmo, SelectedNode);

        // Stop raycast check attempts
        attemptSelectionRay = false;

        DrawGrid(1000, 1.0f);

        EndMode3D();
        EndTextureMode();

        BeginDrawing();
        Rectangle source = {0, 0, static_cast<float>(GameViewport.texture.width), -static_cast<float>(GameViewport.texture.height)};
        Rectangle dest = {0, 0, static_cast<float>(GameViewportWidth), static_cast<float>(GameViewportHeight)};
        DrawTexturePro(GameViewport.texture, source, dest, {0, 0}, 0.0f, WHITE);
        EndDrawing();

        HP.Draw(Root, SelectedNode);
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


