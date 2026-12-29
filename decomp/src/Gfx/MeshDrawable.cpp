#include "Gfx/MeshDrawable.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CullingMgrUnregister.hpp"
#include "Gfx/DepthRange.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dLutSampler.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/MaterialHookList.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/PartCullerSubmit.hpp"
#include "Gfx/RenderEnvironment.hpp"
#include "Gfx/RenderEnvironmentCamera.hpp"
#include "Gfx/RenderFog.hpp"
#include "Gfx/RenderLightSet.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Vector4f.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Math/CopyMatrix44.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u16 data_0069C6E4[];
extern u16 data_006A8504[];
extern s32 data_006A8510;
extern s32 data_006A8518;
extern u8 data_006A851C[];
extern u16 data_006A854E[];
extern u8 data_006A855A[];
extern u8 data_006A855D[];
extern s32 data_0070BB6C;

bool LightMgr::needsLightLuts(s32 slotIndex)
{
    LightSlot* slot = &mSlots[safeIndex(slotIndex, 0x33)];
    LightSet* lightSet = slot->mLightSet;
    if (lightSet && ((lightSet->mFlags & 4) != 0 || (slot->mUsesEffectLights && mIsEffectLightOff))) return true;
    return false;
}

bool MeshDrawable::draw(s32 pass, CommandWriter* writer)
{
    bool isDrawn;
    if (pass != 0) {
        isDrawn = isDrawnIn(pass);
        if (!isDrawn) return isDrawn;
    }
    applyMaterial(writer, true);
    drawMesh(writer);
    isDrawn = true;
    return isDrawn;
}

// Writes the shader only if the last drawable had another one.
void MeshDrawable::writeShader(CommandWriter* writer, RenderContext* context, sead::Matrix34f* viewMatrix)
{
    u32* sizeAddress;
    u32** commandList;
    sizeAddress = (u32*)viewMatrix;
    ShaderEntry* entry = mShader;
    ShaderBinaryHeader* shaderBinary = context->mShaderBinary;
    H3dShader* shader = mMaterial->mParams->mShader;
    ShaderBinaryHeader* binary = shader->mBinary;
    s16 geometryProgram = shader->mGeometryProgram;
    if (shaderBinary != binary || context->mVertexProgram != shader->mVertexProgram || context->mGeometryProgram != geometryProgram) {
        if (shaderBinary != binary) {
            commandList = &shader->mCommands;
        } else {
            s16 geometryProgram2 = context->mGeometryProgram;
            s32 hasNoGeometryProgram = geometryProgram == -1 ? 1 : 0;
            s32 hadNoGeometryProgram = geometryProgram2 == -1 ? 1 : 0;
            commandList = hasNoGeometryProgram != hadNoGeometryProgram ? &shader->mResetCommands : &shader->mConstantCommands;
        }
        u32* commands = *commandList;
        s32 size = (s32)commandList[1] << 2;
        if (commands) {
            u32* current = writer->mCurrent;
            u32* paddedEnd = padCommands(current, ((s32)((u8*)current + -(s32)writer->mBlockStart) & ~3) + 0x18);
            writer->mCurrent = paddedEnd;
            u32* callEnd = writeCommandCall(paddedEnd, &sizeAddress, commands, size);
            u32* blockSizeAddress = writer->mBlockSizeAddress;
            writer->mCurrent = callEnd;
            if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)callEnd + -(s32)writer->mBlockStart) >> 3;
            u32* blockStart = writer->mCurrent;
            s32 nextSizeAddress = (s32)sizeAddress;
            s32 firstBlockSize = writer->mFirstBlockSize;
            writer->mBlockStart = blockStart;
            writer->mBlockSizeAddress = (u32*)nextSizeAddress;
            if (firstBlockSize == 0) writer->mFirstBlockSize = (s32)((u8*)blockStart + -(s32)writer->mStart) & ~3;
        }
        s32 vertexProgram = (u16)shader->mVertexProgram;
        s32 newGeometryProgram = (u16)shader->mGeometryProgram;
        context->mShaderBinary = shader->mBinary;
        context->mVertexProgram = vertexProgram;
        context->mGeometryProgram = newGeometryProgram;
        u32* command = writer->mCurrent;
        *command = entry->mNormalMatrix.mStart | (s32)0x80000000;
        command[1] = 0xF02C0;
        writeMatrixUniform(&command[2], viewMatrix, 0xBF02C1);
        writer->mCurrent = &command[16];
        command[16] = entry->mGroundColor.mStart | (s32)0x80000000;
        command[17] = (s32)(s32)0x804F02C0;
        (f32&)command[18] = 1.0f;
        (f32&)command[19] = 0.0f;
        (f32&)command[20] = 0.0f;
        command[21] = 0;
        writer->mCurrent = &command[22];
        command[22] = entry->mSkyColor.mStart | (s32)0x80000000;
        command[23] = (s32)(s32)0x804F02C0;
        (f32&)command[24] = 1.0f;
        (f32&)command[25] = 0.0f;
        (f32&)command[26] = 0.0f;
        command[27] = 0;
        writer->mCurrent = &command[28];
        command[28] = entry->mSkyDirection.mStart | (s32)0x80000000;
        command[29] = (s32)(s32)0x804F02C0;
        (f32&)command[30] = 0.0f;
        (f32&)command[31] = 0.0f;
        (f32&)command[32] = 1.0f;
        command[33] = 0;
        writer->mCurrent = &command[34];
    }
}

void MeshDrawable::drawMesh(CommandWriter* writer)
{
    VisibleRuns* runs2;
    VisibleRuns* runs;
    MeshDrawable* last = sead::DynamicCast<MeshDrawable>(sWorldRenderer->mRenderContext.mLastDrawable);
    ShaderEntry* shader = mShader;
    if (!last || last->mModel != mModel) {
        ActorModel* model = mModel;
        if (!model->mUsesBoneMatrix) {
            u32* current = writer->mCurrent;
            *current = shader->mUniversal.mStart | (s32)0x80000000;
            current[1] = 0xF02C0;
            writeMatrixUniform(&current[2], &model->mViewMatrix, 0xBF02C1);
            writer->mCurrent = &current[16];
        } else {
            u32* current2 = writer->mCurrent;
            if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
                sIdentityMtx34.m[0][0] = 1.0f;
                sIdentityMtx34.m[0][1] = 0.0f;
                sIdentityMtx34.m[0][2] = 0.0f;
                sIdentityMtx34.m[0][3] = 0.0f;
                sIdentityMtx34.m[1][0] = 0.0f;
                sIdentityMtx34.m[1][1] = 1.0f;
                sIdentityMtx34.m[1][2] = 0.0f;
                sIdentityMtx34.m[1][3] = 0.0f;
                sIdentityMtx34.m[2][0] = 0.0f;
                sIdentityMtx34.m[2][1] = 0.0f;
                sIdentityMtx34.m[2][2] = 1.0f;
                sIdentityMtx34.m[2][3] = 0.0f;
            }
            *current2 = shader->mWorldMatrix.mStart | (s32)0x80000000;
            current2[1] = 0xF02C0;
            writeMatrixUniform(&current2[2], &sIdentityMtx34, 0xBF02C1);
            writer->mCurrent = &current2[16];
        }
    }
    ActorModel* model2 = mModel;
    s32 isCulledInParts = model2->mFlags & 0x2000000;
    if (model2->mUsesBoneMatrix) {
        if (isCulledInParts == 0) {
            mMesh->drawSkinned(writer, model2->mSkeletonState, &mShader->mUniversal);
            return;
        }
        CullingMgr* sCullingMgr3 = sCullingMgr;
        s32 cullingIndex2 = model2->mCullingIndex;
        s32 partIndex2 = mPartIndex;
        u8 bufferIndex2 = sCullingMgr3->mBufferIndex;
        CullingBuffer* buffer2 = (CullingBuffer*)((u8*)sCullingMgr3 + (s16)bufferIndex2 * (s16)0x1707 * 4 + 0x10);
        if (!buffer2->mParts.mIsDone) buffer2 = &sCullingMgr3->mBuffers[bufferIndex2 * -1 + 1];
        s32 num2 = buffer2->mParts.mNum;
        PartCullingEntry* entry2 = (u32)num2 > (u32)cullingIndex2 ? &buffer2->mParts.mEntries[cullingIndex2] : buffer2->mParts.mEntries;
        if (!entry2->mIsUsed) {
            runs2 = NULL;
        } else {
            runs2 = &((u32)num2 > (u32)cullingIndex2 ? &buffer2->mParts.mEntries[cullingIndex2] : buffer2->mParts.mEntries)->mVisibleRuns.mParts[partIndex2];
        }
        mMesh->drawVisibleRigid(writer, model2->mSkeletonState, runs2, &mShader->mUniversal);
        return;
    }
    if (isCulledInParts == 0) {
        mMesh->draw(writer);
        return;
    }
    CullingMgr* sCullingMgr2 = sCullingMgr;
    s32 cullingIndex = model2->mCullingIndex;
    s32 partIndex = mPartIndex;
    u8 bufferIndex = sCullingMgr2->mBufferIndex;
    CullingBuffer* buffer = (CullingBuffer*)((u8*)sCullingMgr2 + (s16)bufferIndex * (s16)0x1707 * 4 + 0x10);
    if (!buffer->mParts.mIsDone) buffer = &sCullingMgr2->mBuffers[bufferIndex * -1 + 1];
    s32 num = buffer->mParts.mNum;
    PartCullingEntry* entry = (u32)num > (u32)cullingIndex ? &buffer->mParts.mEntries[cullingIndex] : buffer->mParts.mEntries;
    if (!entry->mIsUsed) {
        runs = NULL;
    } else {
        PartCullingEntry* entries = buffer->mParts.mEntries;
        if ((u32)num > (u32)cullingIndex) entries = &entries[cullingIndex];
        runs = &entries->mVisibleRuns.mParts[partIndex];
    }
    mMesh->drawVisible(writer, runs);
}

void MeshDrawable::postUpdate()
{

}

// Writes only what differs from the last drawable's material.
void MeshDrawable::applyMaterial(CommandWriter* writer, bool isWritingShader)
{
    u32* work[13];
    s32 hasChanges;
    s32 lightSetIndex;
    bool needsLuts;
    u32* current;
    H3dMaterial* material = mMaterial;
    RenderContext* renderContext = &sWorldRenderer->mRenderContext;
    u16 materialIndex = mMesh->mMaterialIndex;
    RenderEnvironment* renderEnvironment = renderContext->mEnvironment;
    s32 stateOffset = materialIndex * 0x11;
    H3dMaterialState* state = (H3dMaterialState*)((u8*)mModel->mMaterialStates->mStates + stateOffset * 20);
    if (isWritingShader) writeShader(writer, renderContext, renderContext->mViewMatrix);
    Drawable* lastState = renderContext->mLastDrawable;
    lastState = sead::DynamicCast<MeshDrawable>(lastState);
    Drawable* lastMesh = lastState;
    if (lastMesh) {
        u16 lastMaterialIndex = field<u16>(field<s32>(lastState, 0x90), 0x0);
        s32 lastStateOffset = lastMaterialIndex * 0x11;
        lastState = (Drawable*)(field<s32>(field<s32>(field<s32>(lastState, 0x8C), 0x20), 0x0) + lastStateOffset * 0x14);
    }
    s32 isLit = state->mFlags & 1;
    if (isLit != 0) {
        lightSetIndex = state->mLightSetIndex;
        needsLuts = sLightMgr->needsLightLuts((u16)lightSetIndex);
    } else {
        lightSetIndex = -1;
        needsLuts = false;
    }
    s16 lastLightSetIndex = renderContext->mLightSetIndex;
    work[4] = (u32*)needsLuts;
    u16 flags = state->mFlags;
    work[3] = lastLightSetIndex == lightSetIndex ? (u32*)1 : NULL;
    work[10] = NULL;
    if ((flags & 0xFE00) == 0) {
        bool hasTranslation = state->mTextureMatrices.mHasTranslation;
        if (hasTranslation) {
            work[11] = (u32*)1;
            if ((flags & 16) != 0) goto L56;
        } else {
            work[11] = (u32*)hasTranslation;
            if ((flags & 16) != 0) goto L56;
        }
    } else {
        work[11] = (u32*)1;
        if ((flags & 16) != 0) goto L56;
    }
    current = writer->mCurrent;
    *current = 0;
    current[1] = 0x100E0;
    writer->mCurrent = &current[2];
    goto L66;
L56:;
    renderContext->mFogIndex = material->writeFog(writer, state, renderEnvironment, (u16)renderContext->mFogIndex);
L66:;
    if ((s32)lastState != (s32)state) {
        if (renderContext->mMaterialId == material->mParams->mId && work[3] && (work[11] || !renderContext->mHasMaterialChanges)) {
            if (isLit != 0 && (renderEnvironment->mLightSets[(u16)lightSetIndex].mFlags & 1) != 0) state->mFlags |= 0x100;
            H3dMaterialParams* params = material->mParams;
            u32* calledFragmentCommands = params->mCalledFragmentCommands;
            work[1] = calledFragmentCommands;
            work[5] = (u32*)(params->mFragmentCommandNum << 2);
            if (calledFragmentCommands) {
                u32* current2 = writer->mCurrent;
                u32* paddedEnd = padCommands(current2, ((s32)((u8*)current2 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                writer->mCurrent = paddedEnd;
                u32* callEnd = writeCommandCall(paddedEnd, (u32**)work, work[1], (s32)work[5]);
                u32* blockSizeAddress = writer->mBlockSizeAddress;
                writer->mCurrent = callEnd;
                if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)callEnd + -(s32)writer->mBlockStart) >> 3;
                s32 sizeAddress = (s32)work[0];
                s32 firstBlockSize = writer->mFirstBlockSize;
                writer->mBlockStart = writer->mCurrent;
                writer->mBlockSizeAddress = (u32*)sizeAddress;
                if (firstBlockSize == 0) writer->mFirstBlockSize = (s32)((u8*)writer->mCurrent + -(s32)writer->mStart) & ~3;
            }
            work[1] = material->mTextureCommands;
            s32 textureCommands = (s32)work[1];
            work[5] = (u32*)(material->mTextureCommandNum << 2);
            if (textureCommands != 0) {
                u32* current3 = writer->mCurrent;
                u32* paddedEnd2 = padCommands(current3, ((s32)((u8*)current3 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                writer->mCurrent = paddedEnd2;
                u32* callEnd2 = writeCommandCall(paddedEnd2, (u32**)work, work[1], (s32)work[5]);
                u32* blockSizeAddress2 = writer->mBlockSizeAddress;
                writer->mCurrent = callEnd2;
                if (blockSizeAddress2) *blockSizeAddress2 = (u32)(s32)((u8*)callEnd2 + -(s32)writer->mBlockStart) >> 3;
                s32 sizeAddress2 = (s32)work[0];
                s32 firstBlockSize2 = writer->mFirstBlockSize;
                writer->mBlockStart = writer->mCurrent;
                writer->mBlockSizeAddress = (u32*)sizeAddress2;
                if (firstBlockSize2 == 0) writer->mFirstBlockSize = (s32)((u8*)writer->mCurrent + -(s32)writer->mStart) & ~3;
            }
            work[6] = state->mTexture0Commands;
            s32 texture0Commands = (s32)work[6];
            work[5] = (u32*)(state->mTexture0CommandNum << 2);
            if (texture0Commands != 0) {
                u32* current4 = writer->mCurrent;
                u32* paddedEnd3 = padCommands(current4, ((s32)((u8*)current4 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                writer->mCurrent = paddedEnd3;
                u32* callEnd3 = writeCommandCall(paddedEnd3, (u32**)work, work[6], (s32)work[5]);
                u32* blockSizeAddress3 = writer->mBlockSizeAddress;
                writer->mCurrent = callEnd3;
                if (blockSizeAddress3) *blockSizeAddress3 = (u32)(s32)((u8*)callEnd3 + -(s32)writer->mBlockStart) >> 3;
                s32 sizeAddress3 = (s32)work[0];
                s32 firstBlockSize3 = writer->mFirstBlockSize;
                writer->mBlockStart = writer->mCurrent;
                writer->mBlockSizeAddress = (u32*)sizeAddress3;
                if (firstBlockSize3 == 0) writer->mFirstBlockSize = (s32)((u8*)writer->mCurrent + -(s32)writer->mStart) & ~3;
            }
            work[5] = state->mTexture1Commands;
            s32 texture1Commands = (s32)work[5];
            work[6] = (u32*)(state->mTexture1CommandNum << 2);
            if (texture1Commands != 0) {
                u32* current5 = writer->mCurrent;
                u32* paddedEnd4 = padCommands(current5, ((s32)((u8*)current5 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                writer->mCurrent = paddedEnd4;
                u32* callEnd4 = writeCommandCall(paddedEnd4, (u32**)work, work[5], (s32)work[6]);
                u32* blockSizeAddress4 = writer->mBlockSizeAddress;
                writer->mCurrent = callEnd4;
                if (blockSizeAddress4) *blockSizeAddress4 = (u32)(s32)((u8*)callEnd4 + -(s32)writer->mBlockStart) >> 3;
                s32 sizeAddress4 = (s32)work[0];
                s32 firstBlockSize4 = writer->mFirstBlockSize;
                writer->mBlockStart = writer->mCurrent;
                writer->mBlockSizeAddress = (u32*)sizeAddress4;
                if (firstBlockSize4 == 0) writer->mFirstBlockSize = (s32)((u8*)writer->mCurrent + -(s32)writer->mStart) & ~3;
            }
            u32* texture2Commands = state->mTexture2Commands;
            work[6] = texture2Commands;
            work[5] = (u32*)(state->mTexture2CommandNum << 2);
            if (texture2Commands) {
                u32* current6 = writer->mCurrent;
                u32* paddedEnd5 = padCommands(current6, ((s32)((u8*)current6 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                writer->mCurrent = paddedEnd5;
                u32* callEnd5 = writeCommandCall(paddedEnd5, (u32**)work, work[6], (s32)work[5]);
                u32* blockSizeAddress5 = writer->mBlockSizeAddress;
                writer->mCurrent = callEnd5;
                if (blockSizeAddress5) *blockSizeAddress5 = (u32)(s32)((u8*)callEnd5 + -(s32)writer->mBlockStart) >> 3;
                s32 sizeAddress5 = (s32)work[0];
                s32 firstBlockSize5 = writer->mFirstBlockSize;
                writer->mBlockStart = writer->mCurrent;
                writer->mBlockSizeAddress = (u32*)sizeAddress5;
                if (firstBlockSize5 == 0) writer->mFirstBlockSize = (s32)((u8*)writer->mCurrent + -(s32)writer->mStart) & ~3;
            }
        } else if ((s32)(mModel->mFlags & 0x2000) == 0) {
            if ((isLit == 0 || (renderEnvironment->mLightSets[(u16)lightSetIndex].mFlags & 1) == 0) && (state->mFlags & 0x100) == 0) {
                material->applyPrepared(writer, state, renderEnvironment);
            } else {
                material->prepareAndApply(writer, state, renderEnvironment);
                state->mFlags &= ~0x100;
            }
            work[10] = (u32*)1;
        } else {
            material->applyDirectly(writer, state, renderEnvironment);
            state->mFlags |= 0x100;
        }
        if (work[11]) {
            material->writeChanges(writer, state, renderEnvironment);
            hasChanges = 1;
            goto L177;
        }
    }
    hasChanges = 0;
L177:;
    renderContext->mHasMaterialChanges = hasChanges;
    ActorModel* model = mModel;
    s32 hasTransition = model->mFlags & 0x40000;
    if (hasTransition != 0) model->writeTransitionColors(writer, state);
    if (((s32)work[4] & ~((s32)work[3])) != 0) material->writeLightLuts(writer, state, renderEnvironment);
    if (work[10]) writeRecordedLights(writer, state, renderEnvironment->mLightCommands);
    u32 flags2 = mModel->mFlags;
    if ((s32)(data_0070BB6C & flags2) != 0) {
        if ((s32)(flags2 & 0x200000) == 0) {
            if ((s32)(flags2 & 0x100000) == 0) {
                if ((s32)(flags2 & 0x8000) != 0) {
                    u32* current7 = writer->mCurrent;
                    u16 depthReadBits = mDepthReadBits;
                    u16 depthWriteBits = mDepthWriteBits;
                    *current7 = 0x2020FF21;
                    current7[1] = 0xF0105;
                    current7[2] = 0;
                    current7[3] = 0xF0106;
                    u32* afterFlush = writeBufferFlush(&current7[4]);
                    *afterFlush = depthReadBits | 1;
                    afterFlush[1] = 0x10114;
                    afterFlush[2] = depthWriteBits | 1;
                    afterFlush[3] = 0x10114 | 0x10114 >> 8;
                    writer->mCurrent = &afterFlush[4];
                }
            } else {
                u32* current8 = writer->mCurrent;
                u16 depthReadBits2 = mDepthReadBits;
                u16 depthWriteBits2 = mDepthWriteBits;
                *current8 = 0x4040FF11;
                current8[1] = 0xF0105;
                current8[2] = 0x222;
                current8[3] = 0xF0106;
                u32* afterFlush2 = writeBufferFlush(&current8[4]);
                *afterFlush2 = depthReadBits2 | 1;
                afterFlush2[1] = 0x10114;
                afterFlush2[2] = depthWriteBits2 | 1;
                afterFlush2[3] = 0x10114 | 0x10114 >> 8;
                writer->mCurrent = &afterFlush2[4];
            }
        } else {
            u32* current9 = writer->mCurrent;
            u16 depthReadBits3 = mDepthReadBits;
            u16 depthWriteBits3 = mDepthWriteBits;
            *current9 = (s32)(s32)0x8080FF11;
            current9[1] = 0xF0105;
            current9[2] = 0x222;
            current9[3] = 0xF0106;
            u32* afterFlush3 = writeBufferFlush(&current9[4]);
            *afterFlush3 = depthReadBits3 | 1;
            afterFlush3[1] = 0x10114;
            afterFlush3[2] = depthWriteBits3 | 1;
            afterFlush3[3] = 0x10114 | 0x10114 >> 8;
            writer->mCurrent = &afterFlush3[4];
        }
    }
    MaterialHookList* hooks = mHooks;
    if (hooks->mIsEnabled && hooks->mHooks.mCount > 0) {
        work[1] = (u32*)state;
        work[0] = (u32*)writer;
        sead::ListNode* node = hooks->mHooks.mStartEnd.mNext;
        for (;;) {
            sead::ListNode* nextNode = node->mNext;
            if ((s32)node == (s32)&hooks->mHooks) break;
            s32 hook = field<s32>(field<s32>(node, 0x8), 0x20);
            if (hook != 0) vcall<void>(hook, 0x0, (s32)work);
            node = nextNode;
        }
    }
    if (isLit == 0) lightSetIndex = -1;
    renderContext->mLightSetIndex = lightSetIndex;
    renderContext->mMaterialId = material->mParams->mId;
}

u32* writeBufferFlush(u32* command)
{
    *command = 1;
    command[1] = 0xF0111;
    command[2] = 1;
    command[3] = 0xF0111 & ~1;
    return &command[4];
}

nn::gr::RenderState::RenderState()
{
    mIsBlendEnabled = false;
    mBlendEquationRgb = 0;
    mBlendEquationAlpha = 0;
    mBlendSourceRgb = 6;
    mBlendSourceAlpha = 6;
    mBlendDestinationRgb = 7;
    mBlendDestinationAlpha = 7;
    mBlendColor[0] = 0xFF;
    mBlendColor[1] = 0xFF;
    mBlendColor[2] = 0xFF;
    mBlendColor[3] = 0xFF;
    mBlendParent = this;
    mLogicOp.mIsEnabled = false;
    mLogicOp.mOperation = 6;
    mLogicOp.mParent = this;
    mShadowMap.mIsEnabled = false;
    mShadowMap.mIsPerspective = true;
    mShadowMap.mBias = 0.0f;
    field<f32>(this, 0x20) = 1.0f;
    mShadowMap.mPenumbraBias = 0.0f;
    mShadowMap.mPenumbraScale = 1.0f;
    mShadowMap.mParent = this;
    mAlphaTest.mIsEnabled = false;
    mAlphaTest.mReference = 0;
    mAlphaTest.mFunction = 0;
    mAlphaTest.mParent = this;
    mStencilTest.mIsEnabled = false;
    mStencilTest.mWriteMask = 0xFF;
    mStencilTest.mFunction = 1;
    mStencilTest.mReference = 0;
    mStencilTest.mCompareMask = 0xFF;
    mStencilTest.mFailOperation = 0;
    mStencilTest.mDepthFailOperation = 0;
    mStencilTest.mPassOperation = 0;
    mStencilTest.mParent = this;
    mColorMask = 0xF;
    mDepthTest.mIsEnabled = true;
    mDepthTest.mIsWriting = true;
    mDepthTest.mFunction = 4;
    mDepthTest.mParent = this;
    mCullingTest.mIsEnabled = true;
    mCullingTest.mFrontFace = 1;
    mCullingTest.mCulledFace = 1;
    mCullingTest.mParent = this;
    mWBuffer.mScale = 0.0f;
    mWBuffer.mIsPolygonOffsetEnabled = false;
    mWBuffer.mPolygonOffset = 0.0f;
    mWBuffer.mNear = 0.0f;
    mWBuffer.mFar = 1.0f;
    mWBuffer.mDepthBits = 0x18;
    mFrameBufferAccess.mParent = this;
}

u32* nn::gr::FragmentLight::makeDisableCommand(u32* command, bool isDummyUsed)
{
    if (isDummyUsed) {
        *command = 0;
        command[1] = 0x200080;
        command[2] = 0;
        command[3] = 0;
        command = &command[4];
    }
    *command = 0;
    command[1] = 0xF008F;
    command[2] = 1;
    command[3] = 0xF01C6;
    command[4] = 0;
    command[5] = 0xF01C6 & ~(0xF008F >> 5);
    return &command[6];
}

nn::gr::LightSource::LightSource()
{
    mIndex = 0;
    mIsTwoSided = false;
    mUsesGeometricFactor0 = false;
    mUsesGeometricFactor1 = false;
    mDiffuseColor[0] = 0xFF;
    mDiffuseColor[1] = 0xFF;
    mDiffuseColor[2] = 0xFF;
    mAmbientColor[0] = 0;
    mAmbientColor[1] = 0;
    mAmbientColor[2] = 0;
    mSpecular0Color[0] = 0xFF;
    mSpecular0Color[1] = 0xFF;
    mSpecular0Color[2] = 0xFF;
    mSpecular1Color[0] = 0xFF;
    mSpecular1Color[1] = 0xFF;
    mSpecular1Color[2] = 0xFF;
    mPositionXY = 0;
    mPositionZ = 0;
    mIsDirectional = false;
    mAttenuationBias = 0;
    mAttenuationScale = 0;
    mSpotDirectionXY = 0;
    mSpotDirectionZ = 0;
}

nn::gr::FragmentLight::FragmentLight()
{
    mAmbientColor[0] = 0;
    mAmbientColor[1] = 0;
    mAmbientColor[2] = 0;
    mLayerConfig = 0;
    mFresnelSelector = 0;
    mShadowTexture = 0;
    mBumpMode = 0;
    mBumpTexture = 0;
    mIsPrimaryShadowEnabled = false;
    mIsSecondaryShadowEnabled = false;
    mIsAlphaShadowEnabled = false;
    mIsShadowInverted = false;
    mIsBumpRecalculated = false;
    mClampsHighlights = true;
    mIsDistribution0Enabled = false;
    mIsDistribution1Enabled = false;
    mIsReflectionEnabled = true;
    mDistribution0LutInput = 0;
    mIsDistribution0LutAbsolute = false;
    mDistribution0LutScale = 0;
    mDistribution1LutInput = 0;
    mIsDistribution1LutAbsolute = false;
    mDistribution1LutScale = 0;
    mSpotLutInput = 0;
    mIsSpotLutAbsolute = false;
    mSpotLutScale = 0;
    mFresnelLutInput = 0;
    mIsFresnelLutAbsolute = false;
    mFresnelLutScale = 0;
    mReflectionBlueLutInput = 0;
    mIsReflectionBlueLutAbsolute = false;
    mReflectionBlueLutScale = 0;
    mReflectionGreenLutInput = 0;
    mIsReflectionGreenLutAbsolute = false;
    mReflectionGreenLutScale = 0;
    mReflectionRedLutInput = 0;
    mIsReflectionRedLutAbsolute = false;
    s32 i = 0;
    s32 j = 8;
    mReflectionRedLutScale = 0;
    do {
        s32 index = i;
        u8* source = &mAmbientColor[i * 44];
        j--;
        mIsSourceEnabled[i] = false;
        mIsSpotEnabled[i] = false;
        mIsDistanceAttenuationEnabled[i] = false;
        mIsShadowEnabled[i] = false;
        i++;
        source[4] = index;
    } while (j != 0);
}

// The GPU's 16-bit float: 5 bits of exponent, 10 of mantissa.
s32 toFloat16(f32 value)
{
    s32 result;
    s32 exponent = bits(value) & 0x7FFFFFFF;
    if (exponent != 0) {
        exponent = (s32)((u32)(bits(value) << 1) >> 0x18) - 0x70;
        if (exponent < 0) {
            result = (u32)bits(value) >> 0x1F << 0xF;
            return result;
        }
    }
    result = (u16)((u32)(bits(value) & ~0x1F800000) >> 0xD | exponent << 0xA | (u32)bits(value) >> 0x1F << 0xF);
    return result;
}

// The GPU's 24-bit float: 7 bits of exponent, 16 of mantissa.
s32 toFloat24(f32 value)
{
    s32 result;
    s32 exponent = bits(value) & 0x7FFFFFFF;
    if (exponent != 0) {
        exponent = (s32)((u32)(bits(value) << 1) >> 0x18) - 64;
        if (exponent < 0) {
            result = (u32)bits(value) >> 0x1F << 0x17;
            return result;
        }
    }
    result = (u32)(bits(value) << 9) >> 16 | exponent << 16 | (u32)bits(value) >> 0x1F << 0x17;
    return result;
}

nn::gr::BindSymbol::BindSymbol()
{
    mStart = 0xFF;
    mEnd = 0xFF;
    mName = NULL;
    mShaderType = 0;
    mSymbolType = 2;
}

// The GPU wants the parts of each vector in reverse order.
u32* writeUniform(u32* command, s32 index, sead::Vector4f* values, s32 num)
{
    s32 w;
    s32 z;
    s32 y;
    s32 x;
    *command = index | (s32)0x80000000;
    command[1] = 0xF02C0;
    command[2] = bits(values->w);
    command[3] = 0xF02C0 | 0xF02C0 >> 0x13 | (num << 0x16) + (s32)(s32)0xFFF00000;
    command[4] = bits(values->z);
    command[5] = bits(values->y);
    command[6] = bits(values->x);
    u32* end = &command[7];
    if (num - 1 > 0) {
        s32 restNum = num - 1;
        w = (s32)((u8*)values + 0x1C);
        z = (s32)((u8*)values + 0x18);
        y = (s32)((u8*)values + 0x14);
        u32* out = end;
        x = (s32)((u8*)values + 0x10);
        do {
            restNum--;
            (f32&)*out = field<f32>(w, 0x0);
            w += 16;
            (f32&)out[1] = field<f32>(z, 0x0);
            z += 16;
            (f32&)out[2] = field<f32>(y, 0x0);
            y += 16;
            (f32&)out[3] = field<f32>(x, 0x0);
            x += 16;
            out = &out[4];
        } while (restNum != 0);
        end = &end[num * 4 - 4];
    }
    *end = 0;
    return &end[1];
}

u32* writeCommandJump(u32* commands, bool isSecondBuffer)
{
    *commands = 1;
    commands[1] = (isSecondBuffer ? 0x23D : 0x23C) | 0xF0000;
    return &commands[2];
}

void restartCommands(u32** writer, u32* commands)
{
    u32* blockSizeAddress = writer[3];
    *writer = commands;
    if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)commands + -(s32)writer[2]) >> 3;
    u32* start = *writer;
    writer[1] = start;
    writer[3] = NULL;
    writer[2] = start;
    writer[4] = NULL;
}

void CommandWriter::call(u32* commands, s32 size)
{
    u32* sizeAddress;
    s32 r3;
    if (!commands) return;
    sizeAddress = (u32*)r3;
    u32* current = mCurrent;
    u32* paddedEnd = padCommands(current, ((s32)((u8*)current + -(s32)mBlockStart) & ~3) + 0x18);
    mCurrent = paddedEnd;
    u32* callEnd = writeCommandCall(paddedEnd, &sizeAddress, commands, size);
    u32* blockSizeAddress = mBlockSizeAddress;
    mCurrent = callEnd;
    if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)callEnd + -(s32)mBlockStart) >> 3;
    u32* blockStart = mCurrent;
    s32 nextSizeAddress = (s32)sizeAddress;
    s32 firstBlockSize = mFirstBlockSize;
    mBlockStart = blockStart;
    mBlockSizeAddress = (u32*)nextSizeAddress;
    if (firstBlockSize == 0) mFirstBlockSize = (s32)((u8*)blockStart + -(s32)mStart) & ~3;
}

// The GPU reads commands in blocks of 16 bytes.
u32* padCommands(u32* commands, s32 size)
{
    if ((size & 0xF) != 0) {
        s32 padNum = 4 - ((u32)(size << 0x1C) >> 0x1E);
        if (padNum > 0) {
            u32* out = &commands[-1];
            if ((padNum & 1) != 0) {
                out[1] = 0;
                out = &out[1];
            }
            s32 pairNum = padNum >> 1;
            if (pairNum != 0) {
                do {
                    out[1] = 0;
                    pairNum--;
                    out[2] = 0;
                    out = &out[2];
                } while (pairNum != 0);
            }
            commands = &commands[padNum];
        }
    }
    return commands;
}

// The size of the block to come back to isn't known yet; its address is kept until then.
u32* writeCommandCall(u32* commands, u32** returnSizeAddress, u32* target, s32 size)
{
    *commands = (u32)size >> 3;
    commands[1] = (s32)(s32)0x804F0238;
    *returnSizeAddress = &commands[2];
    commands[2] = 0;
    commands[3] = (u32)nngxGetPhysicalAddr(target) >> 3;
    commands[4] = (u32)nngxGetPhysicalAddr(&commands[6]) >> 3;
    commands[5] = 1;
    return &commands[6];
}

bool H3dTextureMatrices::update(H3dMaterialState* state, RenderEnvironment* environment)
{
    s32 work[59];
    f32 cosine3;
    f32 sine3;
    f32 offsetU;
    f32 offsetV;
    f32 moveU3;
    f32 scaleU3;
    f32 scaleV3;
    f32 moveV3;
    u8 mapping2;
    u8 mapping;
    s32 cameraIndex2;
    s32 cameraRow2;
    s32 camera;
    s32 ownTranslation;
    u8 cameraKind;
    RenderEnvironmentCamera* cameras;
    s32 cameraIndex3;
    s32 cameraRow3;
    s32 camera2;
    f32 depthScale;
    s32 cameraIndex;
    s32 cameraRow;
    f32 depthScale3;
    f32 depthScale2;
    s32 targetBits;
    s32 i;
    s32 j;
    s32 sourceRow;
    f32 sourceY;
    f32 sourceZ;
    f32 sourceW;
    s32 targetRow;
    sead::Vector4f* target;
    u8 transformKind;
    f32 sine;
    f32 scaleU;
    f32 scaleV;
    f32 moveU;
    f32 moveV;
    f32 cosine;
    f32 sine2;
    f32 scaleU2;
    f32 scaleV2;
    f32 moveU2;
    f32 moveV2;
    f32 cosine2;
L0_0:;
    s32 index = 0;
    field<s32>(work, 0xD8) = 0;
L10:;
    s32 transform = (s32)((u8*)this + index * 24);
    u8 flags = field<u8>(transform, 0x94);
    if ((flags & 1) != 0) goto L2A;
L15:;
    mapping = field<u8>(transform, 0x96);
    if (mapping != 4 && mapping != 5 && mapping != 3 && mapping != 1) goto L24;
    goto L1C;
L24:;
    if ((state->mFlags & data_006A8504[index]) == 0) goto L189;
    goto L2A;
L1C:;
    cameraIndex = field<s8>(transform, 0x97) + 1;
    cameraRow = cameraIndex * 9;
    if ((field<u8>(environment->mCameras, cameraRow * 12) & 1) == 0 && (state->mFlags & data_006A8504[index]) == 0) goto L189;
L2A:;
    field<u8>(transform, 0x94) = flags & ~1;
    transformKind = field<u8>(transform, 0x95);
    if (transformKind == 0) goto L39;
    goto L30;
L39:;
    scaleU = field<f32>(transform, 0x98);
    scaleV = field<f32>(transform, 0x9C);
    moveU = field<f32>(transform, 0xA4);
    moveV = field<f32>(transform, 0xA8);
    nn::math::SinCosFIdx((f32*)((s32)work + 0xDC), (f32*)((s32)work + 0xE0), field<f32>(transform, 0xA0) * 40.743664f);
    cosine = field<f32>(work, 0xE0);
    field<f32>(work, 0x0) = scaleU * cosine;
    sine = field<f32>(work, 0xDC);
    field<f32>(work, 0x4) = -(scaleU * sine);
    field<f32>(work, 0xC) = (sine * 0.5f - cosine * 0.5f + 0.5f - moveU) * scaleU;
    field<f32>(work, 0x10) = scaleV * sine;
    field<f32>(work, 0x14) = scaleV * cosine;
    field<f32>(work, 0x1C) = (sine * -0.5f - cosine * 0.5f + 0.5f - moveV) * scaleV;
    field<f32>(work, 0x38) = 0.0f;
    field<f32>(work, 0x34) = 0.0f;
    field<f32>(work, 0x30) = 0.0f;
    field<f32>(work, 0x2C) = 0.0f;
    field<f32>(work, 0x24) = 0.0f;
    field<f32>(work, 0x20) = 0.0f;
    field<f32>(work, 0x18) = 0.0f;
    field<f32>(work, 0x8) = 0.0f;
    field<f32>(work, 0x3C) = 1.0f;
    field<f32>(work, 0x28) = 1.0f;
    goto LCE;
L30:;
    if (transformKind == 1) goto L63;
    goto L32;
L63:;
    scaleU2 = field<f32>(transform, 0x98);
    scaleV2 = field<f32>(transform, 0x9C);
    moveU2 = field<f32>(transform, 0xA4);
    moveV2 = field<f32>(transform, 0xA8);
    nn::math::SinCosFIdx((f32*)((s32)work + 0xE4), (f32*)((s32)work + 0xE8), field<f32>(transform, 0xA0) * 40.743664f);
    cosine2 = field<f32>(work, 0xE8);
    field<f32>(work, 0x0) = scaleU2 * cosine2;
    sine2 = field<f32>(work, 0xE4);
    field<f32>(work, 0x4) = scaleU2 * sine2;
    field<f32>(work, 0x14) = scaleV2 * cosine2;
    field<f32>(work, 0x1C) = (sine2 * moveU2 - cosine2 * moveV2) * scaleV2;
    field<f32>(work, 0x38) = 0.0f;
    field<f32>(work, 0x34) = 0.0f;
    field<f32>(work, 0x30) = 0.0f;
    field<f32>(work, 0x2C) = 0.0f;
    field<f32>(work, 0x24) = 0.0f;
    field<f32>(work, 0x20) = 0.0f;
    field<f32>(work, 0x18) = 0.0f;
    field<f32>(work, 0x8) = 0.0f;
    field<f32>(work, 0x3C) = 1.0f;
    field<f32>(work, 0x28) = 1.0f;
    field<f32>(work, 0xC) = (-(cosine2 * moveU2) - sine2 * moveV2) * scaleU2;
    field<f32>(work, 0x10) = -(scaleV2 * sine2);
    goto LCE;
L32:;
    if (transformKind == 2) goto L89;
    goto L34;
L89:;
    moveU3 = field<f32>(transform, 0xA4);
    scaleU3 = field<f32>(transform, 0x98);
    scaleV3 = field<f32>(transform, 0x9C);
    moveV3 = field<f32>(transform, 0xA8);
    nn::math::SinCosFIdx((f32*)((s32)work + 0xD0), (f32*)((s32)work + 0xD4), field<f32>(transform, 0xA0) * 40.743664f);
    cosine3 = field<f32>(work, 0xD4);
    sine3 = field<f32>(work, 0xD0);
    offsetU = -moveU3 - 0.5f;
    offsetV = moveV3 - 0.5f;
    field<f32>(work, 0x0) = scaleU3 * cosine3;
    field<f32>(work, 0x4) = -(scaleU3 * sine3);
    field<f32>(work, 0x14) = scaleV3 * cosine3;
    field<f32>(work, 0x1C) = scaleV3 * sine3 * offsetU + scaleV3 * cosine3 * offsetV + 0.5f;
    field<f32>(work, 0x38) = 0.0f;
    field<f32>(work, 0x34) = 0.0f;
    field<f32>(work, 0x30) = 0.0f;
    field<f32>(work, 0x2C) = 0.0f;
    field<f32>(work, 0x24) = 0.0f;
    field<f32>(work, 0x20) = 0.0f;
    field<f32>(work, 0x18) = 0.0f;
    field<f32>(work, 0x8) = 0.0f;
    field<f32>(work, 0x3C) = 1.0f;
    field<f32>(work, 0x28) = 1.0f;
    field<f32>(work, 0xC) = scaleU3 * cosine3 * offsetU - scaleU3 * sine3 * offsetV + 0.5f;
    field<f32>(work, 0x10) = scaleV3 * sine3;
    goto LCE;
L34:;
    if ((data_007270F8 & 1) != 0 || __cxa_guard_acquire((s32*)&data_007270F8) == 0) goto LCB;
LB8:;
    sIdentityMtx44.m[0][0] = 1.0f;
    sIdentityMtx44.m[0][1] = 0.0f;
    sIdentityMtx44.m[0][2] = 0.0f;
    sIdentityMtx44.m[0][3] = 0.0f;
    sIdentityMtx44.m[1][0] = 0.0f;
    sIdentityMtx44.m[1][1] = 1.0f;
    sIdentityMtx44.m[1][2] = 0.0f;
    sIdentityMtx44.m[1][3] = 0.0f;
    sIdentityMtx44.m[2][0] = 0.0f;
    sIdentityMtx44.m[2][1] = 0.0f;
    sIdentityMtx44.m[2][2] = 1.0f;
    sIdentityMtx44.m[2][3] = 0.0f;
    sIdentityMtx44.m[3][0] = 0.0f;
    sIdentityMtx44.m[3][1] = 0.0f;
    sIdentityMtx44.m[3][2] = 0.0f;
    sIdentityMtx44.m[3][3] = 1.0f;
LCB:;
    nn::math::MTX44Copy((sead::Matrix44f*)work, &sIdentityMtx44);
LCE:;
    mapping2 = field<u8>(transform, 0x96);
    switch (mapping2) {
    case 0:
        goto L168;
    case 1:
        goto L161;
    case 2:
        goto L168;
    case 3:
        goto LE1;
    case 4:
        goto LFC;
    default:
        goto L168;
    }
L161:;
    copy<8>(work, (u8*)environment + 0x10);
    copy<4>((void*)((s32)work + 32), (u8*)environment + 0x30);
    goto L168;
LE1:;
    cameraIndex2 = field<s8>(transform, 0x97) + 1;
    cameraRow2 = cameraIndex2 * 9;
    camera = (s32)((u8*)environment->mCameras + cameraRow2 * 12);
    ownTranslation = (s32)((u8*)this + (index == 0 ? 0 : 2) * 4);
    field<s32>(ownTranslation, 0x80) = field<s32>(work, 0xC);
    field<s32>(ownTranslation, 0x84) = field<s32>(work, 0x1C);
    field<f32>(work, 0xC) = 0.0f;
    field<f32>(work, 0x1C) = 0.0f;
    nn::math::MTX34Mult((sead::Matrix34f*)work, (sead::Matrix34f*)work, (sead::Matrix34f*)(camera + 4));
    nn::math::MTX34Mult((sead::Matrix34f*)work, (sead::Matrix34f*)work, (sead::Matrix34f*)(camera + 0x34));
    mHasTranslation = true;
    goto L168;
LFC:;
    cameras = environment->mCameras;
    cameraIndex3 = field<s8>(transform, 0x97) + 1;
    mTranslation.x = field<f32>(work, 0xC);
    cameraRow3 = cameraIndex3 * 9;
    camera2 = (s32)((u8*)cameras + cameraRow3 * 12);
    mTranslation.y = field<f32>(work, 0x1C);
    field<f32>(work, 0xC) = 0.0f;
    field<f32>(work, 0x1C) = 0.0f;
    nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 0xA0), (sead::Matrix34f*)(camera2 + 4));
    cameraKind = field<u8>(camera2, 0x1);
    if (cameraKind == 0) goto L114;
    goto L10F;
L114:;
    depthScale = 1.0f / (field<f32>(camera2, 0x68) - field<f32>(camera2, 0x64));
    nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 64), nn::math::MTX34Identity());
    field<f32>(work, 0x40) = depthScale;
    field<s32>(work, 0x44) = 0;
    field<s32>(work, 0x48) = 0;
    field<s32>(work, 0x4C) = 0;
    field<s32>(work, 0x50) = 0;
    field<f32>(work, 0x54) = depthScale;
    field<s32>(work, 0x58) = 0;
    field<s32>(work, 0x5C) = 0;
    field<s32>(work, 0x60) = 0;
    field<s32>(work, 0x64) = 0;
    field<f32>(work, 0x68) = depthScale;
    field<s32>(work, 0x6C) = 0;
    nn::math::MTX34Mult((sead::Matrix34f*)work, (sead::Matrix34f*)work, (sead::Matrix34f*)((s32)work + 64));
    goto L156;
L10F:;
    if (cameraKind == 1) goto L14E;
    goto L111;
L14E:;
    depthScale2 = -1.0f / (field<f32>(camera2, 0x68) - field<f32>(camera2, 0x64));
    field<f32>(work, 0xC8) = depthScale2;
    field<f32>(work, 0xCC) = field<f32>(camera2, 0x64) * depthScale2;
    goto L156;
L111:;
    if (cameraKind != 2) goto L156;
L131:;
    depthScale3 = 1.0f / (field<f32>(camera2, 0x68) - field<f32>(camera2, 0x64));
    nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 0x70), nn::math::MTX34Identity());
    field<f32>(work, 0x70) = depthScale3;
    field<s32>(work, 0x74) = 0;
    field<s32>(work, 0x78) = 0;
    field<s32>(work, 0x7C) = 0;
    field<s32>(work, 0x80) = 0;
    field<f32>(work, 0x84) = depthScale3;
    field<s32>(work, 0x88) = 0;
    field<s32>(work, 0x8C) = 0;
    field<s32>(work, 0x90) = 0;
    field<s32>(work, 0x94) = 0;
    field<f32>(work, 0x98) = depthScale3;
    field<s32>(work, 0x9C) = 0;
    nn::math::MTX34Mult((sead::Matrix34f*)work, (sead::Matrix34f*)work, (sead::Matrix34f*)((s32)work + 0x70));
L156:;
    nn::math::MTX34Mult((sead::Matrix34f*)work, (sead::Matrix34f*)work, (sead::Matrix34f*)((s32)work + 0xA0));
    nn::math::MTX34Mult((sead::Matrix34f*)work, (sead::Matrix34f*)work, (sead::Matrix34f*)(camera2 + 0x34));
    mHasTranslation = true;
L168:;
    targetBits = lsr(data_006A854E[field<u8>(state, 0x3)], index << 2) & 7;
    if (targetBits == 0) goto L189;
L170:;
    i = 0;
    if ((targetBits & lsl(1, i)) == 0) goto L184;
L176:;
    j = 0;
    if (data_006A855A[i] <= 0) goto L184;
L17A:;
    sourceRow = (s32)work + (j << 4);
    sourceY = field<f32>(sourceRow, 0x4);
    sourceZ = field<f32>(sourceRow, 0x8);
    sourceW = field<f32>(sourceRow, 0xC);
    targetRow = data_006A855D[i] + j;
    j++;
    target = &mRows[targetRow];
    target->x = field<f32>(sourceRow, 0x0);
    target->y = sourceY;
    target->z = sourceZ;
    target->w = sourceW;
    if (data_006A855A[i] > j) goto L17A;
L184:;
    i++;
    if (i < 3) goto L174_1840;
    goto L187;
L174_1840:;
    if ((targetBits & lsl(1, i)) == 0) goto L184;
    goto L176;
L187:;
    field<s32>(work, 0xD8) = 1;
L189:;
    index++;
    if (index < 3) goto L10;
L18C:;
    return field<s32>(work, 0xD8);
}

void writeRecordedLights(CommandWriter* writer, H3dMaterialState* state, LightCommands* lights)
{
    if ((state->mFlags & 1) == 0) return;
    u16 lightSetIndex = state->mLightSetIndex;
    s32 buffer = (s32)((u8*)lights + lights->mBufferIndex * 32);
    s32 ranges = field<s32>(buffer, 0x8);
    if (field<u16>(ranges, lightSetIndex * 4 + 0x2) != 0) {
        s32 range = ranges + (lightSetIndex << 2);
        writer->call((u32*)(field<u16>(range, 0x0) + (!lights->mIsRightEye ? field<s32>(buffer, 0x10) : field<s32>(buffer, 0x14))), field<u16>(range, 0x2));
    }
}

void ActorModel::writeTransitionColors(CommandWriter* writer, H3dMaterialState* state)
{
    s32 r5;
    s32 r7;
    ModelGroundColors* groundColors = mGroundColors;
    u32 constantAssignment = state->mConstantAssignment;
    s32 color = field<u8>(state, 0x27) << 0x18 | (((groundColors->mColors[0].mValue.r | r7 & ~0xFF) & ~0xFF00 | groundColors->mColors[0].mValue.g << 8 & 0xFF00) & ~0xFF0000 | groundColors->mColors[0].mValue.b << 16 & 0xFF0000) & 0xFFFFFF;
    s32 color2 = (((groundColors->mColors[1].mValue.r | r5 & ~0xFF) & ~0xFF00 | groundColors->mColors[1].mValue.g << 8 & 0xFF00) & ~0xFF0000 | groundColors->mColors[1].mValue.b << 16 & 0xFF0000) & 0xFFFFFF | field<u8>(state, 0x2B) << 0x18;
    for (s32 i = 0; i < 6; i++) {
        u32 flags = mFlags;
        if ((s32)(flags & 0x80000) == 0 && (lsr(constantAssignment, i << 2) & 0xF) == 0) {
            u32* current = writer->mCurrent;
            s32 header = data_0069C6E4[i] + 3 | 0xF0000;
            *current = color & 0xFFFFFF | (u32)color >> 0x18 << 0x18;
            current[1] = header;
            writer->mCurrent = &current[2];
        } else if ((s32)(flags & 0x10000) == 0 && (lsr(constantAssignment, i << 2) & 0xF) == 1) {
            u32* current2 = writer->mCurrent;
            s32 header2 = data_0069C6E4[i] + 3 | 0xF0000;
            *current2 = color2 & 0xFFFFFF | (u32)color2 >> 0x18 << 0x18;
            current2[1] = header2;
            writer->mCurrent = &current2[2];
        }
    }
}

bool MeshDrawable::isDrawnIn(s32 pass)
{
    if (pass == 7) {
        u16 nodeIndex = mMesh->mNodeIndex;
        if ((mModel->mNodeVisibility[(nodeIndex >> 3)] & lsl(1, nodeIndex & 7)) != 0) return true;
    }
    if (!mIsVisible || (mModel->mVisibleFlags & lsl(1, pass)) == 0) return false;
    return true;
}

bool isWritingDepth(Drawable* drawable)
{
    s32 params = field<s32>(field<s32>(drawable, 0x94), 0x0);
    return (u32)(field<s32>(field<s32>(params, 0xC8), field<u8>(params, 0x7) * 4 + 0x18) & 2) >> 1;
}

u32* nn::gr::FragmentLight::makeCommand(u32* command, bool isDummyUsed)
{
    bool* isShadowEnabled = &mIsShadowEnabled[0];
    s32 sourceOrder = 0;
    s32 sourceNum = sourceOrder;
    bool isDistribution1Enabled = mIsDistribution1Enabled;
    s32 i = 8;
    u8 fresnelSelector = mFresnelSelector;
    bool isReflectionEnabled = mIsReflectionEnabled;
    bool* isSourceEnabled = &mIsSourceEnabled[0];
    s32 disableBits = (!mIsDistribution0Enabled ? 1 : 0) << 16 | (!isDistribution1Enabled ? 1 : 0) << 0x11 | (fresnelSelector == 0 ? 1 : 0) << 0x13 | (isReflectionEnabled ? 0 : 7) << 0x14 | (s32)0xFF04FFFF;
    s32 j = 0;
    bool* isSpotEnabled = &mIsSpotEnabled[0];
    bool* isAttenuationEnabled = &mIsDistanceAttenuationEnabled[0];
    do {
        bool isEnabled = *isSourceEnabled;
        isSourceEnabled = &isSourceEnabled[1];
        if (isEnabled) {
            bool isSpot = *isSpotEnabled;
            if (*isShadowEnabled) disableBits &= ~lsl(1, j);
            if (isSpot) disableBits = disableBits & ~lsl(1, j + 8);
            if (*isAttenuationEnabled) disableBits = disableBits & ~lsl(1, j + 0x18);
            s32 shift = sourceNum << 2;
            sourceNum++;
            sourceOrder |= lsl(j, shift);
        }
        i--;
        isShadowEnabled = &isShadowEnabled[1];
        isSpotEnabled = &isSpotEnabled[1];
        isAttenuationEnabled = &isAttenuationEnabled[1];
        j++;
    } while (i != 0);
    if (isDummyUsed) {
        *command = 0;
        command[1] = 0x200080;
        command[2] = 0;
        command[3] = 0;
        command = &command[4];
    }
    *command = sourceNum != 0 ? 1 : 0;
    command[1] = 0xF008F;
    command[2] = mAmbientColor[1] << 0xA | mAmbientColor[0] << 0x14 | mAmbientColor[2];
    command[3] = 0xF01C0;
    command[4] = sourceNum > 0 ? sourceNum - 1 : 0;
    command[5] = 0xF01C2;
    u32* out = &command[6];
    bool isPrimaryShadowEnabled = mIsPrimaryShadowEnabled;
    bool isSecondaryShadowEnabled = mIsSecondaryShadowEnabled;
    bool isAlphaShadowEnabled = mIsAlphaShadowEnabled;
    u8 fresnelSelector2 = mFresnelSelector;
    u8 layerConfig = mLayerConfig;
    s32 isAnyShadowEnabled = isPrimaryShadowEnabled | isSecondaryShadowEnabled | isAlphaShadowEnabled;
    if (isAnyShadowEnabled != 0) isAnyShadowEnabled = 1;
    s32 config = isAnyShadowEnabled | fresnelSelector2 << 2 | layerConfig << 4 | (isPrimaryShadowEnabled ? 1 : 0) << 16;
    bool isShadowInverted = mIsShadowInverted;
    if (isSecondaryShadowEnabled) isSecondaryShadowEnabled = true;
    bool clampsHighlights = mClampsHighlights;
    u8 bumpMode = mBumpMode;
    bool isBumpRecalculated = mIsBumpRecalculated;
    s32 hasNoBump = bumpMode == 0 ? 1 : 0;
    *out = config | isSecondaryShadowEnabled << 0x11 | (isShadowInverted ? 1 : 0) << 0x12 | (isAlphaShadowEnabled ? 1 : 0) << 0x13 | mBumpTexture << 0x16 | mShadowTexture << 0x18 | (clampsHighlights ? 1 : 0) << 0x1B | bumpMode << 0x1C | ((hasNoBump | isBumpRecalculated) == 0 ? 1 : 0) << 0x1E | (s32)0x80000400;
    out[1] = 0xF01C3;
    out[2] = disableBits;
    out[3] = 0xF01C4;
    out[4] = sourceNum == 0 ? 1 : 0;
    out[5] = 0xF01C6;
    out[6] = sourceOrder;
    out[7] = 0xF01D9;
    return &out[8];
}

u32* nn::gr::FragmentLight::makeLightCommand(u32* command)
{
    u32* end = command;
    for (s32 i = 0; (u32)i < 8; i++) {
        if (mIsSourceEnabled[i]) end = mSources[i].makeCommand(end);
    }
    return end;
}

u32* nn::gr::LightSource::makeCommand(u32* command)
{
    s32 header = (mIndex << 4) + 0x140 | (s32)0x80000000;
    *command = mSpecular0Color[1] << 0xA | mSpecular0Color[0] << 0x14 | mSpecular0Color[2];
    command[1] = header | 0xBF0000;
    command[2] = mSpecular1Color[2] | (mSpecular1Color[1] << 0xA | mSpecular1Color[0] << 0x14);
    command[3] = mDiffuseColor[2] | (mDiffuseColor[1] << 0xA | mDiffuseColor[0] << 0x14);
    command[4] = mAmbientColor[2] | (mAmbientColor[1] << 0xA | mAmbientColor[0] << 0x14);
    command[5] = mPositionXY;
    command[6] = mPositionZ;
    command[7] = mSpotDirectionXY;
    command[8] = mSpotDirectionZ;
    command[9] = 0;
    bool isTwoSided = mIsTwoSided;
    bool usesGeometricFactor0 = mUsesGeometricFactor0;
    bool isDirectional = mIsDirectional;
    if (isTwoSided) isTwoSided = true;
    bool usesGeometricFactor1 = mUsesGeometricFactor1;
    s32 lightConfig = isDirectional | isTwoSided << 1;
    if (usesGeometricFactor1) usesGeometricFactor1 = true;
    command[10] = lightConfig | ((usesGeometricFactor0 ? 1 : 0) << 2 | usesGeometricFactor1 << 3);
    command[11] = mAttenuationBias;
    command[12] = mAttenuationScale;
    command[13] = 0;
    return &command[14];
}

u32* nn::gr::LightSource::makeColorCommand(u32* command)
{
    s32 header = (mIndex << 4) + 0x140 | (s32)0x80000000;
    *command = mSpecular0Color[2] | (mSpecular0Color[1] << 0xA | mSpecular0Color[0] << 0x14);
    command[1] = header | 0x3F0000;
    command[2] = mSpecular1Color[1] << 0xA | mSpecular1Color[0] << 0x14 | mSpecular1Color[2];
    command[3] = mDiffuseColor[1] << 0xA | mDiffuseColor[0] << 0x14 | mDiffuseColor[2];
    command[4] = mAmbientColor[2] | (mAmbientColor[1] << 0xA | mAmbientColor[0] << 0x14);
    command[5] = 0;
    return &command[6];
}

u32* writePolygonOffset(DepthRange* range, u32* command, f32 offset)
{
    u32* end;
    u32 format = range->mFormat;
    if ((s32)(format & (s32)0x80000000) == 0) {
        if (offset == 0.0f) {
            *command = format & 0xFFFFFF;
            end = &command[1];
        } else {
            f32 near = range->mNear;
            *command = toFloat24(near - (near - range->mFar) * offset * 128.0f / (f32)(lsl(1, (format & 0x7F000000) >> 0x18) - 1));
            end = &command[1];
        }
    } else if (offset == 0.0f) {
        *command = 0;
        end = &command[1];
    } else {
        s32 depthBits = (format & 0x7F000000) >> 0x18;
        *command = toFloat24(depthBits == 0x18 ? offset * 128.0f / 16777215.0f : offset / (f32)(lsl(1, depthBits) - 1));
        end = &command[1];
    }
    *end = 0xF004E;
    return &end[1];
}

// Uses the light commands made earlier and adds the lights' positions, which change with the camera.
void H3dMaterial::applyPrepared(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment)
{
    u32* end;
    if ((state->mFlags & 1) == 0) {
        u32* command = nn::gr::FragmentLight::makeDisableCommand(writer->mCurrent, true);
        writer->mCurrent = command;
        if ((state->mFlags & 32) == 0) {
            *command = 0;
            command[1] = 0xF004E;
            end = &command[2];
        } else {
            end = writePolygonOffset(&environment->mDepthRange, command, mParams->mPolygonOffset);
        }
        writer->mCurrent = end;
    } else {
        u16 lightSetIndex = state->mLightSetIndex;
        nn::gr::FragmentLight* fragmentLight = &environment->mLightSets[lightSetIndex].mLight;
        writeLuts(writer, fragmentLight);
        writer->call(state->mCurrentCommands, state->mCurrentCommandNum << 2);
        for (s32 i = 0; i < 8; i++) {
            if (fragmentLight->mIsSourceEnabled[i]) {
                u8* source = &fragmentLight->mAmbientColor[i * 44];
                u32* current = writer->mCurrent;
                s32 header = (source[4] << 4) + 0x144;
                (f32&)*current = field<f32>(source, 0x14);
                current[1] = header | (s32)0x803F0000;
                current[2] = field<s32>(source, 0x18);
                current[3] = field<s32>(source, 0x28);
                current[4] = field<s32>(source, 0x2C);
                current[5] = 0;
                writer->mCurrent = &current[6];
            }
        }
    }
    H3dMaterialParams* params = mParams;
    writer->call(params->mCalledFragmentCommands, params->mFragmentCommandNum << 2);
    writer->call(mTextureCommands, mTextureCommandNum << 2);
    writer->call(state->mTexture0Commands, state->mTexture0CommandNum << 2);
    writer->call(state->mTexture1Commands, state->mTexture1CommandNum << 2);
    writer->call(state->mTexture2Commands, state->mTexture2CommandNum << 2);
}

void H3dMaterial::calcLightColors(RenderEnvironment* environment, H3dMaterialState* state)
{
    s32 i = 0;
    u16 lightSetIndex = state->mLightSetIndex;
    nn::gr::FragmentLight* light = &environment->mLightSets[lightSetIndex].mLight;
    if ((mParams->mFragmentFlags & 16) == 0) {
        do {
            if (light->mIsSourceEnabled[i]) {
                u16 lightSetIndex2 = state->mLightSetIndex;
                s32 colors = (s32)((u8*)environment->mLightSets + lightSetIndex2 * 632 + i * 16);
                u8* source = &light->mAmbientColor[i * 44];
                source[11] = (u32)((s16)field<u8>(colors, 0x1B4) * (s16)field<u8>(state, 0x40)) >> 8;
                source[12] = (u32)((s16)field<u8>(colors, 0x1B5) * (s16)field<u8>(state, 0x41)) >> 8;
                source[13] = (u32)((s16)field<u8>(colors, 0x1B6) * (s16)field<u8>(state, 0x42)) >> 8;
                source[8] = (u32)((s16)field<u8>(colors, 0x1B8) * (s16)field<u8>(state, 0x44)) >> 8;
                source[9] = (u32)((s16)field<u8>(colors, 0x1B9) * (s16)field<u8>(state, 0x45)) >> 8;
                source[10] = (u32)((s16)field<u8>(colors, 0x1BA) * (s16)field<u8>(state, 0x46)) >> 8;
                source[14] = (u32)((s16)field<u8>(colors, 0x1BC) * (s16)field<u8>(state, 0x48)) >> 8;
                source[15] = (u32)((s16)field<u8>(colors, 0x1BD) * (s16)field<u8>(state, 0x49)) >> 8;
                source[16] = (u32)((s16)field<u8>(colors, 0x1BE) * (s16)field<u8>(state, 0x4A)) >> 8;
                source[17] = (u32)((s16)field<u8>(colors, 0x1C0) * (s16)field<u8>(state, 0x4C)) >> 8;
                source[18] = (u32)((s16)field<u8>(colors, 0x1C1) * (s16)field<u8>(state, 0x4D)) >> 8;
                source[19] = (u32)((s16)field<u8>(colors, 0x1C2) * (s16)field<u8>(state, 0x4E)) >> 8;
                source[6] = (u32)(mParams->mFragmentFlags & 32) >> 5;
                source[7] = (u32)(mParams->mFragmentFlags & 64) >> 6;
            }
            i++;
        } while (i < 8);
    } else {
        do {
            if (light->mIsSourceEnabled[i]) {
                u16 lightSetIndex3 = state->mLightSetIndex;
                s32 colors2 = (s32)((u8*)environment->mLightSets + lightSetIndex3 * 632 + i * 16);
                u8* source2 = &light->mAmbientColor[i * 44];
                source2[11] = (u32)((s16)field<u8>(colors2, 0x1B4) * (s16)field<u8>(state, 0x40)) >> 8;
                source2[12] = (u32)((s16)field<u8>(colors2, 0x1B5) * (s16)field<u8>(state, 0x41)) >> 8;
                source2[13] = (u32)((s16)field<u8>(colors2, 0x1B6) * (s16)field<u8>(state, 0x42)) >> 8;
                source2[8] = (u32)((s16)field<u8>(colors2, 0x1B8) * (s16)field<u8>(state, 0x44)) >> 8;
                source2[9] = (u32)((s16)field<u8>(colors2, 0x1B9) * (s16)field<u8>(state, 0x45)) >> 8;
                source2[10] = (u32)((s16)field<u8>(colors2, 0x1BA) * (s16)field<u8>(state, 0x46)) >> 8;
                source2[14] = (u32)((s16)field<u8>(colors2, 0x1BC) * (s16)field<u8>(state, 0x48)) >> 8;
                source2[15] = (u32)((s16)field<u8>(colors2, 0x1BD) * (s16)field<u8>(state, 0x49)) >> 8;
                source2[16] = (u32)((s16)field<u8>(colors2, 0x1BE) * (s16)field<u8>(state, 0x4A)) >> 8;
                source2[17] = field<u8>(colors2, 0x1C0);
                source2[18] = field<u8>(colors2, 0x1C1);
                source2[19] = field<u8>(colors2, 0x1C2);
                source2[6] = (u32)(mParams->mFragmentFlags & 32) >> 5;
                source2[7] = (u32)(mParams->mFragmentFlags & 64) >> 6;
            }
            i++;
        } while (i < 8);
    }
    u16 lightSetIndex4 = state->mLightSetIndex;
    RenderLightSet* lightSet = &environment->mLightSets[lightSetIndex4];
    s32 red = field<u8>(state, 0x3C) + ((u32)((s16)field<u8>(state, 0x40) * (s16)field<u8>(lightSet, 0x234)) >> 8);
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    light->mAmbientColor[0] = red;
    s32 green = field<u8>(state, 0x3D) + ((u32)((s16)field<u8>(state, 0x41) * (s16)field<u8>(lightSet, 0x235)) >> 8);
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    light->mAmbientColor[1] = green;
    s32 blue = field<u8>(state, 0x3E) + ((u32)((s16)field<u8>(state, 0x42) * (s16)field<u8>(lightSet, 0x236)) >> 8);
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    light->mAmbientColor[2] = blue;
}

s32 H3dMaterial::writeFog(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment, s32 lastFogIndex)
{
    u16 fogIndex = state->mFogIndex;
    RenderFog* fog = &environment->mFogs[fogIndex];
    RenderFog* fog2 = &environment->mFogs[fogIndex];
    s32 mode = fog->mIsEnabled;
    u32* current = writer->mCurrent;
    bool isDepthFlipped = fog->mIsDepthFlipped;
    if (fogIndex != lastFogIndex) {
        if (mode != 0) mode = 5;
        if (isDepthFlipped) isDepthFlipped = true;
        *current = mode | isDepthFlipped << 16;
        current[1] = 0x500E0;
        current[2] = field<s32>(fog2, 0x2) & 0xFFFFFF;
        current[3] = 0xF00E1;
        u32* end = &current[4];
        if (fog2->mIsEnabled) {
            memcpy(end, (void*)fog2->mTableCommands, 0x210);
            end = &end[132];
        }
        writer->mCurrent = end;
    } else {
        if (mode != 0) mode = 5;
        if (isDepthFlipped) isDepthFlipped = true;
        *current = mode | isDepthFlipped << 16;
        current[1] = 0x500E0;
        current[2] = field<s32>(fog2, 0x2) & 0xFFFFFF;
        current[3] = 0xF00E1;
        writer->mCurrent = &current[4];
    }
    return state->mFogIndex;
}

void H3dMaterial::writeChanges(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment)
{
    f32 x;
    if ((state->mFlags & 0x400) != 0) {
        u32 constantAssignment = state->mConstantAssignment;
        u32* current = writer->mCurrent;
        u32 color = state->mConstantColors[(constantAssignment & 0xF)];
        *current = color & 0xFFFFFF | color >> 0x18 << 0x18;
        current[1] = 0xF00C3;
        writer->mCurrent = &current[2];
        s32 color2 = field<s32>(state, ((constantAssignment & 0xF0) >> 2) + 0x24);
        current[2] = color2 & 0xFFFFFF | (u32)color2 >> 0x18 << 0x18;
        current[3] = 0xF00CB;
        writer->mCurrent = &current[4];
        s32 color3 = field<s32>(state, ((constantAssignment & 0xF00) >> 6) + 0x24);
        current[4] = color3 & 0xFFFFFF | (u32)color3 >> 0x18 << 0x18;
        current[5] = 0xF00D3;
        writer->mCurrent = &current[6];
        s32 color4 = field<s32>(state, ((constantAssignment & 0xF000) >> 0xA) + 0x24);
        current[6] = color4 & 0xFFFFFF | (u32)color4 >> 0x18 << 0x18;
        current[7] = 0xF00DB;
        writer->mCurrent = &current[8];
        s32 color5 = field<s32>(state, ((constantAssignment & 0xF0000) >> 0xE) + 0x24);
        current[8] = color5 & 0xFFFFFF | (u32)color5 >> 0x18 << 0x18;
        current[9] = 0xF00F3;
        writer->mCurrent = &current[10];
        s32 color6 = field<s32>(state, ((constantAssignment & 0xF00000) >> 0x12) + 0x24);
        current[10] = color6 & 0xFFFFFF | (u32)color6 >> 0x18 << 0x18;
        current[11] = 0xF00FB;
        writer->mCurrent = &current[12];
    }
    if ((state->mFlags & 0x800) != 0) {
        u32 blendColor = state->mBlendColor;
        u32* current2 = writer->mCurrent;
        *current2 = blendColor & 0xFFFFFF | blendColor >> 0x18 << 0x18;
        current2[1] = 0xF0103;
        writer->mCurrent = &current2[2];
    }
    if (state->mTextureMatrices.update(state, environment)) {
        u32* uniformEnd = writeUniform(writer->mCurrent, mParams->mShader->mProgram->mTextureMatrix0.mStart, &state->mTextureMatrices.mRows[0], 8);
        writer->mCurrent = uniformEnd;
        if (state->mTextureMatrices.mHasTranslation) {
            *uniformEnd = mParams->mShader->mProgram->mTextureTranslation.mStart | (s32)0x80000000;
            uniformEnd[1] = (s32)(s32)0x804F02C0;
            uniformEnd[2] = field<s32>(state, 0xE0);
            uniformEnd[3] = field<s32>(state, 0xDC);
            uniformEnd[4] = bits(state->mTextureMatrices.mTranslation.y);
            uniformEnd[5] = bits(state->mTextureMatrices.mTranslation.x);
            writer->mCurrent = &uniformEnd[6];
        }
    }
    if ((state->mFlags & 0x8000) != 0) {
        u32 borderColor = state->mBorderColors[0];
        u32* current3 = writer->mCurrent;
        *current3 = borderColor & 0xFFFFFF | borderColor >> 0x18 << 0x18;
        current3[1] = 0xF0081;
        writer->mCurrent = &current3[2];
        u32 borderColor2 = state->mBorderColors[1];
        current3[2] = borderColor2 & 0xFFFFFF | borderColor2 >> 0x18 << 0x18;
        current3[3] = 0xF0091;
        writer->mCurrent = &current3[4];
        u32 borderColor3 = state->mBorderColors[2];
        current3[4] = borderColor3 & 0xFFFFFF | borderColor3 >> 0x18 << 0x18;
        current3[5] = 0xF0099;
        writer->mCurrent = &current3[6];
    }
    if ((state->mFlags & 0x200) != 0) {
        u32 ambientColor = state->mAmbientColor;
        u32 diffuseColor = state->mDiffuseColor;
        H3dMaterialParams* params = mParams;
        s32 vertexColorScale = field<s32>(params, 0x88);
        u32* current4 = writer->mCurrent;
        *current4 = params->mShader->mProgram->mMaterialAmbient.mStart | (s32)0x80000000;
        current4[1] = (s32)(s32)0x804F02C0;
        current4[2] = vertexColorScale;
        (f32&)current4[3] = (f32)(s32)(ambientColor << 8 >> 0x18) * 0.003921569f;
        (f32&)current4[4] = (f32)(s32)(ambientColor << 16 >> 0x18) * 0.003921569f;
        (f32&)current4[5] = (f32)(u8)ambientColor * 0.003921569f;
        writer->mCurrent = &current4[6];
        current4[6] = mParams->mShader->mProgram->mMaterialDiffuse.mStart | (s32)0x80000000;
        current4[7] = (s32)(s32)0x804F02C0;
        (f32&)current4[8] = (f32)(s32)(diffuseColor >> 0x18) * 0.003921569f;
        (f32&)current4[9] = (f32)(s32)(diffuseColor << 8 >> 0x18) * 0.003921569f;
        (f32&)current4[10] = (f32)(s32)(diffuseColor << 16 >> 0x18) * 0.003921569f;
        (f32&)current4[11] = (f32)(u8)diffuseColor * 0.003921569f;
        writer->mCurrent = &current4[12];
    }
    u16 flags = state->mFlags;
    if ((flags & 1) != 0) {
        u16 lightSetIndex = state->mLightSetIndex;
        RenderLightSet* lightSet = &environment->mLightSets[lightSetIndex];
        if ((lightSet->mFlags & 1) != 0 || (flags & 0x200) != 0) {
            writeLightColors(writer, environment, state);
            u32* current5 = writer->mCurrent;
            *current5 = lightSet->mLight.mAmbientColor[2] | lightSet->mLight.mAmbientColor[1] << 0xA | lightSet->mLight.mAmbientColor[0] << 0x14;
            current5[1] = 0xF01C0;
            writer->mCurrent = &current5[2];
        }
    }
}

void H3dMaterial::prepareAndApply(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment)
{
    u32* offsetEnd2;
    u32* offsetEnd;
    if ((state->mFlags & 1) == 0) {
        u32* disableEnd = nn::gr::FragmentLight::makeDisableCommand(writer->mCurrent, true);
        writer->mCurrent = disableEnd;
        if ((state->mFlags & 32) == 0) {
            *disableEnd = 0;
            disableEnd[1] = 0xF004E;
            offsetEnd = &disableEnd[2];
        } else {
            offsetEnd = writePolygonOffset(&environment->mDepthRange, disableEnd, mParams->mPolygonOffset);
        }
        writer->mCurrent = offsetEnd;
    } else {
        u16 lightSetIndex = state->mLightSetIndex;
        nn::gr::FragmentLight* fragmentLight = &environment->mLightSets[lightSetIndex].mLight;
        writeLuts(writer, fragmentLight);
        if ((state->mFlags & 128) == 0) {
            calcLightColors(environment, state);
            fragmentLight->mIsBumpRecalculated = mParams->mFragmentFlags & 1;
            fragmentLight->mClampsHighlights = (u32)(mParams->mFragmentFlags & 2) >> 1;
            fragmentLight->mIsDistribution0Enabled = (u32)(mParams->mFragmentFlags & 4) >> 2;
            fragmentLight->mIsDistribution1Enabled = (u32)(mParams->mFragmentFlags & 8) >> 3;
            fragmentLight->mIsReflectionEnabled = (u32)(mParams->mFragmentFlags & 16) >> 4;
            fragmentLight->mLayerConfig = mParams->mLayerConfig & 0xF;
            fragmentLight->mFresnelSelector = mParams->mFresnelSelector;
            fragmentLight->mBumpMode = mParams->mBumpMode;
            fragmentLight->mBumpTexture = mParams->mBumpTexture;
            u32* commands = state->mCommands[state->mCommandIndex];
            u32* lightEnd = fragmentLight->makeLightCommand(fragmentLight->makeCommand(commands, true));
            if ((state->mFlags & 32) == 0) {
                *lightEnd = 0;
                lightEnd[1] = 0xF004E;
                offsetEnd2 = &lightEnd[2];
            } else {
                offsetEnd2 = writePolygonOffset(&environment->mDepthRange, lightEnd, mParams->mPolygonOffset);
            }
            s32 size = ((s32)((u8*)offsetEnd2 + -(s32)commands) & ~3) + 8;
            u32* paddedEnd = offsetEnd2;
            if ((size & 0xF) != 0) {
                s32 padNum = 4 - ((u32)(size << 0x1C) >> 0x1E);
                if (padNum > 0) {
                    u32* out = &paddedEnd[-1];
                    if ((padNum & 1) != 0) {
                        out[1] = 0;
                        out = &out[1];
                    }
                    s32 pairNum = padNum >> 1;
                    if (pairNum != 0) {
                        do {
                            out[1] = 0;
                            pairNum--;
                            out[2] = 0;
                            out = &out[2];
                        } while (pairNum != 0);
                    }
                    paddedEnd = &paddedEnd[padNum];
                }
            }
            u32* end = writeCommandJump(paddedEnd, true);
            u32* commands2 = state->mCommands[state->mCommandIndex];
            state->mCurrentCommandNum = (s32)((u8*)end + -(s32)commands) >> 2;
            state->mCurrentCommands = commands2;
            state->mFlags = state->mFlags & ~0x100 | 128;
            writer->call(commands2, state->mCurrentCommandNum << 2);
        } else {
            writer->call(state->mCurrentCommands, state->mCurrentCommandNum << 2);
            for (s32 i = 0; i < 8; i++) {
                if (fragmentLight->mIsSourceEnabled[i]) {
                    u8* source = &fragmentLight->mAmbientColor[i * 44];
                    u32* current = writer->mCurrent;
                    s32 header = (source[4] << 4) + 0x144 | (s32)0x803F0000;
                    *current = field<s32>(source, 0x14);
                    current[1] = header;
                    current[2] = field<s32>(source, 0x18);
                    current[3] = field<s32>(source, 0x28);
                    current[4] = field<s32>(source, 0x2C);
                    current[5] = 0;
                    writer->mCurrent = &current[6];
                }
            }
        }
    }
    H3dMaterialParams* params = mParams;
    writer->call(params->mCalledFragmentCommands, params->mFragmentCommandNum << 2);
    writer->call(mTextureCommands, mTextureCommandNum << 2);
    writer->call(state->mTexture0Commands, state->mTexture0CommandNum << 2);
    writer->call(state->mTexture1Commands, state->mTexture1CommandNum << 2);
    writer->call(state->mTexture2Commands, state->mTexture2CommandNum << 2);
}

void H3dMaterial::writeLightLuts(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment)
{
    s32 words[2];
    for (s32 i = 0; (u32)i < 8; i++) {
        u16 lightSetIndex = state->mLightSetIndex;
        H3dLutSampler* spotAttenuationLut = environment->mLightSets[lightSetIndex].mAngleSamplers[i];
        if (spotAttenuationLut) {
            s32 spotHeader = data_006A8518;
            field<s32>(words, 0x0) = ((u8)i << 8) + 0x800;
            field<s32>(words, 0x4) = spotHeader;
            memcpy(writer->mCurrent, words, 8);
            writer->mCurrent = &writer->mCurrent[2];
            writer->call((u32*)field<s32>(spotAttenuationLut, 0x4), field<s32>(spotAttenuationLut, 0x8) << 2);
        }
        u16 lightSetIndex2 = state->mLightSetIndex;
        H3dLutSampler* distanceAttenuationLut = environment->mLightSets[lightSetIndex2].mDistanceSamplers[i];
        if (distanceAttenuationLut) {
            s32 distanceHeader = data_006A8510;
            field<s32>(words, 0x0) = ((u8)i << 8) + 0x1000;
            field<s32>(words, 0x4) = distanceHeader;
            memcpy(writer->mCurrent, words, 8);
            writer->mCurrent = &writer->mCurrent[2];
            writer->call((u32*)field<s32>(distanceAttenuationLut, 0x4), field<s32>(distanceAttenuationLut, 0x8) << 2);
        }
    }
}

void H3dMaterial::writeLuts(CommandWriter* writer, nn::gr::FragmentLight* light)
{
    s32 isAbsolute[2];
    u32* current = writer->mCurrent;
    memcpy(current, (void*)mParams->mLutInputCommands, 0x18);
    writer->mCurrent = &writer->mCurrent[6];
    s32 inputs = current[2] & ~0x700;
    current[2] = inputs;
    current[2] = inputs | light->mSpotLutInput << 8;
    s32 scales = current[4] & ~0x700;
    current[4] = scales;
    current[4] = scales | light->mSpotLutScale << 8;
    for (s32 i = 0; i < 6; i++) {
        void* lut = mParams->mLuts[i];
        if (lut) {
            field<u8>(isAbsolute, i) = field<u8>(lut, 0x0) & 1;
            memcpy(writer->mCurrent, (void*)(((u8)i << 3) + (s32)data_006A851C), 8);
            writer->mCurrent = &writer->mCurrent[2];
            writer->call((u32*)field<s32>(lut, 0x4), field<s32>(lut, 0x8) << 2);
        }
    }
    u8 isAbsolute1 = field<u8>(isAbsolute, 0x1);
    u8 isAbsolute2 = field<u8>(isAbsolute, 0x2);
    u8 isAbsolute5 = field<u8>(isAbsolute, 0x5);
    u8 isAbsolute4 = field<u8>(isAbsolute, 0x4);
    u8 isAbsolute3 = field<u8>(isAbsolute, 0x3);
    *current = (field<u8>(isAbsolute, 0x0) == 0 ? 1 : 0) << 1 | (isAbsolute1 == 0 ? 1 : 0) << 5 | (!light->mIsSpotLutAbsolute ? 1 : 0) << 9 | (isAbsolute2 == 0 ? 1 : 0) << 0xD | (isAbsolute5 == 0 ? 1 : 0) << 0x11 | (isAbsolute4 == 0 ? 1 : 0) << 0x15 | (isAbsolute3 == 0 ? 1 : 0) << 0x19;
}

void H3dMaterial::applyDirectly(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment)
{
    u32* offsetEnd;
    if ((state->mFlags & 1) == 0) {
        u32* disableEnd = nn::gr::FragmentLight::makeDisableCommand(writer->mCurrent, true);
        writer->mCurrent = disableEnd;
        if ((state->mFlags & 32) == 0) {
            *disableEnd = 0;
            disableEnd[1] = 0xF004E;
            writer->mCurrent = &disableEnd[2];
        } else {
            writer->mCurrent = writePolygonOffset(&environment->mDepthRange, disableEnd, mParams->mPolygonOffset);
        }
    } else {
        u16 lightSetIndex = state->mLightSetIndex;
        nn::gr::FragmentLight* fragmentLight = &environment->mLightSets[lightSetIndex].mLight;
        writeLuts(writer, fragmentLight);
        calcLightColors(environment, state);
        fragmentLight->mIsBumpRecalculated = mParams->mFragmentFlags & 1;
        fragmentLight->mClampsHighlights = (u32)(mParams->mFragmentFlags & 2) >> 1;
        fragmentLight->mIsDistribution0Enabled = (u32)(mParams->mFragmentFlags & 4) >> 2;
        fragmentLight->mIsDistribution1Enabled = (u32)(mParams->mFragmentFlags & 8) >> 3;
        fragmentLight->mIsReflectionEnabled = (u32)(mParams->mFragmentFlags & 16) >> 4;
        fragmentLight->mLayerConfig = mParams->mLayerConfig & 0xF;
        fragmentLight->mFresnelSelector = mParams->mFresnelSelector;
        fragmentLight->mBumpMode = mParams->mBumpMode;
        fragmentLight->mBumpTexture = mParams->mBumpTexture;
        u32* lightEnd = fragmentLight->makeLightCommand(fragmentLight->makeCommand(writer->mCurrent, true));
        if ((state->mFlags & 32) == 0) {
            *lightEnd = 0;
            lightEnd[1] = 0xF004E;
            offsetEnd = &lightEnd[2];
        } else {
            offsetEnd = writePolygonOffset(&environment->mDepthRange, lightEnd, mParams->mPolygonOffset);
        }
        writer->mCurrent = offsetEnd;
    }
    H3dMaterialParams* params = mParams;
    writer->call(params->mCalledFragmentCommands, params->mFragmentCommandNum << 2);
    writer->call(mTextureCommands, mTextureCommandNum << 2);
    writer->call(state->mTexture0Commands, state->mTexture0CommandNum << 2);
    writer->call(state->mTexture1Commands, state->mTexture1CommandNum << 2);
    writer->call(state->mTexture2Commands, state->mTexture2CommandNum << 2);
}

void H3dMaterial::writeLightColors(CommandWriter* writer, RenderEnvironment* environment, H3dMaterialState* state)
{
    u16 lightSetIndex = state->mLightSetIndex;
    s32 i = 0;
    nn::gr::FragmentLight* light = &environment->mLightSets[lightSetIndex].mLight;
    if ((mParams->mFragmentFlags & 16) == 0) {
        do {
            if (light->mIsSourceEnabled[i]) {
                u16 lightSetIndex2 = state->mLightSetIndex;
                s32 colors = (s32)((u8*)environment->mLightSets + lightSetIndex2 * 632 + i * 16);
                u8* source = &light->mAmbientColor[i * 44];
                source[11] = (u32)((s16)field<u8>(colors, 0x1B4) * (s16)field<u8>(state, 0x40)) >> 8;
                source[12] = (u32)((s16)field<u8>(colors, 0x1B5) * (s16)field<u8>(state, 0x41)) >> 8;
                source[13] = (u32)((s16)field<u8>(colors, 0x1B6) * (s16)field<u8>(state, 0x42)) >> 8;
                source[8] = (u32)((s16)field<u8>(colors, 0x1B8) * (s16)field<u8>(state, 0x44)) >> 8;
                source[9] = (u32)((s16)field<u8>(colors, 0x1B9) * (s16)field<u8>(state, 0x45)) >> 8;
                source[10] = (u32)((s16)field<u8>(colors, 0x1BA) * (s16)field<u8>(state, 0x46)) >> 8;
                source[14] = (u32)((s16)field<u8>(colors, 0x1BC) * (s16)field<u8>(state, 0x48)) >> 8;
                source[15] = (u32)((s16)field<u8>(colors, 0x1BD) * (s16)field<u8>(state, 0x49)) >> 8;
                source[16] = (u32)((s16)field<u8>(colors, 0x1BE) * (s16)field<u8>(state, 0x4A)) >> 8;
                source[17] = (u32)((s16)field<u8>(colors, 0x1C0) * (s16)field<u8>(state, 0x4C)) >> 8;
                source[18] = (u32)((s16)field<u8>(colors, 0x1C1) * (s16)field<u8>(state, 0x4D)) >> 8;
                source[19] = (u32)((s16)field<u8>(colors, 0x1C2) * (s16)field<u8>(state, 0x4E)) >> 8;
                source[6] = (u32)(mParams->mFragmentFlags & 32) >> 5;
                source[7] = (u32)(mParams->mFragmentFlags & 64) >> 6;
                writer->mCurrent = ((nn::gr::LightSource*)&source[4])->makeColorCommand(writer->mCurrent);
            }
            i++;
        } while ((u32)i < 8);
    } else {
        do {
            if (light->mIsSourceEnabled[i]) {
                u16 lightSetIndex3 = state->mLightSetIndex;
                s32 colors2 = (s32)((u8*)environment->mLightSets + lightSetIndex3 * 632 + i * 16);
                u8* source2 = &light->mAmbientColor[i * 44];
                source2[11] = (u32)((s16)field<u8>(colors2, 0x1B4) * (s16)field<u8>(state, 0x40)) >> 8;
                source2[12] = (u32)((s16)field<u8>(colors2, 0x1B5) * (s16)field<u8>(state, 0x41)) >> 8;
                source2[13] = (u32)((s16)field<u8>(colors2, 0x1B6) * (s16)field<u8>(state, 0x42)) >> 8;
                source2[8] = (u32)((s16)field<u8>(colors2, 0x1B8) * (s16)field<u8>(state, 0x44)) >> 8;
                source2[9] = (u32)((s16)field<u8>(colors2, 0x1B9) * (s16)field<u8>(state, 0x45)) >> 8;
                source2[10] = (u32)((s16)field<u8>(colors2, 0x1BA) * (s16)field<u8>(state, 0x46)) >> 8;
                source2[14] = (u32)((s16)field<u8>(colors2, 0x1BC) * (s16)field<u8>(state, 0x48)) >> 8;
                source2[15] = (u32)((s16)field<u8>(colors2, 0x1BD) * (s16)field<u8>(state, 0x49)) >> 8;
                source2[16] = (u32)((s16)field<u8>(colors2, 0x1BE) * (s16)field<u8>(state, 0x4A)) >> 8;
                source2[17] = field<u8>(colors2, 0x1C0);
                source2[18] = field<u8>(colors2, 0x1C1);
                source2[19] = field<u8>(colors2, 0x1C2);
                source2[6] = (u32)(mParams->mFragmentFlags & 32) >> 5;
                source2[7] = (u32)(mParams->mFragmentFlags & 64) >> 6;
                writer->mCurrent = ((nn::gr::LightSource*)&source2[4])->makeColorCommand(writer->mCurrent);
            }
            i++;
        } while ((u32)i < 8);
    }
    u16 lightSetIndex4 = state->mLightSetIndex;
    RenderLightSet* lightSet = &environment->mLightSets[lightSetIndex4];
    s32 red = field<u8>(state, 0x3C) + ((u32)((s16)field<u8>(state, 0x40) * (s16)field<u8>(lightSet, 0x234)) >> 8);
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    light->mAmbientColor[0] = red;
    s32 green = field<u8>(state, 0x3D) + ((u32)((s16)field<u8>(state, 0x41) * (s16)field<u8>(lightSet, 0x235)) >> 8);
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    light->mAmbientColor[1] = green;
    s32 blue = field<u8>(state, 0x3E) + ((u32)((s16)field<u8>(state, 0x42) * (s16)field<u8>(lightSet, 0x236)) >> 8);
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    light->mAmbientColor[2] = blue;
}

void H3dMesh::draw(CommandWriter* writer)
{
    writer->call(mEnableCommands, mEnableCommandNum << 2);
    H3dSubMesh* subMeshes = mSubMeshes;
    s32 subMeshNum = mSubMeshNum;
    if (subMeshes != &subMeshes[subMeshNum]) writer->call(subMeshes->mCommands, subMeshes->mCommandNum << 2);
    writer->call(mDisableCommands, mDisableCommandNum << 2);
}

void H3dMesh::drawVisibleRigid(CommandWriter* writer, H3dSkeletonState* skeleton, VisibleRuns* runs, nn::gr::BindSymbol* matrix)
{
    writer->call(mEnableCommands, mEnableCommandNum << 2);
    H3dModel* model = mModel;
    u32* command = writer->mCurrent;
    s32 meshOffset = (s32)((u8*)this + -(s32)model->mMeshes);
    s32 quotient = (s32)((join(0, meshOffset) + (s64)(s32)(s32)0x92492493 * meshOffset) >> 32);
    sead::Matrix34f* matrices = skeleton->mMatrices;
    u16 matrixIndex = model->mCullings[(quotient >> 5) + (quotient >> 0x1F) * -1].mMatrixIndex;
    *command = matrix->mStart | (s32)0x80000000;
    command[1] = 0xF02C0;
    writeMatrixUniform(&command[2], &matrices[matrixIndex], 0xBF02C1);
    writer->mCurrent = &command[16];
    H3dModel* model2 = mModel;
    s32 meshOffset2 = (s32)((u8*)this + -(s32)model2->mMeshes);
    s32 quotient2 = (s32)((join(0, meshOffset2) + (s64)(s32)(s32)0x92492493 * meshOffset2) >> 32);
    command[16] = model2->mCullings[(quotient2 >> 5) + (quotient2 >> 0x1F) * -1].mShaderBools | 0x7FFF0000;
    command[17] = 0xF02B0;
    writer->mCurrent = &command[18];
    u8 num = runs->mNum;
    s32 i = 0;
    if (num != 0) {
        do {
            u32* drawCommand = writer->mCurrent;
            H3dIndexRun* run = &runs->mRuns[i];
            i++;
            f32 bufferOffset = flt(run->mIndexBuffer);
            s32 count = run->mCount;
            *drawCommand = 1;
            drawCommand[1] = 0xF025F;
            (f32&)drawCommand[2] = bufferOffset;
            drawCommand[3] = 0xF0227;
            drawCommand[4] = count;
            drawCommand[5] = 0xF0228;
            drawCommand[6] = 0;
            drawCommand[7] = 0x10245;
            drawCommand[8] = 1;
            drawCommand[9] = 0xF022F;
            drawCommand[10] = 1;
            drawCommand[11] = 0xF0245;
            drawCommand[12] = 1;
            drawCommand[13] = 0xF0231;
            drawCommand[14] = 0;
            drawCommand[15] = 0x8025E;
            drawCommand[16] = 0;
            drawCommand[17] = 0x8025E;
            writer->mCurrent = &drawCommand[18];
        } while ((u32)i < num);
    }
    writer->call(mDisableCommands, mDisableCommandNum << 2);
}

void H3dMesh::drawSkinned(CommandWriter* writer, H3dSkeletonState* skeleton, nn::gr::BindSymbol* matrices)
{
    s32 skinMatrices[240];
    s32 boneMatrices[16];
    s32 work[232];
    u32* commandEnd;
    writer->call(mEnableCommands, mEnableCommandNum << 2);
    s32 subMeshNum = mSubMeshNum;
    H3dSubMesh* subMeshes = mSubMeshes;
    H3dSubMesh* endSubMesh = &subMeshes[subMeshNum];
    field<s32>(work, 0x390) = (s32)endSubMesh;
    if (endSubMesh != subMeshes) {
        do {
            u8 skinning = subMeshes->mSkinning;
            if ((skinning & 1) == 0) {
                if ((skinning & 2) != 0) {
                    s32 i = 0;
                    if (subMeshes->mBoneIndexNum > 0) {
                        do {
                            u16 boneIndex = subMeshes->mBoneIndices[i];
                            s32 row = i * 3;
                            i++;
                            s32 boneMatrix = (s32)boneMatrices + (row << 4);
                            sead::Matrix34f* source = &skeleton->mMatrices[boneIndex];
                            f32 m = source->m[0][1];
                            f32 m2 = source->m[0][2];
                            f32 m3 = source->m[0][3];
                            f32 m4 = source->m[1][0];
                            f32 m5 = source->m[1][1];
                            f32 m6 = source->m[1][2];
                            f32 m7 = source->m[1][3];
                            field<f32>(boneMatrix, 0x0) = source->m[0][0];
                            field<f32>(boneMatrix, 0x4) = m;
                            field<f32>(boneMatrix, 0x8) = m2;
                            field<f32>(boneMatrix, 0xC) = m3;
                            field<f32>(boneMatrix, 0x10) = m4;
                            field<f32>(boneMatrix, 0x14) = m5;
                            field<f32>(boneMatrix, 0x18) = m6;
                            field<f32>(boneMatrix, 0x1C) = m7;
                            s32 m8 = bits(source->m[2][1]);
                            s32 m9 = bits(source->m[2][2]);
                            s32 m10 = bits(source->m[2][3]);
                            field<s32>(boneMatrix, 0x20) = bits(source->m[2][0]);
                            field<s32>(boneMatrix, 0x2C) = m10;
                            field<s32>(boneMatrix, 0x24) = m8;
                            field<s32>(boneMatrix, 0x28) = m9;
                        } while (subMeshes->mBoneIndexNum > i);
                    }
                    u16 boneIndexNum = subMeshes->mBoneIndexNum;
                    u32* current2 = writer->mCurrent;
                    s32 rowNum = boneIndexNum * 3;
                    *current2 = matrices->mStart | (s32)0x80000000;
                    current2[1] = 0xF02C0;
                    current2[2] = field<s32>(boneMatrices, 0xC);
                    current2[3] = 0xF02C0 | 0xF02C0 >> 0x13 | (rowNum << 0x16) + (s32)(s32)0xFFF00000;
                    current2[4] = field<s32>(boneMatrices, 0x8);
                    current2[5] = field<s32>(boneMatrices, 0x4);
                    current2[6] = field<s32>(boneMatrices, 0x0);
                    u32* uniformEnd = &current2[7];
                    if (rowNum - 1 > 0) {
                        s32 restNum = rowNum - 1;
                        s32 w = (s32)boneMatrices + 0x1C;
                        s32 z = (s32)boneMatrices + 0x18;
                        s32 y = (s32)boneMatrices + 0x14;
                        u32* out = uniformEnd;
                        s32 x_ = (s32)boneMatrices + 16;
                        do {
                            restNum--;
                            (f32&)*out = field<f32>(w, 0x0);
                            w += 16;
                            (f32&)out[1] = field<f32>(z, 0x0);
                            z += 16;
                            (f32&)out[2] = field<f32>(y, 0x0);
                            y += 16;
                            (f32&)out[3] = field<f32>(x_, 0x0);
                            x_ += 16;
                            out = &out[4];
                        } while (restNum != 0);
                        uniformEnd = &uniformEnd[rowNum * 4 - 4];
                    }
                    *uniformEnd = 0;
                    writer->mCurrent = &uniformEnd[1];
                    goto LC1;
                }
                u32* current = writer->mCurrent;
                sead::Matrix34f* nodeMatrices = skeleton->mMatrices;
                u16 boneIndex2 = subMeshes->mBoneIndices[0];
                *current = matrices->mStart | (s32)0x80000000;
                current[1] = 0xF02C0;
                writeMatrixUniform(&current[2], &nodeMatrices[boneIndex2], 0xBF02C1);
                commandEnd = &current[16];
            } else {
                u16 boneIndexNum2 = subMeshes->mBoneIndexNum;
                for (s32 j = 0; boneIndexNum2 > j; j++) {
                    u16 boneIndex3 = subMeshes->mBoneIndices[j];
                    nn::math::MTX34Mult((sead::Matrix34f*)((s32)skinMatrices + j * 0x30), &skeleton->mMatrices[boneIndex3], &mModel->mBones[boneIndex3].mInverseBindMatrix);
                    boneIndexNum2 = subMeshes->mBoneIndexNum;
                }
                s32 rowNum2 = (u16)boneIndexNum2 * 3;
                u32* current3 = writer->mCurrent;
                *current3 = matrices->mStart | (s32)0x80000000;
                current3[1] = 0xF02C0;
                current3[2] = field<s32>(skinMatrices, 0xC);
                current3[3] = 0xF02C0 | 0xF02C0 >> 0x13 | (rowNum2 << 0x16) + (s32)(s32)0xFFF00000;
                current3[4] = field<s32>(skinMatrices, 0x8);
                current3[5] = field<s32>(skinMatrices, 0x4);
                current3[6] = field<s32>(skinMatrices, 0x0);
                u32* uniformEnd2 = &current3[7];
                if (rowNum2 - 1 > 0) {
                    s32 restNum2 = rowNum2 - 1;
                    u32* out2 = uniformEnd2;
                    s32 w2 = (s32)skinMatrices + 0x1C;
                    s32 z2 = (s32)skinMatrices + 0x18;
                    s32 y2 = (s32)skinMatrices + 0x14;
                    s32 x2_ = (s32)skinMatrices + 16;
                    do {
                        restNum2--;
                        (f32&)*out2 = field<f32>(w2, 0x0);
                        w2 += 16;
                        (f32&)out2[1] = field<f32>(z2, 0x0);
                        z2 += 16;
                        (f32&)out2[2] = field<f32>(y2, 0x0);
                        y2 += 16;
                        (f32&)out2[3] = field<f32>(x2_, 0x0);
                        x2_ += 16;
                        out2 = &out2[4];
                    } while (restNum2 != 0);
                    uniformEnd2 = &uniformEnd2[rowNum2 * 4 - 4];
                }
                *uniformEnd2 = 0;
                commandEnd = &uniformEnd2[1];
            }
            writer->mCurrent = commandEnd;
        LC1:;
            u32* commands = subMeshes->mCommands;
            s32 commandSize = subMeshes->mCommandNum << 2;
            if (commands) {
                u32* current4 = writer->mCurrent;
                u32* paddedEnd = padCommands(current4, ((s32)((u8*)current4 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                writer->mCurrent = paddedEnd;
                u32* callEnd = writeCommandCall(paddedEnd, (u32**)((s32)work + 0x38C), commands, commandSize);
                u32* blockSizeAddress = writer->mBlockSizeAddress;
                writer->mCurrent = callEnd;
                if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)callEnd + -(s32)writer->mBlockStart) >> 3;
                u32* blockStart = writer->mCurrent;
                s32 sizeAddress = field<s32>(work, 0x38C);
                s32 firstBlockSize = writer->mFirstBlockSize;
                writer->mBlockStart = blockStart;
                writer->mBlockSizeAddress = (u32*)sizeAddress;
                if (firstBlockSize == 0) writer->mFirstBlockSize = (s32)((u8*)blockStart + -(s32)writer->mStart) & ~3;
            }
            subMeshes = (H3dSubMesh*)((u8*)subMeshes + 0x34);
        } while ((u32)field<s32>(work, 0x390) != (u32)(s32)subMeshes);
    }
    writer->call(mDisableCommands, mDisableCommandNum << 2);
}

void H3dMesh::drawVisible(CommandWriter* writer, VisibleRuns* runs)
{
    writer->call(mEnableCommands, mEnableCommandNum << 2);
    H3dModel* model = mModel;
    s32 meshOffset = (s32)((u8*)this + -(s32)model->mMeshes);
    s32 quotient = (s32)((join(0, meshOffset) + (s64)(s32)(s32)0x92492493 * meshOffset) >> 32);
    u32* command = writer->mCurrent;
    *command = model->mCullings[(quotient >> 5) + (quotient >> 0x1F) * -1].mShaderBools | 0x7FFF0000;
    command[1] = 0xF02B0;
    u32* drawCommand = &command[2];
    writer->mCurrent = drawCommand;
    u8 num = runs->mNum;
    s32 i = 0;
    if (num != 0) {
        do {
            H3dIndexRun* run = &runs->mRuns[i];
            i++;
            f32 bufferOffset = flt(run->mIndexBuffer);
            s32 count = run->mCount;
            *drawCommand = 1;
            drawCommand[1] = 0xF025F;
            (f32&)drawCommand[2] = bufferOffset;
            drawCommand[3] = 0xF0227;
            drawCommand[4] = count;
            drawCommand[5] = 0xF0228;
            drawCommand[6] = 0;
            drawCommand[7] = 0x10245;
            drawCommand[8] = 1;
            drawCommand[9] = 0xF022F;
            drawCommand[10] = 1;
            drawCommand[11] = 0xF0245;
            drawCommand[12] = 1;
            drawCommand[13] = 0xF0231;
            drawCommand[14] = 0;
            drawCommand[15] = 0x8025E;
            drawCommand[16] = 0;
            drawCommand[17] = 0x8025E;
            drawCommand = &drawCommand[18];
            writer->mCurrent = drawCommand;
        } while ((u32)i < num);
    }
    writer->call(mDisableCommands, mDisableCommandNum << 2);
}
