#include "Gfx/FadeDepthDrawable.hpp"

#include "Actor/ActorModel.hpp"
#include "Gfx/FadeBlendDrawable.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool FadeDepthDrawable::draw(s32 pass, CommandWriter* writer)
{
    u32* nextBlock;
    if (pass != 0 && (!MeshDrawable::isDrawnIn(pass) || mIsDepthWriteOff || !(mModel->mDrawAlpha > 0.0f))) return false;
    if (bits(mModel->mDrawAlpha) == 0x3F800000) {
        applyMaterial(writer, true);
    } else {
        if (!mIsAlphaTestOn) {
            WorldRenderer* worldRenderer = sWorldRenderer;
            writeShader(writer, &worldRenderer->mRenderContext, worldRenderer->mRenderContext.mViewMatrix);
            ActorModel* worldModel = sWorldRenderer->mWorldModel;
            (worldModel->mDrawables.mPtrNum != 0 ? (MeshDrawable*)*worldModel->mDrawables.ptrs() : NULL)->applyMaterial(writer, false);
            drawMesh(writer);
            ActorModel* worldModel2 = sWorldRenderer->mWorldModel;
            worldRenderer->mRenderContext.mLastDrawable = worldModel2->mDrawables.at(0);
            return false;
        }
        u16 materialIndex = mMesh->mMaterialIndex;
        s32 stateOffset = materialIndex * 0x11;
        s32 materialState = (s32)((u8*)mModel->mMaterialStates->mStates + stateOffset * 20);
        u16 stateFlags = field<u16>(materialState, 0x0);
        field<u16>(materialState, 0x0) = stateFlags & ~1;
        applyMaterial(writer, true);
        if ((stateFlags & 1) != 0) field<u16>(materialState, 0x0) |= 1;
        if ((s32)((u32)(stateFlags & 0x100) >> 8) != 0) field<u16>(materialState, 0x0) |= 0x100;
        u32** p = &sWorldRenderer->mDepthCommands;
        u32* depthCommands = *p;
        s32 commandSize = (s32)p[1] << 2;
        if (depthCommands) {
            u32* current = writer->mCurrent;
            u32* padded = padCommands(current, ((s32)((u8*)current + -(s32)writer->mBlockStart) & ~3) + 0x18);
            writer->mCurrent = padded;
            u32* afterCall = writeCommandCall(padded, &nextBlock, depthCommands, commandSize);
            u32* blockSizeAddress = writer->mBlockSizeAddress;
            writer->mCurrent = afterCall;
            if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)afterCall + -(s32)writer->mBlockStart) >> 3;
            u32* current2 = writer->mCurrent;
            s32 nextSizeAddress = (s32)nextBlock;
            s32 firstBlockSize = writer->mFirstBlockSize;
            writer->mBlockStart = current2;
            writer->mBlockSizeAddress = (u32*)nextSizeAddress;
            if (firstBlockSize == 0) writer->mFirstBlockSize = (s32)((u8*)current2 + -(s32)writer->mStart) & ~3;
        }
    }
    drawMesh(writer);
    return true;
}

void FadeDepthDrawable::postUpdate()
{
    FadeBlendDrawable* blendDrawable = mBlendDrawable;
    bool isVisible = mIsVisible;
    if (isVisible) isVisible = true;
    blendDrawable->mIsVisible = isVisible;
}

FadeDepthDrawable::FadeDepthDrawable(ActorModel* model, H3dMesh* mesh)
    : MeshDrawable(model, mesh)
{
    s32 r4;
    u32* r5;
    s32 r6;
    s32 v;
    mBlendDrawable = NULL;
    mIsDepthWriteOff = false;
    ModelData* modelData = mModel->mModelData;
    u16 materialIndex = mMesh->mMaterialIndex;
    bool* isAlphaTestOn = modelData->mIsAlphaTestOn;
    if ((u32)modelData->mAlphaFlagNum > materialIndex) isAlphaTestOn = &isAlphaTestOn[materialIndex];
    mIsAlphaTestOn = *isAlphaTestOn;
    H3dMaterialParams* params = mMaterial->mParams;
    s32 fragmentCommandNum = params->mFragmentCommandNum;
    u32* fragmentCommands = params->mFragmentCommands;
    u32* commandEnd = &fragmentCommands[fragmentCommandNum];
    u32* nextCommand = fragmentCommands;
    if (fragmentCommands == commandEnd) {
        v = r6 & ~0xFF | 0;
    } else {
        u32 fragmentCommands2 = fragmentCommands[1];
        r4 = (u32)r4 >> 16 << 16 | (u16)fragmentCommands2;
        s32 v2 = fragmentCommands2 >> 0x1F;
        s32 v3 = fragmentCommands2 << 4 >> 0x18;
        if (v2 != 0) v2 = 1;
        v = (((r6 & ~0xFF | 1) & ~0xFF00 | fragmentCommands2 << 0xC >> 0x1C << 8 & 0xFF00) & ~0xFF0000 | v3 << 16 & 0xFF0000) & 0xFFFFFF | v2 << 0x18;
        nextCommand = &fragmentCommands[v3 + 2];
        if (nextCommand >= commandEnd) nextCommand = commandEnd;
        r5 = fragmentCommands;
        if (nextCommand != commandEnd) {
            s32 v4 = (s32)((u8*)nextCommand + -(s32)fragmentCommands) * 0x20000000;
            if ((s32)((u32)v4 >> 0x1F) != 0) nextCommand = &nextCommand[1];
        }
    }
    s32 isFound = 0;
    while ((s8)v != 0 && isFound == 0) {
        if ((u16)r4 - 0x100 == 7) {
            isFound = 1;
            if ((s32)(*r5 & 0x1000) == 0) mIsDepthWriteOff = true;
        }
        u32* commandEnd2 = &fragmentCommands[fragmentCommandNum];
        if (nextCommand == commandEnd2) {
            v = v & ~0xFF | 0;
        } else {
            r5 = nextCommand;
            u32 p22 = nextCommand[1];
            r4 = (u32)r4 >> 16 << 16 | (u16)p22;
            s32 v6 = (v & ~0xFF | 1) & ~0xFF00 | p22 << 0xC >> 0x1C << 8 & 0xFF00;
            s32 v7 = p22 >> 0x1F;
            s32 v8 = p22 << 4 >> 0x18;
            u32* p4 = &nextCommand[2];
            if (v7 != 0) v7 = 1;
            nextCommand = &p4[v8];
            if (nextCommand >= commandEnd2) nextCommand = commandEnd2;
            v = (v6 & ~0xFF0000 | v8 << 16 & 0xFF0000) & 0xFFFFFF | v7 << 0x18;
            if (nextCommand != commandEnd2) {
                s32 v9 = (s32)((u8*)nextCommand + -(s32)fragmentCommands) * 0x20000000;
                if ((s32)((u32)v9 >> 0x1F) != 0) nextCommand = &nextCommand[1];
            }
        }
    }
}

bool FadeDepthDrawable::isDrawnIn(s32 pass)
{
    s32 isDrawn;
    if (MeshDrawable::isDrawnIn(pass) && !mIsDepthWriteOff && mModel->mDrawAlpha > 0.0f) {
        isDrawn = 1;
    } else {
        isDrawn = 0;
    }
    return isDrawn;
}
