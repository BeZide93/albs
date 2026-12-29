#include "Gfx/FadeBlendDrawable.hpp"

#include "Actor/ActorModel.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/FadeDepthDrawable.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool FadeBlendDrawable::draw(s32 pass, CommandWriter* writer)
{
    u32* nextBlock;
    if (pass != 0 && (!MeshDrawable::isDrawnIn(pass) || mModel->mDrawAlpha <= 0.0f || (!mIsDepthWriteOff && mModel->mDrawAlpha >= 1.0f))) return false;
    WorldRenderer* worldRenderer = sWorldRenderer;
    Drawable* lastDrawable = worldRenderer->mRenderContext.mLastDrawable;
    if (lastDrawable) {
        if (lastDrawable != mDepthDrawable) {
            FadeDepthDrawable* fadeDepthDrawable = sead::DynamicCast<FadeDepthDrawable>(lastDrawable);
            if (!fadeDepthDrawable) goto L4B;
            u16 materialIndex = fadeDepthDrawable->mMesh->mMaterialIndex;
            s32 lastStateOffset = materialIndex * 0x11;
            u16 materialIndex2 = mMesh->mMaterialIndex;
            s32 stateOffset = materialIndex2 * 0x11;
            if ((s32)((u8*)fadeDepthDrawable->mModel->mMaterialStates->mStates + lastStateOffset * 20) != (s32)((u8*)mModel->mMaterialStates->mStates + stateOffset * 20)) goto L4B;
        }
        worldRenderer->mRenderContext.mLastDrawable = NULL;
    }
L4B:;
    applyMaterial(writer, true);
    if (!mIsDepthWriteOff) {
        WorldRenderer* worldRenderer2 = sWorldRenderer;
        if (mIsAlphaTestOn) {
            u32* current = writer->mCurrent;
            *current = 0;
            current[1] = 0x30104;
            writer->mCurrent = &current[2];
        }
        u32* blendCommands = worldRenderer2->mBlendCommands;
        s32 commandSize = worldRenderer2->mBlendCommandNum << 2;
        if (blendCommands) {
            u32* current2 = writer->mCurrent;
            u32* padded = padCommands(current2, ((s32)((u8*)current2 + -(s32)writer->mBlockStart) & ~3) + 0x18);
            writer->mCurrent = padded;
            u32* afterCall = writeCommandCall(padded, &nextBlock, blendCommands, commandSize);
            u32* blockSizeAddress = writer->mBlockSizeAddress;
            writer->mCurrent = afterCall;
            if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)afterCall + -(s32)writer->mBlockStart) >> 3;
            u32* current3 = writer->mCurrent;
            s32 nextSizeAddress = (s32)nextBlock;
            s32 firstBlockSize = writer->mFirstBlockSize;
            writer->mBlockStart = current3;
            writer->mBlockSizeAddress = (u32*)nextSizeAddress;
            if (firstBlockSize == 0) writer->mFirstBlockSize = (s32)((u8*)current3 + -(s32)writer->mStart) & ~3;
        }
        u32* current4 = writer->mCurrent;
        *current4 = toUInt(mModel->mDrawAlpha * 255.0f) << 0x18;
        current4[1] = 0xF0103;
        writer->mCurrent = &current4[2];
    }
    drawMesh(writer);
    return true;
}

bool FadeBlendDrawable::isDrawnIn(s32 pass)
{
    if (!MeshDrawable::isDrawnIn(pass) || mModel->mDrawAlpha <= 0.0f || (!mIsDepthWriteOff && mModel->mDrawAlpha >= 1.0f)) return false;
    return true;
}
