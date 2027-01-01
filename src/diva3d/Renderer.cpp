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


#include "Renderer.h"

#include <cstring>
#include <cmath>
#include <cstddef>

#include<SDL3/SDL.h>

namespace Diva3D
{

bool GLFunctions::Load()
{
#define LOAD_GL(name) \
    name = reinterpret_cast<decltype(name)>( \
        SDL_GL_GetProcAddress("gl" #name)); \
    if (!name) return false;

    LOAD_GL(GenVertexArrays)
    LOAD_GL(BindVertexArray)
    LOAD_GL(DeleteVertexArrays)

    LOAD_GL(GenBuffers)
    LOAD_GL(BindBuffer)
    LOAD_GL(BufferData)
    LOAD_GL(DeleteBuffers)

    LOAD_GL(CreateShader)
    LOAD_GL(ShaderSource)
    LOAD_GL(CompileShader)
    LOAD_GL(GetShaderiv)
    LOAD_GL(GetShaderInfoLog)
    LOAD_GL(DeleteShader)

    LOAD_GL(CreateProgram)
    LOAD_GL(AttachShader)
    LOAD_GL(LinkProgram)
    LOAD_GL(GetProgramiv)
    LOAD_GL(GetProgramInfoLog)
    LOAD_GL(UseProgram)
    LOAD_GL(DeleteProgram)

    LOAD_GL(GetUniformLocation)
    LOAD_GL(UniformMatrix4fv)
    LOAD_GL(Uniform3f)
    LOAD_GL(Uniform1f)

    LOAD_GL(EnableVertexAttribArray)
    LOAD_GL(VertexAttribPointer)

    LOAD_GL(DrawElements)

    LOAD_GL(ActiveTexture)

    LOAD_GL(Enable)
    LOAD_GL(Disable)
    LOAD_GL(DepthFunc)
    LOAD_GL(CullFace)
    
    LOAD_GL(Uniform1i)
    LOAD_GL(Uniform1f)
    LOAD_GL(Uniform3f)
    LOAD_GL(Uniform4f)

    LOAD_GL(GenTextures)
    LOAD_GL(DeleteTextures)
    LOAD_GL(BindTexture)
    LOAD_GL(TexImage2D)
    LOAD_GL(TexParameteri)
    LOAD_GL(PixelStorei)

#undef LOAD_GL

    return true;
}

Renderer::Renderer()
    : shaderProgram(0),
      modelLocation(-1),
      viewLocation(-1),
      projectionLocation(-1),
      lightLocation(-1),
      initialized(false),
      sceneActive(false)
{
    clearColor[0] = 0.05f;
    clearColor[1] = 0.05f;
    clearColor[2] = 0.08f;
    clearColor[3] = 1.0f;
}

Renderer::~Renderer()
{
    Shutdown();
}

bool Renderer::Initialize()
{
    if (initialized)
        return true;

    if (!gl.Load())
        return false;

    if (!CreateShaderProgram())
        return false;

    modelLocation =
        gl.GetUniformLocation(shaderProgram, "uModel");

    viewLocation =
        gl.GetUniformLocation(shaderProgram, "uView");

    projectionLocation =
        gl.GetUniformLocation(shaderProgram, "uProjection");

    lightLocation =
        gl.GetUniformLocation(shaderProgram, "uLightDirection");

    gl.UseProgram(0);

    initialized = true;

    return true;
}

void Renderer::Shutdown()
{
    if (!initialized)
        return;

    gl.UseProgram(0);

    if (shaderProgram)
    {
        gl.DeleteProgram(shaderProgram);
        shaderProgram = 0;
    }

    initialized = false;
    sceneActive = false;
}

bool Renderer::IsInitialized() const
{
    return initialized;
}

void Renderer::SetViewport(
    int x,
    int y,
    int width,
    int height)
{
    if (width <= 0 || height <= 0)
        return;

    glViewport(x, y, width, height);
}

void Renderer::SetClearColor(
    float r,
    float g,
    float b,
    float a)
{
    clearColor[0] = r;
    clearColor[1] = g;
    clearColor[2] = b;
    clearColor[3] = a;
}

void Renderer::Clear()
{
    glClearColor(
        clearColor[0],
        clearColor[1],
        clearColor[2],
        clearColor[3]);

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT);
}

void Renderer::BeginScene(const Camera& camera)
{
    if (!initialized)
        return;

    viewMatrix = camera.GetViewMatrix();
    projectionMatrix = camera.GetProjectionMatrix();

    gl.Enable(GL_DEPTH_TEST);
    gl.DepthFunc(GL_LESS);

    gl.Enable(GL_CULL_FACE);
    gl.CullFace(GL_BACK);

    gl.UseProgram(shaderProgram);

    SetMatrix(viewLocation, viewMatrix);
    SetMatrix(projectionLocation, projectionMatrix);

    if (lightLocation >= 0)
    {
        gl.Uniform3f(
            lightLocation,
            -0.4f,
            -1.0f,
            -0.3f);
    }

    sceneActive = true;
}

void Renderer::EndScene()
{
    if (!sceneActive)
        return;

    gl.BindVertexArray(0);
    gl.BindBuffer(GL_ARRAY_BUFFER, 0);
    gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    gl.UseProgram(0);

    sceneActive = false;
}

bool Renderer::UploadMesh(
    const Mesh& mesh,
    GPUObject& object)
{
    if (!initialized || !mesh.IsValid())
        return false;

    ReleaseMesh(object);

    std::vector<GPUVertex> gpuVertices;

    gpuVertices.reserve(mesh.GetVertices().size());

    for (const Vertex& vertex : mesh.GetVertices())
    {
        GPUVertex gpu{};

        gpu.position[0] = vertex.position.x;
        gpu.position[1] = vertex.position.y;
        gpu.position[2] = vertex.position.z;

        gpu.normal[0] = vertex.normal.x;
        gpu.normal[1] = vertex.normal.y;
        gpu.normal[2] = vertex.normal.z;

        gpu.uv[0] = vertex.uv.x;
        gpu.uv[1] = vertex.uv.y;

        gpu.color[0] = vertex.color.r;
        gpu.color[1] = vertex.color.g;
        gpu.color[2] = vertex.color.b;
        gpu.color[3] = vertex.color.a;

        gpuVertices.push_back(gpu);
    }

    gl.GenVertexArrays(1, &object.vao);
    gl.GenBuffers(1, &object.vbo);
    gl.GenBuffers(1, &object.ebo);

    gl.BindVertexArray(object.vao);

    gl.BindBuffer(GL_ARRAY_BUFFER, object.vbo);

    gl.BufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            gpuVertices.size() * sizeof(GPUVertex)),
        gpuVertices.data(),
        GL_STATIC_DRAW);

    gl.BindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        object.ebo);

    gl.BufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            mesh.GetIndices().size() * sizeof(uint32_t)),
        mesh.GetIndices().data(),
        GL_STATIC_DRAW);

    gl.EnableVertexAttribArray(0);

    gl.VertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        sizeof(GPUVertex),
        reinterpret_cast<void*>(
            offsetof(GPUVertex, position)));

    gl.EnableVertexAttribArray(1);

    gl.VertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        sizeof(GPUVertex),
        reinterpret_cast<void*>(
            offsetof(GPUVertex, normal)));

    gl.EnableVertexAttribArray(2);

    gl.VertexAttribPointer(
        2, 2, GL_FLOAT, GL_FALSE,
        sizeof(GPUVertex),
        reinterpret_cast<void*>(
            offsetof(GPUVertex, uv)));

    gl.EnableVertexAttribArray(3);

    gl.VertexAttribPointer(
        3, 4, GL_FLOAT, GL_FALSE,
        sizeof(GPUVertex),
        reinterpret_cast<void*>(
            offsetof(GPUVertex, color)));

    gl.BindVertexArray(0);

    object.indexCount =
        static_cast<GLsizei>(mesh.GetIndexCount());

    return true;
}

void Renderer::ReleaseMesh(GPUObject& object)
{
    if (object.vao)
        gl.DeleteVertexArrays(1, &object.vao);

    if (object.vbo)
        gl.DeleteBuffers(1, &object.vbo);

    if (object.ebo)
        gl.DeleteBuffers(1, &object.ebo);

    object = GPUObject();
}

void Renderer::DrawMesh(
    const Mesh& mesh,
    GPUObject& object)
{
    if (!initialized || !sceneActive)
        return;

    if (!object.vao || object.indexCount <= 0)
        return;

    Matrix4 model = GetModelMatrix(mesh);

    SetMatrix(modelLocation, model);

    gl.BindVertexArray(object.vao);

    gl.DrawElements(
        GL_TRIANGLES,
        object.indexCount,
        GL_UNSIGNED_INT,
        nullptr);
}

Matrix4 Renderer::GetModelMatrix(
    const Mesh& mesh) const
{
    Vector3 position = mesh.GetPosition();
    Vector3 rotation = mesh.GetRotation();
    Vector3 scale = mesh.GetScale();

    float rx = DegreesToRadians(rotation.x);
    float ry = DegreesToRadians(rotation.y);
    float rz = DegreesToRadians(rotation.z);

    float cx = std::cos(rx);
    float sx = std::sin(rx);

    float cy = std::cos(ry);
    float sy = std::sin(ry);

    float cz = std::cos(rz);
    float sz = std::sin(rz);

    Matrix4 model;

    // Euler rotation: Rz * Ry * Rx.
    model.m[0] = cz * cy * scale.x;
    model.m[1] = sz * cy * scale.x;
    model.m[2] = -sy * scale.x;

    model.m[4] =
        (cz * sy * sx - sz * cx) * scale.y;

    model.m[5] =
        (sz * sy * sx + cz * cx) * scale.y;

    model.m[6] =
        cy * sx * scale.y;

    model.m[8] =
        (cz * sy * cx + sz * sx) * scale.z;

    model.m[9] =
        (sz * sy * cx - cz * sx) * scale.z;

    model.m[10] =
        cy * cx * scale.z;

    model.m[12] = position.x;
    model.m[13] = position.y;
    model.m[14] = position.z;

    model.m[15] = 1.0f;

    return model;
}

void Renderer::SetMatrix(
    GLint location,
    const Matrix4& matrix)
{
    if (location < 0)
        return;

    gl.UniformMatrix4fv(
        location,
        1,
        GL_FALSE,
        matrix.m);
}

GLuint Renderer::CompileShader(
    GLenum type,
    const char* source)
{
    GLuint shader = gl.CreateShader(type);

    gl.ShaderSource(
        shader,
        1,
        &source,
        nullptr);

    gl.CompileShader(shader);

    GLint success = GL_FALSE;

    gl.GetShaderiv(
        shader,
        GL_COMPILE_STATUS,
        &success);

    if (!success)
    {
        char log[2048] = {};

        gl.GetShaderInfoLog(
            shader,
            sizeof(log),
            nullptr,
            log);

        SDL_Log("Diva3D shader compilation failed: %s", log);

        gl.DeleteShader(shader);

        return 0;
    }

    return shader;
}

bool Renderer::CreateShaderProgram()
{
    const char* vertexSource = R"(
        #version 330 core

        layout(location = 0) in vec3 aPosition;
        layout(location = 1) in vec3 aNormal;
        layout(location = 2) in vec2 aUV;
        layout(location = 3) in vec4 aColor;

        uniform mat4 uModel;
        uniform mat4 uView;
        uniform mat4 uProjection;

        out vec3 vNormal;
        out vec2 vUV;
        out vec4 vColor;

        void main()
        {
            vec4 worldPosition = uModel * vec4(aPosition, 1.0);

            gl_Position =
                uProjection * uView * worldPosition;

            vNormal = mat3(uModel) * aNormal;
            vUV = aUV;
            vColor = aColor;
        }
    )";

    const char* fragmentSource = R"(

#version 330 core

in vec3 vNormal;
in vec2 vUV;
in vec4 vColor;
in vec3 vWorldPosition;

out vec4 FragColor;

uniform vec3 uLightDirection;
uniform vec3 uCameraPosition;

uniform vec4 uBaseColor;
uniform vec4 uAmbientColor;
uniform vec4 uSpecularColor;
uniform vec4 uEmissiveColor;

uniform float uShininess;
uniform float uOpacity;

uniform int uLightingEnabled;

void main()
{
    vec3 normal = normalize(vNormal);

    vec4 surfaceColor = uBaseColor * vColor;

    vec3 result = surfaceColor.rgb;

    if (uLightingEnabled != 0)
    {
        vec3 lightDirection = normalize(-uLightDirection);

        float diffuseStrength =
            max(dot(normal, lightDirection), 0.0);

        vec3 ambient =
            uAmbientColor.rgb * surfaceColor.rgb;

        vec3 diffuse =
            surfaceColor.rgb * diffuseStrength;

        vec3 viewDirection =
            normalize(uCameraPosition - vWorldPosition);

        vec3 reflectDirection =
            reflect(-lightDirection, normal);

        float specularStrength =
            pow(
                max(dot(viewDirection, reflectDirection), 0.0),
                max(uShininess, 1.0)
            );

        vec3 specular =
            uSpecularColor.rgb * specularStrength;

        result = ambient + diffuse + specular;
    }

    result += uEmissiveColor.rgb;

    FragColor = vec4(
        result,
        surfaceColor.a * uOpacity
    );
}

)";

    GLuint vertexShader =
        CompileShader(GL_VERTEX_SHADER, vertexSource);

    if (!vertexShader)
        return false;

    GLuint fragmentShader =
        CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (!fragmentShader)
    {
        gl.DeleteShader(vertexShader);
        return false;
    }

    shaderProgram = gl.CreateProgram();

    gl.AttachShader(shaderProgram, vertexShader);
    gl.AttachShader(shaderProgram, fragmentShader);

    gl.LinkProgram(shaderProgram);

    GLint success = GL_FALSE;

    gl.GetProgramiv(
        shaderProgram,
        GL_LINK_STATUS,
        &success);

    gl.DeleteShader(vertexShader);
    gl.DeleteShader(fragmentShader);

    if (!success)
    {
        char log[2048] = {};

        gl.GetProgramInfoLog(
            shaderProgram,
            sizeof(log),
            nullptr,
            log);

        SDL_Log("Diva3D shader linking failed: %s", log);

        gl.DeleteProgram(shaderProgram);
        shaderProgram = 0;

        return false;
    }

    return true;
}

void Renderer::SetMaterial(const Material& material)
{
    if (!initialized || shaderProgram == 0)
        return;

    gl.UseProgram(shaderProgram);

    gl.Uniform4f(
        gl.GetUniformLocation(shaderProgram, "uBaseColor"),
        material.baseColor.r,
        material.baseColor.g,
        material.baseColor.b,
        material.baseColor.a
    );

    gl.Uniform4f(
        gl.GetUniformLocation(shaderProgram, "uAmbientColor"),
        material.ambientColor.r,
        material.ambientColor.g,
        material.ambientColor.b,
        material.ambientColor.a
    );

    gl.Uniform4f(
        gl.GetUniformLocation(shaderProgram, "uSpecularColor"),
        material.specularColor.r,
        material.specularColor.g,
        material.specularColor.b,
        material.specularColor.a
    );

    gl.Uniform4f(
        gl.GetUniformLocation(shaderProgram, "uEmissiveColor"),
        material.emissiveColor.r,
        material.emissiveColor.g,
        material.emissiveColor.b,
        material.emissiveColor.a
    );

    gl.Uniform1f(
        gl.GetUniformLocation(shaderProgram, "uShininess"),
        material.shininess
    );

    gl.Uniform1f(
        gl.GetUniformLocation(shaderProgram, "uOpacity"),
        material.opacity
    );

    gl.Uniform1i(
        gl.GetUniformLocation(shaderProgram, "uLightingEnabled"),
        material.lightingEnabled ? 1 : 0
    );
}

}
