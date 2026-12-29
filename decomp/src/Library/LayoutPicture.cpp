#include "Library/ResPicture.hpp"

#include "Layout/Material.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/MatrixContext.hpp"
#include "Layout/ResControl.hpp"
#include "Library/Layout/ResPane.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutPicture.hpp"
#include "Library/PaneVisitor.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nw::lyt::Picture::accept(nw::lyt::PaneVisitor* visitor)
{
    return visitor->visitPicture(this);
}

void nw::lyt::Picture::setVtxColorElement(s32 index, u8 value)
{
    field<u8>(this, (index & ~3) + (index & 3) + 0xA8) = value;
}

nw::lyt::Picture::Picture(nw::lyt::ResPicture* block, nw::lyt::ResPicture* overrideBlock, nw::lyt::BuildArgSet* args)
    : nw::lyt::Pane((nw::lyt::ResPane*)block, args)
{
    s32 colorDest;
    nw::lyt::BuildResSet* overrideResSet;
    nw::lyt::ResPicture* source = overrideBlock;
    mTexCoords.initialize();
    if (source) {
        overrideResSet = args->mOverrideResSet;
    } else {
        source = block;
        overrideResSet = args->mResSet;
    }
    s32 texCoordNum = source->mTexCoordNum;
    s32 v4 = texCoordNum;
    if ((u32)v4 > 3) texCoordNum = 3;
    s32 v5 = texCoordNum;
    if (v5 != 0) mTexCoords.reserve(v5);
    s32 i = 0;
    do {
        s32 resColor = (s32)((u8*)source + i * 4);
        s32 color = (((field<u8>(resColor, 0x54) | colorDest & ~0xFF) & ~0xFF00 | field<u8>(resColor, 0x55) << 8 & 0xFF00) & ~0xFF0000 | field<u8>(resColor, 0x56) << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(resColor, 0x57) << 0x18;
        colorDest = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(colorDest, 0xA8) = color;
    } while (i < 4);
    if (texCoordNum != 0 && mTexCoords.mCapacity != 0) mTexCoords.copy(&source->mTexCoords[0], texCoordNum);
    nw::lyt::ResBlock* materialList = overrideResSet->mMaterialList;
    nw::lyt::ResMaterial* resMaterial = (nw::lyt::ResMaterial*)((u8*)materialList + field<s32>(materialList, source->mMaterialIndex * 4 + 0xC));
    void* material = nw::lyt::allocateMemory(0xA0, 4);
    if (material) new (material) nw::lyt::Material(resMaterial, overrideResSet);
    mMaterial = (nw::lyt::Material*)material;
}

nw::lyt::Material* nw::lyt::Picture::getMaterial(s32 index)
{
    return index == 0 ? mMaterial : NULL;
}

u8 nw::lyt::Picture::getMaterialNum()
{
    s32 material = (s32)mMaterial;
    if (material != 0) material = 1;
    return material;
}
