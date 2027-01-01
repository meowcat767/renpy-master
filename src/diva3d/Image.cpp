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


#include "Image.h"

#include <SDL3/SDL.h>

#include <cstring>

namespace Diva3D
{

Image::Image()
    : width(0),
      height(0)
{
}

bool Image::LoadBMP(const std::string& path)
{
    Clear();

    SDL_Surface* source = SDL_LoadBMP(path.c_str());

    if (!source)
        return false;

    SDL_Surface* converted =
        SDL_ConvertSurface(source, SDL_PIXELFORMAT_RGBA32);

    SDL_DestroySurface(source);

    if (!converted)
        return false;

    bool result = Create(
        static_cast<unsigned int>(converted->w),
        static_cast<unsigned int>(converted->h),
        nullptr
    );

    if (result)
    {
        const unsigned char* sourcePixels =
            static_cast<const unsigned char*>(converted->pixels);

        for (unsigned int y = 0; y < height; ++y)
        {
            const unsigned char* sourceRow =
                sourcePixels + y * converted->pitch;

            unsigned char* destinationRow =
                pixels.data() + y * width * 4;

            std::memcpy(
                destinationRow,
                sourceRow,
                width * 4
            );
        }
    }

    SDL_DestroySurface(converted);

    return result;
}

bool Image::Create(
    unsigned int newWidth,
    unsigned int newHeight,
    const unsigned char* sourcePixels
)
{
    Clear();

    if (newWidth == 0 || newHeight == 0)
        return false;

    width = newWidth;
    height = newHeight;

    pixels.resize(
        static_cast<size_t>(width) * height * 4
    );

    if (sourcePixels)
    {
        std::memcpy(
            pixels.data(),
            sourcePixels,
            pixels.size()
        );
    }

    return true;
}

void Image::Clear()
{
    width = 0;
    height = 0;
    pixels.clear();
}

unsigned int Image::GetWidth() const
{
    return width;
}

unsigned int Image::GetHeight() const
{
    return height;
}

const unsigned char* Image::GetPixels() const
{
    return pixels.empty() ? nullptr : pixels.data();
}

bool Image::IsValid() const
{
    return width > 0 &&
           height > 0 &&
           pixels.size() ==
               static_cast<size_t>(width) * height * 4;
}

}
