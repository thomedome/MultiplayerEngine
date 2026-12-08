#include <iostream>
#include <limits>

#include "raylib.h"
#include "config.h"

#include "Headers/Classes/Node.h"

// General warning to ye who reading this
// I made a Vec3 Data Type before importing raylib which has a Vector3 struct already
// And I made node architecture surrounding the Vec3
// And I also cannot be bothered to refactor this until at least later.
// I know, I'm a dunce.
// Sue me.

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

bool intersectHorizontalPlane(Ray ray, float planeY, Vector3& hit)
{
    if (std::abs(ray.direction.y) < 0.0001f) { // Check if ray is parallel to the plane
        return false;
    }

    float t = (planeY - ray.position.y) / ray.direction.y;

    if (t < 0.f)
    {
        return false; // Intersection is behind the ray
    }

    hit = {
        ray.position.x + ray.direction.x * t,
        planeY,
        ray.position.z + ray.direction.z * t
    };

    return true;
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
    bool isInteractingWithGizmo {false};

    bool draggingX {false};
    Vector3 dragStartPosition {};
    Vector3 dragStartHit {};
    float dragPlaneY = 0.f;

    BoundingBox PositiveXMovementBounds { // placeholder data till gizmos actually created and called
        Vector3 {
            9999999,
            9999999,
            9999999
        },
        Vector3 {
            9999999,
            9999999,
            9999999
        }
    };

    // Basic Setup
    Node Root {"Playspace"};

    Node* TestingPart = Root.AddChild("Testing Part", NodeType::Part);

    while (!WindowShouldClose()) {
        BeginDrawing();

        const float dt = GetFrameTime();
        const Vector2 mousePosition = GetMousePosition();
        bool attemptSelectionRay {false};
        closestDistance = std::numeric_limits<float>::infinity();
        bool objectSelectedThisFrame {false};

        ClearBackground(RAYWHITE);
        BeginMode3D(camera);

        if (IsKeyPressed(KEY_E)) { if (SelectedNode != nullptr) SelectedNode->AdjustScale(1.5);};
        if (IsKeyPressed(KEY_F)) { if (SelectedNode != nullptr) SelectedNode->AdjustScale(.75);};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            editorSelectionRay = GetScreenToWorldRay(mousePosition, camera);

            draggingX = false;
            isInteractingWithGizmo = false;

            if (SelectedNode != nullptr)
            {
                RayCollision gizmoHit = GetRayCollisionBox(editorSelectionRay, PositiveXMovementBounds);

                if (gizmoHit.hit)
                {
                    Vec3 position = SelectedNode->GetPosition();

                    dragStartPosition = {position.x, position.y, position.z};
                    dragPlaneY = position.y;

                    draggingX = intersectHorizontalPlane(editorSelectionRay, dragPlaneY, dragStartHit);

                    isInteractingWithGizmo = draggingX;
                }
            }

            attemptSelectionRay = !isInteractingWithGizmo;
        }

        // If LMB was released this frame
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && isInteractingWithGizmo) {
            draggingX = false;
            isInteractingWithGizmo = false;
        }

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
                    std::cout << "Selected New Node!" << std::endl;

                    // Cancel rest of loop as selected object found
                    // attemptSelectionRay = false;
                }
            }

            // Drawing all Parts
            if (object->GetNodeType() == NodeType::Part) {
                Vec3 Scale = object->GetScale();
                Vec3 Position = object->GetPosition();
                DrawCube(Vector3 {Position.x, Position.y, Position.z},Scale.x, Scale.y, Scale.z, LIGHTGRAY);

                if (SelectedNode == object) {
                    DrawCubeWires({Position.x, Position.y, Position.z}, Scale.x, Scale.y, Scale.z, BLUE); // Highlight

                    // Gizmos - Movement

                    Vector3 posXPosition {Position.x + 2.f, Position.y, Position.z};

                    if (draggingX) {
                        DrawCube(posXPosition, MovementGizmoLong, MovementGizmoShort, MovementGizmoShort, MAROON); // Right Side X
                    } else {
                        DrawCube(posXPosition, MovementGizmoLong, MovementGizmoShort, MovementGizmoShort, RED); // Right Side X
                    }

                    PositiveXMovementBounds = {
                        Vector3 {
                            posXPosition.x - MovementGizmoLong / 2.f,
                            posXPosition.y - MovementGizmoShort / 2.f,
                            posXPosition.z - MovementGizmoShort / 2.f
                        },
                        Vector3 {
                            posXPosition.x + MovementGizmoLong / 2.f,
                            posXPosition.y + MovementGizmoShort / 2.f,
                            posXPosition.z + MovementGizmoShort / 2.f
                        }
                    };
                }
            }

            // Garbage Collection

            if (object->getInGCQueue()) {
                destroySelectedNode(object);
            }
        }

        if (!objectSelectedThisFrame && attemptSelectionRay) { SelectedNode = nullptr; } // Clear after confirming no objects clicked this frame

        // Stop raycast check attempts
        attemptSelectionRay = false;

        if (draggingX && SelectedNode != nullptr) {
            Ray planarMovementRay {GetScreenToWorldRay(mousePosition, camera)};
            Vector3 currentHit {};

            if (intersectHorizontalPlane(planarMovementRay, dragPlaneY, currentHit)) {
                float desiredXMovement = dragStartPosition.x + currentHit.x - dragStartHit.x;
                float trueMovementX = desiredXMovement - SelectedNode->GetPosition().x;

                SelectedNode->MovePosition({trueMovementX, 0, 0});
            }
        }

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


