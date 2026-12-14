//
// Created by win11 on 11/12/2026.
//

#include "../EditorCamera.h"

#include <algorithm>
#include <iostream>
#include <cmath>

#include "raylib.h"
#include "../../../config.h"

void EditorCamera::Update(const float dt, bool mouseInVPBounds) {
    const bool wantsToNavigate = IsWindowFocused() && IsMouseButtonDown(MOUSE_BUTTON_RIGHT) ;

    if (wantsToNavigate != isNavigating) {
        isNavigating = wantsToNavigate;

        if (isNavigating) {
            const Vector2 mousePosition = GetMousePosition();
            lastMousePosition = mousePosition;
            DisableCursor();
            return;
        }

        EnableCursor();
        SetMousePosition(lastMousePosition.x , lastMousePosition.y);
    }

    if (!isNavigating) {
        return;
    }

    // Cam Panning
    const Vector2 mouseDelta = GetMouseDelta();

    yaw += mouseDelta.x * mouseSensitivity;
    pitch -= mouseDelta.y * mouseSensitivity;
    pitch = std::clamp(pitch, -89.f * DEG2RAD, 89.f * DEG2RAD);

    float directionX = std::sin(yaw) * std::cos(pitch);
    float directionY = std::sin(pitch);
    float directionZ = -std::cos(yaw) * std::cos(pitch);

    // Cam Movement

    Vector3 cameraForward {directionX, directionY, directionZ};
    Vector3 cameraRight {std::cos(yaw), 0.f, std::sin(yaw)};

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

    if (IsKeyDown(KEY_D)) {
        camera.position.x += cameraRight.x * editorCamMoveSpeed * dt;
        camera.position.z += cameraRight.z * editorCamMoveSpeed * dt;
    }

    if (IsKeyDown(KEY_A)) {
        camera.position.x -= cameraRight.x * editorCamMoveSpeed * dt;
        camera.position.z -= cameraRight.z * editorCamMoveSpeed * dt;
    }

    camera.target = Vector3(camera.position.x + directionX, camera.position.y + directionY, camera.position.z + directionZ);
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
