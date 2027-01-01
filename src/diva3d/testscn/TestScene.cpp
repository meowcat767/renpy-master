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

 #include "TestScene.h"

 namespace Diva3D
 {
    TestScene::TestScene()
        : elaspedTime(0.0f),
            width(0),
            height(0),
            initialized(false)
    {}

    bool TestScene::Initialize(int viewportWidth, int viewportHeight)
    {
        if (initialized)
            return true;
        
        if (viewportWidth <= 0 || viewportHeight <= 0)
            return false;

        width = viewportWidth;
        height = viewportHeight;

        if !(renderer.Initialize())
            return false;
        
        renderer.SetViewport(0, 0, width, height);
        renderer.SetClearColor(0.035f, 0.045f, 0.075f, 1.0f);

        camera.SetPosition(Vector3(0, 1.5f, 5.0f));
        camera.SetTarget(Vector3(0.0f, 0.0f, 0.0f));

        camera.SetPerspective(60.0f, static_cast<float>(width) / static_cast<float>(height), 0.1f, 100.0f);

        cube = Primitive::CreateCube(1.5f, 1.5f, 1.5f);
        floor = Primitive::CreatePlane(12.0f, 12.0f);

        Material cubeMat;
        cubeMat.name = "Cube";
        cubeMat.baseColor = Color4(0.85f, 0.25f, 0.15f, 1.0f);
        cubeMat.ambientColor = Color4(0.12f, 0.04f, 0.03f, 1.0f);
        cubeMat.specularColor = Color4(0.8f, 0.8f, 0.8f, 1.0f);
        cubeMat.shininess = 64.0f;

        cubeMaterial = materialLibrary.Add(cubeMat);

        Material floorMat;
        floorMat.name = "Floor";
        floorMat.baseColor = Color4(0.25f, 0.3f, 0.4f, 1.0f);
        floorMat.ambientColor = Color4(0.08f, 0.08f, 0.1f, 1.0f);
        floorMat.specularColor = Color4(0.1f, 0.1f, 0.1f, 1.0f);
        floorMat.shininess = 8.0f;

floorMaterial = materialLibrary.Add(floorMat);

        floor->SetPosition(Vector3(0.0f, -1.0f, 0.0f));

        if (!renderer.UploadMesh(*cube, cubeGPU))
        {
            Shutdown();
            return false;
        }

        if (!renderer.UploadMesh(*floor, floorGPU))
        {
            Shutdown();
            return false;
        }

        initialized = true;
        return true;
    }

    void TestScene::Update(float deltaTime)
    {
        if (!initialized)
            return;

        elaspedTime += deltaTime;

        float rotationSpeed = 30.0f;
        float rotationAngle = rotationSpeed * elaspedTime;

        cube->SetRotation(Vector3(0.0f, rotationAngle, 0.0f));
    }

    void TestScene::Render()
    {
        if (!initialized)
            return;

        renderer.Clear();

        renderer.BeginScene(camera);

        renderer.DrawMesh(*floor, floorGPU);
        renderer.DrawMesh(*cube, cubeGPU);

        renderer.SetMaterial(*materialLibrary.Get(floorMaterial));
        renderer.DrawMesh(*floor, floorGPU);

        renderer.SetMaterial(*materialLibrary.Get(cubeMaterial));
        renderer.DrawMesh(*cube, cubeGPU);

        renderer.EndScene();
    }

    void TestScene::Shutdown()
    {
        if (!initialized)
            return;

        renderer.ReleaseMesh(cubeGPU);
        renderer.ReleaseMesh(floorGPU);

        cube.reset();
        floor.reset();

        renderer.Shutdown();

        initialized = false;
    }

    bool TestScene::IsInitialized() const
    {
        return initialized;
    }

    Camera& TestScene::GetCamera()
    {
        return camera;
    }
 }