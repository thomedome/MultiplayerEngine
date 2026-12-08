//
// Created by win11 on 03/12/2026.
//

#ifndef UNTITLED1_VEC3_H
#define UNTITLED1_VEC3_H

struct Vec3 {
    float x, y, z;

    Vec3 operator+(const Vec3 &v) const {return {x + v.x, y + v.y, z + v.z};}
    Vec3 operator-(const Vec3 &v) const {return {x - v.x, y - v.y, z - v.z};}
    Vec3 operator*(const float &scale) const {return {x * scale, y * scale, z * scale};}
};

#endif //UNTITLED1_VEC3_H
