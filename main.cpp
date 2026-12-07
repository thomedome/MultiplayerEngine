#include <iostream>
#include <sstream>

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

void destroySelectedNode(Node* Root, Node*& SelectedNode) {
    if (!SelectedNode || !SelectedNode->GetParent()) return; // Don't delete root

    auto& siblings = SelectedNode->GetParent()->GetChildren();

    std::erase_if(siblings, [SelectedNode](const std::unique_ptr<Node>& child) {
        return child.get() == SelectedNode;
    });

    SelectedNode = Root;
}

std::vector<Node*> getAllNodes(Node* root) {
    std::vector<Node*> result;
    recursiveGetNodes(root, result);
    return result;
}


int main() {
    Node Root {"Playspace"};

    bool running {true};
    Node* SelectedNode {&Root};

    while (running) {
        std::string input;
        if (!std::getline(std::cin, input)) {
            break;
        }

        std::istringstream commandStream(input);

        std::string command;
        commandStream >> command;

        if (command == "quit") {
            running = false;
        } else if (command == "create") {
            std::string secondParam;
            commandStream >> secondParam;

            SelectedNode->AddChild(secondParam, NodeType::Part);
        } else if (command == "list") {
            SelectedNode->PrintChildren();
        } else if (command == "info") {
            SelectedNode->listInformation();
        } else if (command == "select") {
            std::string secondParam;
            commandStream >> secondParam;

            Node* sel = SelectedNode->FindChild(secondParam);

            if (sel != nullptr) {
                SelectedNode = sel;
                std::cout << "Selected " << secondParam << std::endl;
            } else {
                std::cout << "Could not find child named " << secondParam << std::endl;
            }
        } else if (command == "destroy") {
            destroySelectedNode(&Root, SelectedNode);
            std::cout << "Destroyed Node" << std::endl;
        } else if (command == "return") {
            if (SelectedNode->GetParent() != nullptr) {
                SelectedNode = SelectedNode->GetParent();
            } else {
                std::cout << "Node is an orphan" << std::endl;
            }
        } else if (command == "move") {
            float coord;

            Vec3 temp {};
            // X
            commandStream >> coord;
            temp.x = coord;
            // Y
            commandStream >> coord;
            temp.y = coord;
            // Z
            commandStream >> coord;
            temp.z = coord;

            SelectedNode->MovePosition(temp);

        } else if (command == "help") {
            std::cout << "Available Commands:" << std::endl;
            std::cout << "create [name] - Creates a child inside the selected node." << std::endl;
            std::cout << "list - Lists all children within the selected node." << std::endl;
            std::cout << "info - Lists basic overview of selected node." << std::endl;
            std::cout << "select [name] - Selects a node inside the current node." << std::endl;
            std::cout << "destroy - Destroys the currently selected node." << std::endl;
            std::cout << "move [x] [y] [z] - Moves the current node and all descendants by arguments provided." << std::endl;
            std::cout << "return - Moves selection to parent" << std::endl;
            std::cout << "quit - Exit Terminal" << std::endl;
        }
        else {
            std::cout << "Invalid Command, run 'help' to see available commands." << std::endl;
        }
    }
}


