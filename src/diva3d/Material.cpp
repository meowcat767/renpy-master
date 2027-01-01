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

 #include "Material.h"
 #include <utility>

namespace Diva3D
{
    MaterialLibrary::MaterialLibrary()
    {}

    unsigned int MaterialLibrary::Add(const Material& material)
    {
        materials.push_back(material);
        return static_cast<unsigned int>(materials.size() - 1);
    }

    unsigned int MaterialLibrary::Add(Material&& material)
    {
        materials.push_back(std::move(material));
        return static_cast<unsigned int>(materials.size() - 1);
    }

    Material* MaterialLibrary::Get(unsigned int index)
    {
        if (index >= materials.size())
            return nullptr;

        return &materials[index];
    }

    const Material* MaterialLibrary::Get(unsigned int index) const
    {
        if (index >= materials.size())
            return nullptr;

        return &materials[index];
    }

    Material* MaterialLibrary::Find(const std::string& name)
    {
        for (Material& material : materials)
        {
            if (material.name == name)
                return &material;
        }

        return nullptr;
    }

    const Material* MaterialLibrary::Find(const std::string& name) const
    {
        for (const Material& material : materials)
        {
            if (material.name == name)
                return &material;
        }

        return nullptr;
    }

    void MaterialLibrary::Clear()
    {
        materials.clear();
    }

    unsigned int MaterialLibrary::GetCount() const
    {
        return static_cast<unsigned int>(materials.size());
    }
}