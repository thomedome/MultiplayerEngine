//
// Created by win11 on 14/12/2026.
//

#include "../HierarchyPanel.h"
#define RAYGUI_IMPLEMENTATION
#include <iostream>

#include "raygui.h"

void HierarchyPanel::Draw(Node &root, Node*& selected) {
    int row = 0;
    DrawNode(root, selected, 0, row);
}

void HierarchyPanel::DrawNode(Node &node, Node*& selected, int depth, int& row) {
    
    const int previousColour = GuiGetStyle(BUTTON, BASE_COLOR_NORMAL);
    const bool isSelected = (selected == &node);

    if (isSelected) {
        GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(SKYBLUE));
    }

    if (GuiButton({bounds.x + (depth * 16), bounds.y + (row * 16), bounds.width + (depth * 16), 15}, node.Name.c_str())) {
        selected = &node;
    }

    GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, previousColour);

    row++;
    for (const auto &child : node.GetChildren()) {
        DrawNode(*child, selected, depth + 1, row);
    }
}