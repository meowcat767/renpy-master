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

#include <cstdint>
#include <vector>

namespace Diva3D
{

struct Vector2
{
    float x, y;

    Vector2() : x(0.0f), y(0.0f) {}

    Vector2(float x, float y)
        : x(x), y(y)
    {
    }
};

struct Color4
{
    float r, g, b, a;

    Color4()
        : r(1.0f), g(1.0f), b(1.0f), a(1.0f)
    {
    }

    Color4(float r, float g, float b, float a = 1.0f)
        : r(r), g(g), b(b), a(a)
    {
    }
};

struct Vertex
{
    Vector3 position;
    Vector3 normal;
    Vector2 uv;
    Color4 color;

    Vertex()
        : position(),
          normal(0.0f, 1.0f, 0.0f),
          uv(),
          color()
    {
    }

    Vertex(
        const Vector3& position,
        const Vector3& normal,
        const Vector2& uv,
        const Color4& color)
        : position(position),
          normal(normal),
          uv(uv),
          color(color)
    {
    }
};

struct SubMesh
{
    uint32_t indexStart;
    uint32_t indexCount;
    uint32_t materialIndex;

    SubMesh()
        : indexStart(0),
          indexCount(0),
          materialIndex(0)
    {
    }

    SubMesh(
        uint32_t indexStart,
        uint32_t indexCount,
        uint32_t materialIndex)
        : indexStart(indexStart),
          indexCount(indexCount),
          materialIndex(materialIndex)
    {
    }
};

struct BoundingBox
{
    Vector3 min;
    Vector3 max;
    bool valid;

    BoundingBox()
        : min(),
          max(),
          valid(false)
    {
    }

    void Reset();

    void Expand(const Vector3& point);

    Vector3 GetCenter() const;

    Vector3 GetSize() const;
};

class Mesh
{
public:
    Mesh();
    virtual ~Mesh();

    // Geometry
    void AddVertex(const Vertex& vertex);
    void AddIndex(uint32_t index);
    void AddTriangle(
        uint32_t a,
        uint32_t b,
        uint32_t c);

    void AddSubMesh(const SubMesh& subMesh);

    void Clear();

    // Geometry generation
    void RecalculateNormals();
    void RecalculateBounds();

    // Transform
    void SetPosition(const Vector3& position);
    void SetRotation(const Vector3& rotation);
    void SetScale(const Vector3& scale);

    Vector3 GetPosition() const;
    Vector3 GetRotation() const;
    Vector3 GetScale() const;

    // Geometry access
    const std::vector<Vertex>& GetVertices() const;
    const std::vector<uint32_t>& GetIndices() const;
    const std::vector<SubMesh>& GetSubMeshes() const;

    // Bounds
    const BoundingBox& GetBounds() const;

    // Statistics
    uint32_t GetVertexCount() const;
    uint32_t GetIndexCount() const;
    uint32_t GetTriangleCount() const;

    bool IsValid() const;

    // Animation / scene update hook
    virtual void Update(float deltaTime);

protected:
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    std::vector<SubMesh> subMeshes;

    BoundingBox bounds;

    Vector3 position;
    Vector3 rotation;
    Vector3 scale;
};

}
