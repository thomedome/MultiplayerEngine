//
// Created by win11 on 14/12/2026.
//

#ifndef UNTITLED1_HIERARCHYPANEL_H
#define UNTITLED1_HIERARCHYPANEL_H
#include "Node.h"
#include "raylib.h"
#include "config.h"
#include "../../config.h"


class HierarchyPanel {
    void DrawNode(Node &node, Node *&selected, int depth, int &row);

    Rectangle bounds {GameViewportWidth, 0, (static_cast<float>(GetScreenWidth()) - GameViewportWidth), static_cast<float>(GetScreenHeight())};

public:
    void Draw(Node &root, Node *&selected);
};


#endif //UNTITLED1_HIERARCHYPANEL_H
