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