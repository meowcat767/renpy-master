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

#include "Mesh.h"

#include <string>
#include <vector>
#include <memory>

namespace Diva3D
{
    enum class MaterialBlendMode
    {
        Opaque,
        Transparent,
        Additive
    };

    struct Material
    {
        std::string name;

        Color4 baseColor;
        Color4 ambientColor;
        Color4 specularColor;
        Color4 emissiveColor;

        // lighting
        float shininess;
        float opacity;

        // rendering opts
        bool lightingEnabled;
        bool doubleSided;
        MaterialBlendMode blendMode;

        // texture references
        std::string diffuseTexture;
        std::string normalTexture;
        std::string specularTexture;
        std::string emissiveTexture;

        Material()
            : name("Default"),
              baseColor(1.0f, 1.0f, 1.0f, 1.0f),
              ambientColor(0.15f, 0.15f, 1.0f, 1.0f),
              specularColor(0.25f, 0.25f, 0.25f, 1.0f),
              shininess(32.0f),
              opacity(1.0f),
              lightingEnabled(true),
              doubleSided(false),
              blendMode(MaterialBlendMode::Opaque)
        {
        }

        bool IsTransparent() const
        {
            return blendMode != MaterialBlendMode::Opaque || opacity < 1.0f;
        }

        bool HasDiffuseTexture() const
        {
            return !diffuseTexture.empty();
        }
    };

    class MaterialLibrary
    {
    public:
        MaterialLibrary();

        unsigned int Add(const Material& material);
        unsigned int Add(Material&& material);

        Material* Get(unsigned int index);
        const Material* Get(unsigned int index) const;

        Material* Find(const std::string& name);
        const Material* Find(const std::string& name) const;

        void Clear();

        unsigned int GetCount() const;
    
    
        private:
        std::vector<Material> materials;
    }
}