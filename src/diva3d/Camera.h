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

#include "Math3D.h"

namespace Diva3D
{
    class Camera
    {
    public:
        Camera();

        void SetPosition(const Vector3& position);
        void SetRotation(const Vector3& rotation);

        void SetTarget(const Vector& target);

        void SetPerspective(float fov, float aspect, float nearPlane, float farPlane);

        void SetAspectRatio(float aspect);

        void Move(const Vector3& offset);
        void Rotate(const Vector3& offset);

        void MoveForward(float distance);
        void MoveRight(float distance);
        void MoveUp(float distance);

        Vector3 GetPosition() const;
        Vector3 GetRotation() const;

        Vector3 GetForward() const;
        Vector3 GetRight() const;
        Vector3 GetUp() const;

        Matrix4 GetViewMatrix() const;
        Matrix4 GetProjectionMatrix() const;
    
    private:
        Vector3 position;
        Vector3 rotation;

        Vector3 target;

        float fov;
        float aspect;
        float nearPlane;
        float farPlane;

        bool useTarget;

        Vector3 CalculateForward() const;
        
    }
}
