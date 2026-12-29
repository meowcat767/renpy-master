/*
 Copyright (c) 2026 nullptr developments

 This program is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program. If not, see <https://www.gnu.org/licenses/>.
 */


#pragma once

#include <cmath>
#include <algorithm>

namespace Diva3D
{

constexpr float PI = 3.14159265358979323846f;

inline float DegreesToRadians(float degrees)
{
    return degrees * (PI / 180.0f);
}

inline float RadiansToDegrees(float radians)
{
    return radians * (180.0f / PI);
}

struct Vector3
{
    float x, y, z;

    Vector3() : x(0), y(0), z(0) {}

    Vector3(float x, float y, float z)
        : x(x), y(y), z(z)
    {
    }

    Vector3 operator+(const Vector3& v) const
    {
        return Vector3(x + v.x, y + v.y, z + v.z);
    }

    Vector3 operator-(const Vector3& v) const
    {
        return Vector3(x - v.x, y - v.y, z - v.z);
    }

    Vector3 operator*(float s) const
    {
        return Vector3(x * s, y * s, z * s);
    }

    Vector3 operator/(float s) const
    {
        return Vector3(x / s, y / s, z / s);
    }

    Vector3& operator+=(const Vector3& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    float LengthSquared() const
    {
        return x*x + y*y + z*z;
    }

    float Length() const
    {
        return std::sqrt(LengthSquared());
    }

    Vector3 Normalized() const
    {
        float length = Length();

        if (length <= 0.000001f)
            return Vector3();

        return *this / length;
    }

    static float Dot(const Vector3& a, const Vector3& b)
    {
        return a.x*b.x + a.y*b.y + a.z*b.z;
    }

    static Vector3 Cross(const Vector3& a, const Vector3& b)
    {
        return Vector3(
            a.y*b.z - a.z*b.y,
            a.z*b.x - a.x*b.z,
            a.x*b.y - a.y*b.x
        );
    }
};

struct Matrix4
{
    // Column-major storage, compatible with OpenGL.
    float m[16];

    Matrix4()
    {
        Identity();
    }

    void Identity()
    {
        for (int i = 0; i < 16; ++i)
            m[i] = 0.0f;

        m[0] = 1.0f;
        m[5] = 1.0f;
        m[10] = 1.0f;
        m[15] = 1.0f;
    }

    static Matrix4 Perspective(
        float fovDegrees,
        float aspect,
        float nearPlane,
        float farPlane)
    {
        Matrix4 result;

        for (int i = 0; i < 16; ++i)
            result.m[i] = 0.0f;

        float f = 1.0f /
            std::tan(DegreesToRadians(fovDegrees) * 0.5f);

        result.m[0] = f / aspect;
        result.m[5] = f;

        result.m[10] =
            (farPlane + nearPlane) /
            (nearPlane - farPlane);

        result.m[11] = -1.0f;

        result.m[14] =
            (2.0f * farPlane * nearPlane) /
            (nearPlane - farPlane);

        return result;
    }

    static Matrix4 LookAt(
        const Vector3& eye,
        const Vector3& target,
        const Vector3& up)
    {
        Vector3 forward = (target - eye).Normalized();
        Vector3 right = Vector3::Cross(forward, up).Normalized();
        Vector3 actualUp = Vector3::Cross(right, forward);

        Matrix4 result;

        result.m[0] = right.x;
        result.m[1] = actualUp.x;
        result.m[2] = -forward.x;

        result.m[4] = right.y;
        result.m[5] = actualUp.y;
        result.m[6] = -forward.y;

        result.m[8] = right.z;
        result.m[9] = actualUp.z;
        result.m[10] = -forward.z;

        result.m[12] = -Vector3::Dot(right, eye);
        result.m[13] = -Vector3::Dot(actualUp, eye);
        result.m[14] = Vector3::Dot(forward, eye);

        result.m[15] = 1.0f;

        return result;
    }
};

}
