#include "Scene.h"
#include "Camera.h"
#include "Mesh.h"
#include "Renderer.h"

namespace Diva3D
{
    Scene::Scene()
    {
    }

    Scene::~Scene()
    {
    }

    void Scene::AddMesh(std::shared_ptr<Mesh> mesh)
    {
        meshes.push_back(mesh);
    }

    void Scene::SetCamera(std::shared_ptr<Camera> camera)
    {
        this->camera = camera;
    }

    Camera* Scene::GetCamera() const
    {
       return camera.get(); 
    }

    const std::vector<std::shared_ptr<Mesh>>& Scene::GetMeshes() const
    {
       return meshes; 
    }

    void Scenes::Update(float deltaTime)
    {
        for (auto& mesh : meshes)
        {
            mesh->Update(deltaTime); 
        }
    }

    void Scenes::Render(Renderer& renderer)
    {
        if (!camera)
            return;

        renderer.BeginScene(*camera);
        
        for (auto& mesh : meshes) 
        {
            renderer.DrawMesh(*mesh)
        }
    }
}