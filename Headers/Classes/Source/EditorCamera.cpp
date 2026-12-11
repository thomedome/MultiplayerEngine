//
// Created by win11 on 11/12/2026.
//

#include "../EditorCamera.h"

#include <algorithm>
#include <iostream>
#include <cmath>

#include "raylib.h"
#include "../../../config.h"

void EditorCamera::Update(const float dt) {
    const bool wantsToNavigate = IsWindowFocused() && IsMouseButtonDown(MOUSE_BUTTON_RIGHT);

    if (wantsToNavigate != isNavigating) {
        isNavigating = wantsToNavigate;

        if (isNavigating) {
            DisableCursor();
            return;
        }

        EnableCursor();
    }

    if (!isNavigating) {
        return;
    }

    // Cam Panning
    const Vector2 mouseDelta = GetMouseDelta();

    yaw += mouseDelta.x * mouseSensitivity;
    pitch -= mouseDelta.y * mouseSensitivity;
    pitch = std::clamp(pitch, -89.f * DEG2RAD, 89.f - DEG2RAD);

    float directionX = std::sin(yaw) * std::cos(pitch);
    float directionY = std::sin(pitch);
    float directionZ = -std::cos(yaw) * std::cos(pitch);

    camera.target = Vector3(camera.position.x + directionX, camera.position.y + directionY, camera.position.z + directionZ);


    // Cam Movement

    Vector3 cameraForward {directionX, directionY, directionZ};

    if (IsKeyDown(KEY_W)) {
        camera.position.x += cameraForward.x * editorCamMoveSpeed * dt;
        camera.position.y += cameraForward.y * editorCamMoveSpeed * dt;
        camera.position.z += cameraForward.z * editorCamMoveSpeed * dt;
    }

    if (IsKeyDown(KEY_S)) {
        camera.position.x -= cameraForward.x * editorCamMoveSpeed * dt;
        camera.position.y -= cameraForward.y * editorCamMoveSpeed * dt;
        camera.position.z -= cameraForward.z * editorCamMoveSpeed * dt;
    }
}

EditorCamera::EditorCamera() {
    camera.position = {0.f, 10.f, 10.f};
    camera.target = {0.f, 0.f, 0.f};
    camera.up = {0.f, 1.f, 0.f};
    camera.fovy = 45.f;
    camera.projection = CAMERA_PERSPECTIVE;
}

Camera3D& EditorCamera::GetCamera() {
    return camera;
}
