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


 #include "Camera.h"

 namespace Diva3D
 {
    Camera::Camera()
        : position(0.0f, 0.0f, 5.0f),
        rotation(0.0f, 0.0f, 0.0f),
        target(0.0f, 0.0f, 0.0f),
        fov(60.0f),
        aspect(16.0f / 9.0f),
        nearPlane(0.0f),
        farPlane(1000.0f),
        useTarget(false)
        {
        }
    
    void Camera::SetPosition(const Vector3& p)
    {
        position = p;
    }

    void Camera::SetRotation(const Vector3& r)
    {
        rotation = r;
        useTarget = false;
    }

    void Camera::SetTarget(const Vector3& t)
    {
        target = t;
        useTarget = false;
    }

    void Camera::SetPerspective(
        float fieldOfView,
        float aspectRatio,
        float nearClip,
        float farClip
    )    
    {
        fov = fieldOfView;
        aspect = aspectRatio;
        nearPlane = nearClip;
        farPlane = farClip;
    }

    void Camera::SetAspectRatio(float value)
    {
        aspect = value;
    }

    void Camera::Move(const Vector3& offset)
    {
        position += offset;

        if (useTarget)
            target += offset;
    }

    void Camera::Rotate(const Vector3& offset)
    {
        rotation += offset;
        useTarget = false;
    }

    Vector3 Camera::CalculateForward() const
    {
        float yaw = DegreesToRadians(rotation.y);
        float pitch = DegreesToRadians(rotation.x);

        return Vector3(
            std::sin(yaw) * std::cos(pitch),
            -std::sin(pitch),
            -std::cos(yaw) * std::cos(pitch)
        ).Normalized();
    }

    Vector3 Camera::GetForward() const
    {
        if (useTarget)
            return (target - position).Normalized();
        
        return CalculateForward();
    }

    Vector3 Camera::GetRight() const
    {
        return Vector3::Cross(
            GetForward(),
            Vector3(0.0f, 1.0f, 0.0f)
        ).Normalized();
    }

    Vector3 Camera::GetUp() const
    {
        return Vector3::Cross(
            GetRight(),
            GetForward()
        ).Normalized();
    }

    Vector3 Camera::MoveForward(float distance)
    {
        Move(GetForward() * distance);
    }

    void Camera::MoveRight(float distance)
    {
        Move(GetRight() * distance);
    }

    void Camera::MoveUp(float distance)
    {
        Move(GetUp() * distance);
    }

    Vector3 Camera::GetPosition() const
    {
        return position;
    }

    Vector3 Camera::GetRotation() const
    {
        return rotation;
    }

    Matrix4 Camera::GetViewMatrix() const
    {
        if (useTarget)
        {
            return Matrix4::LookAt(
                position,
                target,
                Vector3(0.0f, 1.0f, 0.0f)
            );
        }

        return Matrix4::LookAt(
            position,
            position + CalculateForward(),
            Vector3(0.0f, 1.0f, 0.0f)
        );
    }

    Matrix4 Camera::GetProjectionMatrix() const
    {
        return Matrix4::Perspective(
            fov,
            aspect,
            nearPlane,
            farPlane
        );
    }
 }
