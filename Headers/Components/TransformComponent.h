//
// Created by win11 on 03/12/2026.
//

#ifndef UNTITLED1_TRANSFORMCOMPONENT_H
#define UNTITLED1_TRANSFORMCOMPONENT_H
#include "../DataTypes/Vec3.h"

struct TransformComponent {
    Vec3 Position {0, 0, 0};
    Vec3 Rotation {0, 0, 0};
    Vec3 Scale {1, 1, 1};
};

#endif //UNTITLED1_TRANSFORMCOMPONENT_H
