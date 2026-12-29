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


#pragma once

#include <vector>
#include <memory>

namespace Diva3D
{
    class Camera;
    class Mesh;
    class Renderer;

    class Scene
    {
        public:
            Scene();
            ~Scene();

            void AddMesh(std::shared_ptr<Mesh> mesh);
            void SetCamera(std::shared_ptr(Camera) camera);

            Camera* GetCamera() const;

            const std::vector<std::shared_ptr<Mesh>>& GetMeshes() const;

            void Update(float deltaTime);
            void Render(Renderer& renderer);
        
            private:
                std::vector<std::shared_ptr<Mesh>> meshes;
                std::shared_ptr<Camera> camera;
    };
}