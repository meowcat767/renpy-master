/*
 Copyright (c) 2026 nullptr developments

 Permission is hereby granted, free of charge, to any person obtaining a copy of
 this software and associated documentation files (the "Software"), to deal in
 the Software without restriction, including without limitation the rights to
 use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 the Software, and to permit persons to whom the Software is furnished to do so,
 subject to the following conditions:

 The above copyright notice and this permission notice shall be included in all
 copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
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

        void SetTarget(const Vector3& target);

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

    };
}


