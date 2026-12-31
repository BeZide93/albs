#include "Gfx/ModelTextureCreate.hpp"

#include "Effect/Emitter.hpp"
#include "Gfx/FrameBuffer.hpp"
#include "Gfx/GfxMemoryMgr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/OffscreenMgrSetDepthBuffer.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/TextureType.hpp"
#include "Heap/Heap.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006F5880[];
extern u8 data_006F6AEC[];

void ModelTexture::create(s32 width, s32 height, s32 maxModels, bool hasAlpha, sead::Heap* heap, s32 depthAddress)
{
    s32 colorAddress;
    f32 x;
    void* frameBuffer;
    sead::Heap* heap2;
    s32 v4;
    s32 v5;
    s32 v12;
    s32 v16;
    s32 v13;
    s32 v14;
    GfxMemoryMgr* sGfxMemoryMgr2;
    s32 v15;
    s32 textureWidth = width + 7 & ~7;
    s32 textureHeight = height + 7 & ~7;
    s32 format = hasAlpha ? 0 : 3;
    mRenderBuffer.mColorFormat = format;
    s32 colorSize = (format != 0 && (format == 2 || format == 3 || format == 4) ? 2 : 4) * textureWidth * textureHeight;
    mColorSize = colorSize;
    if (!heap) {
        sead::Heap* currentHeap = sGameResourceMgr->mCurrentHeap;
        bool fitsInA = sGfxMemoryMgr->canAllocateA(colorSize, 128);
        if (!fitsInA) {
            s32 fitsInB = sGfxMemoryMgr->canAllocateB(mColorSize, 128);
            u32 flags = mFlags;
            mFlags = fitsInB != 0 ? (s32)(flags | 0x10000000) : (s32)(flags & ~0x10000000);
            if (fitsInB == 0) {
                colorSize = mColorSize;
                v5 = 128;
                v4 = field<s32>(field<s32>(currentHeap, 0x0), 0x18);
                heap2 = currentHeap;
                goto L67;
            }
            v12 = 0x101;
            v13 = 0;
            v14 = mColorSize;
            sGfxMemoryMgr2 = sGfxMemoryMgr;
            v15 = field<s32>(field<s32>(sGfxMemoryMgr2, 0x0), 0x8);
            v16 = 0x30000;
        } else {
            v12 = 0x101;
            v13 = 0;
            mFlags |= 0x10000000;
            v14 = mColorSize;
            sGfxMemoryMgr2 = sGfxMemoryMgr;
            v15 = field<s32>(field<s32>(sGfxMemoryMgr2, 0x0), 0x8);
            v16 = 0x20000;
        }
        colorAddress = ((s32 (*)(s32, s32, s32, s32, s32))v15)((s32)sGfxMemoryMgr2, v16, v12, v13, v14);
        goto L3A;
    }
    heap2 = heap;
    v4 = field<s32>(field<s32>(heap2, 0x0), 0x18);
    v5 = 128;
L67:;
    colorAddress = ((s32 (*)(s32, s32, s32))v4)((s32)heap2, colorSize, v5);
L3A:;
    mRenderBuffer.mColorAddress = colorAddress;
    mRenderBuffer.mColorWidth = textureWidth;
    mRenderBuffer.mColorHeight = textureHeight;
    mRenderBuffer.mIsBlock32 = false;
    memcpy((void*)mRenderBuffer.mClearColor, (void*)mClearColor, 16);
    mRenderBuffer.mClearColor[0] = 0.0f;
    mRenderBuffer.mClearColor[1] = 0.0f;
    mRenderBuffer.mClearColor[2] = 0.0f;
    mRenderBuffer.mClearColor[3] = 0.0f;
    if (depthAddress == 0) {
        sOffscreenMgr->setDepthBuffer(&mRenderBuffer, textureWidth, textureHeight);
    } else {
        mRenderBuffer.mDepthAddress = depthAddress;
        mRenderBuffer.mDepthFormat = 0;
        mRenderBuffer.mDepthWidth = textureWidth;
        mRenderBuffer.mDepthHeight = textureHeight;
    }
    u32 flags2 = mFlags;
    mFlags = (u32)(mRenderBuffer.mDepthAddress + (s32)(s32)0xE1000000) < 0x600000 ? (s32)(flags2 | 0x8000000) : (s32)(flags2 & ~0x8000000);
    mRenderBuffer.mWidth = textureWidth;
    mRenderBuffer.mHeight = textureHeight;
    void* p = operator new(0x64);
    if (!p) {
        frameBuffer = NULL;
    } else {
        frameBuffer = p;
        field<f32>(p, 0x4) = (f32)textureWidth;
        field<f32>(p, 0x8) = (f32)textureHeight;
        field<s32>(p, 0x0) = (s32)data_006F6AEC;
        f32 x17 = 0.0f + (f32)textureWidth;
        f32 x18 = 0.0f + (f32)textureHeight;
        if (0.0f < x17) {
            field<f32>(p, 0xC) = 0.0f;
        } else {
            field<f32>(p, 0xC) = x17;
            x17 = 0.0f;
        }
        field<f32>(p, 0x14) = x17;
        if (!(0.0f < x18)) {
            field<f32>(p, 0x10) = x18;
            field<f32>(p, 0x18) = 0.0f;
        } else {
            field<f32>(p, 0x10) = 0.0f;
            field<f32>(p, 0x18) = x18;
        }
        field<s32>(frameBuffer, 0x0) = (s32)data_006F5880;
        memcpy((u8*)frameBuffer + 0x1C, &mRenderBuffer, 0x48);
        field<s32>(frameBuffer, 0x1C) = mRenderBuffer.mColorAddress;
        field<u8>(frameBuffer, 0x20) = mRenderBuffer.mColorFormat;
        field<u8>(frameBuffer, 0x21) = mRenderBuffer.mIsBlock32;
        field<s32>(frameBuffer, 0x24) = mRenderBuffer.mColorWidth;
        field<s32>(frameBuffer, 0x28) = mRenderBuffer.mColorHeight;
        memcpy((u8*)frameBuffer + 0x2C, (void*)mRenderBuffer.mClearColor, 16);
        field<s32>(frameBuffer, 0x40) = mRenderBuffer.mDepthAddress;
        field<u8>(frameBuffer, 0x44) = mRenderBuffer.mDepthFormat;
        field<s32>(frameBuffer, 0x48) = mRenderBuffer.mDepthWidth;
        field<s32>(frameBuffer, 0x4C) = mRenderBuffer.mDepthHeight;
        field<s32>(frameBuffer, 0x50) = bits(mRenderBuffer.mClearDepth);
        field<u8>(frameBuffer, 0x54) = mRenderBuffer.mClearStencil;
        field<s32>(frameBuffer, 0x5C) = mRenderBuffer.mWidth;
        field<s32>(frameBuffer, 0x60) = mRenderBuffer.mHeight;
    }
    mFrameBuffer = (sead::FrameBuffer*)frameBuffer;
    void* bindBuffer = operator new[](0x60, NULL, 4);
    if (bindBuffer) {
        mBindCommands.mCommands = (s32*)bindBuffer;
        mBindCommands.mNum = 0;
        mBindCommands.mMax = 0x18;
    }
    s32* commands = mBindCommands.mCommands;
    s32 bindCommandNum = mRenderBuffer.makeBindCommands((s32)commands, 3, false) - (s32)commands >> 2;
    if ((u32)mBindCommands.mMax >= (u32)bindCommandNum) mBindCommands.mNum = bindCommandNum;
    nn::gr::TextureUnit textureUnit;
    textureUnit.mType = cTextureType_2D;
    textureUnit.mAddress = nngxGetPhysicalAddr((void*)mRenderBuffer.mColorAddress);
    textureUnit.mFormat = hasAlpha ? 0 : 3;
    textureUnit.mWrapS = 0;
    textureUnit.mWidth = textureWidth;
    textureUnit.mWrapT = 0;
    textureUnit.mHeight = textureHeight;
    void* textureBuffer = operator new[](0xC8, NULL, 4);
    if (textureBuffer) {
        mTextureCommands.mCommands = (s32*)textureBuffer;
        mTextureCommands.mNum = 0;
        mTextureCommands.mMax = 0x32;
    }
    s32* commands2 = mTextureCommands.mCommands;
    s32 textureCommandNum = (s32)((u8*)textureUnit.makeFullCommand((u32*)commands2, true) + -(s32)commands2) >> 2;
    if ((u32)mTextureCommands.mMax >= (u32)textureCommandNum) mTextureCommands.mNum = textureCommandNum;
    mViewport = new RenderViewport(mFrameBuffer, false);
    s32 v35 = mFlags | 8;
    mFlags = v35;
    if (v35 << 0x1C < 0) {
        mFlags = v35 & ~8;
        RenderViewport* viewport = mViewport;
        f32 halfHeight = 1.0f / mScale;
        f32 y = viewport->mMin.y;
        f32 x41 = viewport->mMax.x - viewport->mMin.x;
        f32 y2 = viewport->mMax.y;
        mProjection.m[0][1] = 0.0f;
        mProjection.m[0][2] = 0.0f;
        mProjection.m[1][0] = 0.0f;
        mProjection.m[1][2] = 0.0f;
        mProjection.m[2][0] = 0.0f;
        mProjection.m[2][1] = 0.0f;
        mProjection.m[3][0] = 0.0f;
        mProjection.m[3][1] = 0.0f;
        mProjection.m[3][2] = 0.0f;
        mProjection.m[3][3] = 1.0f;
        f32 aspect = x41 / (y2 - y);
        f32 x43 = -(aspect * halfHeight);
        f32 x44 = 1.0f / (halfHeight - -halfHeight);
        f32 x45 = 1.0f / (aspect * halfHeight - x43);
        mProjection.m[0][0] = x45 * 2.0f;
        mProjection.m[0][3] = -((aspect * halfHeight + x43) * x45);
        mProjection.m[1][1] = x44 * 2.0f;
        mProjection.m[1][3] = -((halfHeight + -halfHeight) * x44);
        mProjection.m[2][2] = 0.025f;
        mProjection.m[2][3] = -0.25f;
    }
    sead::allocatePtrArrayBuffer(&mModels, maxModels, NULL, 4);
}
