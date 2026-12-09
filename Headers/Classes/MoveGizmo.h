//
// Created by win11 on 08/12/2026.
//

#pragma once

#include "raylib.h"

class Node;

enum class DragAxis {None, X, Y, Z};

struct MoveGizmo
{
    DragAxis axis;

    Vector3 dragStartPosition {};
    Vector3 dragStartHit {};
    float dragPlaneY = 0.f;
    float dragPlaneZ = 0.f;
};

bool TryBeginDrag(MoveGizmo& gizmo, Node* selected, Ray ray);
void UpdateDrag(MoveGizmo& gizmo, Node* selected, const Ray &ray);
void DrawMoveGizmo(const MoveGizmo& gizmo, Node* selected);