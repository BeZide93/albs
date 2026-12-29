#include "Cutscene/DemoSetFlatParamCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetFlatParamCommand::execute(DemoMgr* demoMgr)
{
    s32 paintingIndex = mPaintingIndex;
    f32 textureScale = mTextureScale;
    f32 width = mWidth;
    f32 height = mHeight;
    DemoPainting* painting = demoMgr->mPaintings[safeIndex(paintingIndex, 4)];
    if (painting) {
        f32 textureCenterY = mTextureCenter.y;
        f32 textureCenterZ = mTextureCenter.z;
        painting->mTextureCenter.x = mTextureCenter.x;
        painting->mTextureCenter.y = textureCenterY;
        painting->mTextureCenter.z = textureCenterZ;
        painting->mTextureScale = textureScale;
        painting->mWidth = width;
        painting->mHeight = height;
    }
}
