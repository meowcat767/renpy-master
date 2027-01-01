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
#include "Camera.h"
#include "Mesh.h"
#include "Image.h"
#include "Texture.h"

#include <SDL3/SDL_opengl.h>

#include <unordered_map>
#include <cstdint>

namespace Diva3D
{

struct GPUVertex
{
    float position[3];
    float normal[3];
    float uv[2];
    float color[4];
};

struct GPUObject
{
    GLuint vao;
    GLuint vbo;
    GLuint ebo;

    GLsizei indexCount;

    GPUObject()
        : vao(0), vbo(0), ebo(0), indexCount(0)
    {
    }
};

struct GLFunctions
{
    PFNGLGENVERTEXARRAYSPROC GenVertexArrays;
    PFNGLBINDVERTEXARRAYPROC BindVertexArray;
    PFNGLDELETEVERTEXARRAYSPROC DeleteVertexArrays;

    PFNGLGENBUFFERSPROC GenBuffers;
    PFNGLBINDBUFFERPROC BindBuffer;
    PFNGLBUFFERDATAPROC BufferData;
    PFNGLDELETEBUFFERSPROC DeleteBuffers;

    PFNGLCREATESHADERPROC CreateShader;
    PFNGLSHADERSOURCEPROC ShaderSource;
    PFNGLCOMPILESHADERPROC CompileShader;
    PFNGLGETSHADERIVPROC GetShaderiv;
    PFNGLGETSHADERINFOLOGPROC GetShaderInfoLog;
    PFNGLDELETESHADERPROC DeleteShader;

    PFNGLCREATEPROGRAMPROC CreateProgram;
    PFNGLATTACHSHADERPROC AttachShader;
    PFNGLLINKPROGRAMPROC LinkProgram;
    PFNGLGETPROGRAMIVPROC GetProgramiv;
    PFNGLGETPROGRAMINFOLOGPROC GetProgramInfoLog;
    PFNGLUSEPROGRAMPROC UseProgram;
    PFNGLDELETEPROGRAMPROC DeleteProgram;

    PFNGLGETUNIFORMLOCATIONPROC GetUniformLocation;
    PFNGLUNIFORMMATRIX4FVPROC UniformMatrix4fv;
    PFNGLUNIFORM3FPROC Uniform3f;
    PFNGLUNIFORM1FPROC Uniform1f;

    PFNGLENABLEVERTEXATTRIBARRAYPROC EnableVertexAttribArray;
    PFNGLVERTEXATTRIBPOINTERPROC VertexAttribPointer;

    PFNGLDRAWELEMENTSPROC DrawElements;

    PFNGLACTIVETEXTUREPROC ActiveTexture;

    PFNGLEENABLEPROC Enable;
    PFNGLDISABLEPROC Disable;
    PFNGLDEPTHFUNCPROC DepthFunc;
    PFNGLBCULLFACEPROC CullFace;

    PFNGLUNIFORM1IPROC Uniform1i;
    PFNGLUNIFORM1FPROC Uniform1f;
    PFNGLUNIFORM3FPROC Uniform3f;
    PFNGLUNIFORM4FPROC Uniform4f;

    PFNGLGENTEXTURESPROC GenTextures;
    PFNGLDELETETEXTURESPROC DeleteTextures;
    PFNGLBINDTEXTUREPROC BindTexture;
    PFNGLTEXIMAGE2DPROC TexImage2D;
    PFNGLTEXPARAMETERIPROC TexParameteri;
    PFNGLPIXELSTOREIPROC PixelStorei;

    bool Load();
};

class Renderer
{
public:
    Renderer();
    ~Renderer();

    bool Initialize();

    void Shutdown();

    bool IsInitialized() const;

    void SetViewport(
        int x,
        int y,
        int width,
        int height);

    void SetClearColor(
        float r,
        float g,
        float b,
        float a = 1.0f);

    void Clear();

    void BeginScene(const Camera& camera);
    void EndScene();

    bool UploadMesh(
        const Mesh& mesh,
        GPUObject& object);

    void ReleaseMesh(GPUObject& object);

    void DrawMesh(
        const Mesh& mesh,
        GPUObject& object);
    
    void SetMaterial(const Material& material);

private:
    GLFunctions gl;

    GLuint shaderProgram;

    GLint modelLocation;
    GLint viewLocation;
    GLint projectionLocation;
    GLint lightLocation;

    Matrix4 viewMatrix;
    Matrix4 projectionMatrix;

    bool initialized;
    bool sceneActive;

    float clearColor[4];

    GLuint CompileShader(
        GLenum type,
        const char* source);

    bool CreateShaderProgram();

    Matrix4 GetModelMatrix(
        const Mesh& mesh) const;

    void SetMatrix(
        GLint location,
        const Matrix4& matrix);
};

}
