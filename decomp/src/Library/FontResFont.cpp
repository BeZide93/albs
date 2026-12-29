#include "Library/FontResFont.hpp"
#include "Types.hpp"

void* nw::font::ResFont::removeResource()
{
    if (mTexture.mName != 0) mTexture.mName = 0;
    void* resource = mResource;
    mResource = NULL;
    mFontInfo = NULL;
    mKerningTable = NULL;
    return resource;
}

nw::font::ResFont::ResFont()
{

}

nw::font::ResFont::~ResFont()
{
    void* resource = mResource;
    if (resource) removeResource();
}
