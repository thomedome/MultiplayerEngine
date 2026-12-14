//
// Created by win11 on 11/12/2026.
//

#ifndef UNTITLED1_EDITORCAMERA_H
#define UNTITLED1_EDITORCAMERA_H
#include "raylib.h"
#include "../Components/TransformComponent.h"

class EditorCamera {
    TransformComponent transform;
    Camera3D camera {};
    bool isNavigating {false};

    float yaw = 0.f;
    float pitch = 0.f;

    Vector2 lastMousePosition {0.f, 0.f};

    public:
    EditorCamera();

    void Update(float dt, bool mouseInVPBounds);
    Camera3D& GetCamera();
};


#endif //UNTITLED1_EDITORCAMERA_H
