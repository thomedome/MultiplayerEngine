//
// Created by win11 on 08/12/2026.
//

#include "../MoveGizmo.h"

#include "../Node.h"
#include "../../../config.h"

#include <cmath>
#include <iostream>

namespace {
    Vector3 GetHandlePosition(Node* selected, DragAxis axis) {
        const Vec3 position = selected->GetPosition();
        switch (axis) {
            case DragAxis::X:
                return {position.x + 2.f, position.y, position.z};
                break;
            case DragAxis::Z:
                return {position.x, position.y, position.z + 2.f};
                break;
            case DragAxis::Y:
                return {position.x, position.y + 2.f, position.z};
                break;
            default:
                return {position.x, position.y, position.z + 2.f};
        }

    }

    BoundingBox GetHandleBounds(Node* selected, DragAxis axis) {
        const Vector3 position = GetHandlePosition(selected, axis);

        const float halfLength = MovementGizmoLong / 2.f;
        const float halfWidth = MovementGizmoShort / 2.f;

        const Vector3 halfSize {
            axis == DragAxis::X ? halfLength : halfWidth,
            axis == DragAxis::Y ? halfLength : halfWidth,
            axis == DragAxis::Z ? halfLength : halfWidth
        };

        return {
            {
                position.x - halfSize.x,
                position.y - halfSize.y,
                position.z - halfSize.z
            },
            {
                position.x + halfSize.x,
                position.y + halfSize.y,
                position.z + halfSize.z
            }
        };
    }

    bool IntersectHorizontalPlane(Ray ray, float planeY, Vector3& hit) {
        if (std::abs(ray.direction.y) < 0.0001f) {
            return false;
        }

        const float t = (planeY - ray.position.y) / ray.direction.y;

        if (t < 0.f) {
            return false;
        }

        hit = {
            ray.position.x + ray.direction.x * t,
            planeY,
            ray.position.z + ray.direction.z * t
        };

        return true;
    }

    bool IntersectVerticalPlane(Ray ray, float planeZ, Vector3& hit) {
        if (std::abs(ray.direction.z) < 0.0001f) {
            return false;
        }

        const float t = (planeZ - ray.position.z) / ray.direction.z;

        if (t < 0.f) {
            return false;
        }

        hit = {
            ray.position.x + ray.direction.x * t,
            ray.position.y + ray.direction.y * t,
            planeZ
        };

        return true;
    }
}

bool TryBeginDrag(MoveGizmo& gizmo, Node* selected, Ray ray) {
    gizmo.axis = DragAxis::None;

    if (selected == nullptr) {return false;}

    const RayCollision hitX = GetRayCollisionBox(ray, GetHandleBounds(selected, DragAxis::X));
    const RayCollision hitZ = GetRayCollisionBox(ray, GetHandleBounds(selected, DragAxis::Z));
    const RayCollision hitY = GetRayCollisionBox(ray, GetHandleBounds(selected, DragAxis::Y));

    DragAxis clickedAxis = DragAxis::None;

    if (hitX.hit && (!hitZ.hit || hitZ.distance <= hitX.distance)) {
        clickedAxis = DragAxis::X;
    } else if (hitZ.hit) {
        clickedAxis = DragAxis::Z;
    } else if (hitY.hit) {
        clickedAxis = DragAxis::Y;
    }

    if (clickedAxis == DragAxis::None) {
        return false;
    }

    const Vec3 position = selected->GetPosition();

    gizmo.dragStartPosition = {position.x, position.y, position.z};
    gizmo.dragPlaneY = position.y;
    gizmo.dragPlaneZ = position.z;

    if (!IntersectHorizontalPlane(ray, gizmo.dragPlaneY, gizmo.dragStartHit)) {
        gizmo.axis = DragAxis::None;
    } else if (!IntersectVerticalPlane(ray, gizmo.dragPlaneZ, gizmo.dragStartHit)) {
        gizmo.axis = DragAxis::None;
    }

    gizmo.axis = clickedAxis;
    return true;
}

void UpdateDrag(MoveGizmo& gizmo, Node* selected, const Ray &ray) {
    if (selected == nullptr || !IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        gizmo.axis = DragAxis::None;
        return;
    }

    if (gizmo.axis == DragAxis::None) {return;}

    Vector3 currentHit {};

    switch (gizmo.axis) {
        case DragAxis::X: {
            if (!IntersectHorizontalPlane(ray, gizmo.dragPlaneY, gizmo.dragStartHit)) {
                return;
            }
            break;
        }
        case DragAxis::Z: {
            if (!IntersectHorizontalPlane(ray, gizmo.dragPlaneY, gizmo.dragStartHit)) {
                return;
            }
            break;
        }
        case DragAxis::Y: {
            if (!IntersectVerticalPlane(ray, gizmo.dragPlaneZ, gizmo.dragStartHit)) {
                return;
            }
            break;
        }
        default:
            return;
    }

    // if (!IntersectHorizontalPlane(ray, gizmo.dragPlaneY, gizmo.dragStartHit)) {
    //     return;
    // }

    if (gizmo.axis == DragAxis::X) {
        const float desiredX = gizmo.dragStartPosition.x + currentHit.x - gizmo.dragStartHit.x;
        const float movementX = desiredX - selected->GetPosition().x;

        selected->MovePosition({movementX, 0.f, 0.f});
    } else if (gizmo.axis == DragAxis::Z) {
        const float desiredZ = gizmo.dragStartPosition.z + currentHit.z - gizmo.dragStartHit.z;
        const float movementZ = desiredZ - selected->GetPosition().z;
        std::cout << desiredZ << std::endl;
        selected->MovePosition({0.f, 0.f, movementZ});
    } else if (gizmo.axis == DragAxis::Y) {
        const float desiredY = gizmo.dragStartPosition.y + currentHit.y - gizmo.dragStartHit.y;
        const float movementY = desiredY - selected->GetPosition().y;

        selected->MovePosition({0.f, movementY, 0.f});
    }
}

void DrawMoveGizmo(const MoveGizmo& gizmo, Node* selected) {
    if (selected == nullptr) {return;}

    const Color colourX = (gizmo.axis == DragAxis::X) ? MAROON : RED;
    const Color colourZ = (gizmo.axis == DragAxis::Z) ? DARKBLUE : BLUE;
    const Color colourY = (gizmo.axis == DragAxis::Y) ? DARKGREEN : GREEN;

    DrawCube(GetHandlePosition(selected, DragAxis::X), MovementGizmoLong, MovementGizmoShort, MovementGizmoShort, colourX);
    DrawCube(GetHandlePosition(selected, DragAxis::Z), MovementGizmoShort, MovementGizmoShort, MovementGizmoLong, colourZ);
    DrawCube(GetHandlePosition(selected, DragAxis::Y), MovementGizmoShort, MovementGizmoLong, MovementGizmoShort, colourY);
}