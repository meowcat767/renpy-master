/*
 Copyright (c) 2027 nullptr developments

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


#include "Primitive.h"

namespace Diva3D
{

std::shared_ptr<Mesh> Primitive::CreateCube(
    float width,
    float height,
    float depth)
{
    std::shared_ptr<Mesh> mesh = std::make_shared<Mesh>();

    const float x = width * 0.5f;
    const float y = height * 0.5f;
    const float z = depth * 0.5f;

    struct Face
    {
        Vector3 normal;
        Vector3 corners[4];
        Color4 color;
    };

    const Face faces[6] =
    {
        // Front
        {
            Vector3(0, 0, 1),
            {
                Vector3(-x,-y, z),
                Vector3( x,-y, z),
                Vector3( x, y, z),
                Vector3(-x, y, z)
            },
            Color4(1, 0.2f, 0.2f)
        },

        // Back
        {
            Vector3(0, 0,-1),
            {
                Vector3( x,-y,-z),
                Vector3(-x,-y,-z),
                Vector3(-x, y,-z),
                Vector3( x, y,-z)
            },
            Color4(0.2f, 1, 0.2f)
        },

        // Right
        {
            Vector3(1, 0, 0),
            {
                Vector3(x,-y, z),
                Vector3(x,-y,-z),
                Vector3(x, y,-z),
                Vector3(x, y, z)
            },
            Color4(0.2f, 0.4f, 1)
        },

        // Left
        {
            Vector3(-1, 0, 0),
            {
                Vector3(-x,-y,-z),
                Vector3(-x,-y, z),
                Vector3(-x, y, z),
                Vector3(-x, y,-z)
            },
            Color4(1, 1, 0.2f)
        },

        // Top
        {
            Vector3(0, 1, 0),
            {
                Vector3(-x,y, z),
                Vector3( x,y, z),
                Vector3( x,y,-z),
                Vector3(-x,y,-z)
            },
            Color4(1, 0.2f, 1)
        },

        // Bottom
        {
            Vector3(0,-1, 0),
            {
                Vector3(-x,-y,-z),
                Vector3( x,-y,-z),
                Vector3( x,-y, z),
                Vector3(-x,-y, z)
            },
            Color4(0.2f, 1, 1)
        }
    };

    const Vector2 uvs[4] =
    {
        Vector2(0, 0),
        Vector2(1, 0),
        Vector2(1, 1),
        Vector2(0, 1)
    };

    for (uint32_t face = 0; face < 6; ++face)
    {
        uint32_t base = mesh->GetVertexCount();

        for (uint32_t vertex = 0; vertex < 4; ++vertex)
        {
            mesh->AddVertex(Vertex(
                faces[face].corners[vertex],
                faces[face].normal,
                uvs[vertex],
                faces[face].color
            ));
        }

        // Winding is counter-clockwise when viewed externally.
        mesh->AddTriangle(base, base + 1, base + 2);
        mesh->AddTriangle(base, base + 2, base + 3);
    }

    mesh->AddSubMesh(SubMesh(0, 36, 0));

    return mesh;
}

std::shared_ptr<Mesh> Primitive::CreatePlane(
    float width,
    float depth)
{
    std::shared_ptr<Mesh> mesh = std::make_shared<Mesh>();

    float x = width * 0.5f;
    float z = depth * 0.5f;

    Vector3 normal(0, 1, 0);

    mesh->AddVertex(Vertex(
        Vector3(-x, 0, -z), normal,
        Vector2(0, 0), Color4(1, 1, 1)));

    mesh->AddVertex(Vertex(
        Vector3(-x, 0, z), normal,
        Vector2(0, 1), Color4(1, 1, 1)));

    mesh->AddVertex(Vertex(
        Vector3(x, 0, z), normal,
        Vector2(1, 1), Color4(1, 1, 1)));

    mesh->AddVertex(Vertex(
        Vector3(x, 0, -z), normal,
        Vector2(1, 0), Color4(1, 1, 1)));

    mesh->AddTriangle(0, 1, 2);
    mesh->AddTriangle(0, 2, 3);

    mesh->AddSubMesh(SubMesh(0, 6, 0));

    return mesh;
}

}
