/*
 Copyright (c) 2026 nullptr developments

 This program is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program. If not, see <https://www.gnu.org/licenses/>.
 */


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