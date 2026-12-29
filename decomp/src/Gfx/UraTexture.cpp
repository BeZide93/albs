#include "Cutscene/DemoStartFadeCommand.hpp"
#include "Gfx/FrameBuffer.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/OffscreenMgrSetDepthBuffer.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/UraTexture.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/AppFramework.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void UraTexture::clear(bool isByCpu)
{
    if (mIsDrawRequested) {
        u32 flags = mFlags;
        if (!isByCpu) {
            if ((s32)(flags & 0x10000000) != 0) {
                mRenderBuffer.clear(3, 0);
                return;
            }
            mRenderBuffer.mClearDepth = 1.0f;
            mRenderBuffer.clear(2, 0);
            return;
        }
        if ((s32)(flags << 3) >= 0) __aeabi_memset((void*)mRenderBuffer.mColorAddress, mColorSize, 0xFF);
    }
}

void UraTexture::copyToFrameBuffer()
{
    if (mIsEnabled) {
        sead::FrameBuffer* topFrameBuffer = sSceneMgr->mFramework->mTopFrameBuffer;
        vcall<void>(topFrameBuffer, 0x14, 2, (s32)&sBlack, 0, 1.0f);
        s32 colorSize = mColorSize;
        if ((s32)(mFlags & 0x10000000) == 0) {
            flushDataCache((void*)mRenderBuffer.mColorAddress, colorSize);
            nngxAddVramDmaCommand((void*)mRenderBuffer.mColorAddress, (void*)topFrameBuffer->unk1C.mColorAddress, mColorSize);
            return;
        }
        nngxAddBlockImageCopyCommand((void*)mRenderBuffer.mColorAddress, colorSize, 0, (void*)topFrameBuffer->unk1C.mColorAddress, colorSize, 0, colorSize);
    }
}

void UraTexture::draw(CommandWriter* writer)
{
    u32* sizeAddress;
    if (!mIsDrawRequested) return;
    StereoRenderCamera* camera = sWorldRenderer->getCamera();
    WorldRenderer* sWorldRenderer2 = sWorldRenderer;
    sWorldRenderer2->selectCamera(!mIsLeftEye ? 1 : 0, 0);
    sead::Matrix34f* viewMatrix = &sWorldRenderer2->mViewCamera->mMatrix;
    sead::Matrix44f* projectionMatrix = sWorldRenderer2->mProjection->getDeviceProjectionMatrix();
    u32* current = writer->mCurrent;
    memcpy(current, mBindCommands.mCommands, mBindCommands.mNum << 2);
    u32* afterBind = &current[mBindCommands.mNum];
    writer->mCurrent = afterBind;
    RenderViewport* viewport = mViewport;
    u32* commands = viewport->mCommands;
    s32 commandSize = viewport->mCommandNum << 2;
    if (commands) {
        u32* callStart = padCommands(afterBind, ((s32)((u8*)afterBind + -(s32)writer->mBlockStart) & ~3) + 0x18);
        writer->mCurrent = callStart;
        u32* afterCall = writeCommandCall(callStart, &sizeAddress, commands, commandSize);
        u32* blockSizeAddress = writer->mBlockSizeAddress;
        writer->mCurrent = afterCall;
        if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)afterCall + -(s32)writer->mBlockStart) >> 3;
        u32* blockStart = writer->mCurrent;
        s32 nextSizeAddress = (s32)sizeAddress;
        s32 firstBlockSize = writer->mFirstBlockSize;
        writer->mBlockStart = blockStart;
        writer->mBlockSizeAddress = (u32*)nextSizeAddress;
        if (firstBlockSize == 0) writer->mFirstBlockSize = (s32)((u8*)blockStart + -(s32)writer->mStart) & ~3;
    }
    writer->mCurrent = sWorldRenderer2->writeCameraUniforms(writer->mCurrent, viewMatrix, projectionMatrix);
    sWorldRenderer2->selectList(0);
    sWorldRenderer2->drawPass(&writer->mCurrent, camera, 2);
    mIsDrawRequested = false;
    sOffscreenMgr->remove(this);
}

UraTexture::~UraTexture()
{
}
