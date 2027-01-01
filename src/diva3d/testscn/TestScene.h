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

 #pragma once
 #include "Renderer.h"
 #include "Primitive.h"
 #include "Material.h"
 #include <memory>

 namespace Diva3D
 {
    class TestScene
    {
    public:
        TestScene();

        bool Initialize(int viewportWidth, int viewportHeight);
        void Update(float deltaTime);
        void Render();
        void Shutdown();
        bool IsInitialized() const;

        Camera& GetCamera();

        MaterialLibrary materialLibrary;

        unsigned int cubeMaterial;
        unsigned int floorMaterial;
    private:
        Renderer renderer;
        Camera camera;

        std::shared_ptr<Mesh> cube;
        std::shared_ptr<Mesh> floor;

        GPUObject cubeGPU;
        GPUObject floorGPU;

        float elaspedTime;
        
        int width;
        int height;

        bool initialized;
    };
 }