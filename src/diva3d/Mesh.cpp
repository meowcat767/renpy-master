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


#include "Mesh.h"

#include <algorithm>

namespace Diva3D
{

void BoundingBox::Reset()
{
    min = Vector3();
    max = Vector3();
    valid = false;
}

void BoundingBox::Expand(const Vector3& point)
{
    if (!valid)
    {
        min = point;
        max = point;
        valid = true;
        return;
    }

    min.x = std::min(min.x, point.x);
    min.y = std::min(min.y, point.y);
    min.z = std::min(min.z, point.z);

    max.x = std::max(max.x, point.x);
    max.y = std::max(max.y, point.y);
    max.z = std::max(max.z, point.z);
}

Vector3 BoundingBox::GetCenter() const
{
    if (!valid)
        return Vector3();

    return (min + max) * 0.5f;
}

Vector3 BoundingBox::GetSize() const
{
    if (!valid)
        return Vector3();

    return max - min;
}

Mesh::Mesh()
    : position(0.0f, 0.0f, 0.0f),
      rotation(0.0f, 0.0f, 0.0f),
      scale(1.0f, 1.0f, 1.0f)
{
}

Mesh::~Mesh()
{
}

void Mesh::AddVertex(const Vertex& vertex)
{
    vertices.push_back(vertex);
    bounds.Expand(vertex.position);
}

void Mesh::AddIndex(uint32_t index)
{
    indices.push_back(index);
}

void Mesh::AddTriangle(
    uint32_t a,
    uint32_t b,
    uint32_t c)
{
    indices.push_back(a);
    indices.push_back(b);
    indices.push_back(c);
}

void Mesh::AddSubMesh(const SubMesh& subMesh)
{
    subMeshes.push_back(subMesh);
}

void Mesh::Clear()
{
    vertices.clear();
    indices.clear();
    subMeshes.clear();
    bounds.Reset();
}

void Mesh::RecalculateNormals()
{
    for (auto& vertex : vertices)
        vertex.normal = Vector3(0.0f, 0.0f, 0.0f);

    for (size_t i = 0; i + 2 < indices.size(); i += 3)
    {
        uint32_t i0 = indices[i];
        uint32_t i1 = indices[i + 1];
        uint32_t i2 = indices[i + 2];

        if (i0 >= vertices.size() ||
            i1 >= vertices.size() ||
            i2 >= vertices.size())
        {
            continue;
        }

        const Vector3& p0 = vertices[i0].position;
        const Vector3& p1 = vertices[i1].position;
        const Vector3& p2 = vertices[i2].position;

        Vector3 edge1 = p1 - p0;
        Vector3 edge2 = p2 - p0;

        Vector3 normal =
            Vector3::Cross(edge1, edge2);

        vertices[i0].normal += normal;
        vertices[i1].normal += normal;
        vertices[i2].normal += normal;
    }

    for (auto& vertex : vertices)
    {
        vertex.normal = vertex.normal.Normalized();

        if (vertex.normal.LengthSquared() < 0.000001f)
            vertex.normal = Vector3(0.0f, 1.0f, 0.0f);
    }
}

void Mesh::RecalculateBounds()
{
    bounds.Reset();

    for (const auto& vertex : vertices)
        bounds.Expand(vertex.position);
}

void Mesh::SetPosition(const Vector3& value)
{
    position = value;
}

void Mesh::SetRotation(const Vector3& value)
{
    rotation = value;
}

void Mesh::SetScale(const Vector3& value)
{
    scale = value;
}

Vector3 Mesh::GetPosition() const
{
    return position;
}

Vector3 Mesh::GetRotation() const
{
    return rotation;
}

Vector3 Mesh::GetScale() const
{
    return scale;
}

const std::vector<Vertex>& Mesh::GetVertices() const
{
    return vertices;
}

const std::vector<uint32_t>& Mesh::GetIndices() const
{
    return indices;
}

const std::vector<SubMesh>& Mesh::GetSubMeshes() const
{
    return subMeshes;
}

const BoundingBox& Mesh::GetBounds() const
{
    return bounds;
}

uint32_t Mesh::GetVertexCount() const
{
    return static_cast<uint32_t>(vertices.size());
}

uint32_t Mesh::GetIndexCount() const
{
    return static_cast<uint32_t>(indices.size());
}

uint32_t Mesh::GetTriangleCount() const
{
    return static_cast<uint32_t>(indices.size() / 3);
}

bool Mesh::IsValid() const
{
    if (vertices.empty() || indices.empty())
        return false;

    if (indices.size() % 3 != 0)
        return false;

    for (uint32_t index : indices)
    {
        if (index >= vertices.size())
            return false;
    }

    return true;
}

void Mesh::Update(float deltaTime)
{
    (void)deltaTime;
}

}
