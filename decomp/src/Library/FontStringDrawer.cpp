#include "Library/FontStringDrawer.hpp"

#include "Library/Gfx/NngxCommand.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

nngx::Command* nw::font::StringDrawer::drawEnd(nngx::Command* command, s32 flags)
{
    nngx::Command* end = command;
    mIsDrawing = false;
    mSharedUniformNum = 0;
    mSharedUniformStart = 0;
    mRectUniformNum = 0;
    mRectUniformStart = 0;
    if ((flags & 1) == 0) {
        s32 size = mFinishCommands.mSize;
        memcpy(end, mFinishCommands.mBuffer, size);
        end = (nngx::Command*)((u8*)end + (size & ~3));
    }
    return end;
}

nngx::Command* nw::font::StringDrawer::drawBegin(nngx::Command* command, s32 flags)
{
    if ((flags & 1) == 0) {
        command->mValue = 0;
        command->mHeader = 0x2006F;
        field<s32>(command, 0x8) = 0;
        field<s32>(command, 0xC) = 0x200080;
        field<s32>(command, 0x10) = 0;
        field<s32>(command, 0x14) = 0;
        field<s32>(command, 0x18) = 0x1000;
        field<s32>(command, 0x1C) = 0xB0080;
        s32 size = mSetupCommands.mSize;
        memcpy((u8*)command + 0x20, mSetupCommands.mBuffer, size);
        command = (nngx::Command*)((u8*)command + (size & ~3) + 0x20);
    }
    mIsDrawing = true;
    mFirstPart = NULL;
    mRectFlags = 0;
    mVtxColorFlags = 0;
    mTexCoordMode = 0;
    unk5FB = 0;
    return command;
}

nw::font::StringDrawer::StringDrawer()
{
    mBuffer = NULL;
    mIsInitialized = false;
    mIsBufferOwned = false;
    mRectNum = 0;
    mSharedUniformNum = 0;
    mSharedUniformStart = 0;
    mRectUniformNum = 0;
    mRectUniformStart = 0;
    mIsDrawing = false;
    mFirstPart = NULL;
    mCurrentPart = NULL;
    mPartSizeWord = NULL;
    mExternalCallState = NULL;
    mMatrixIndex = 0.0f;
    mRectIndex = 0.0f;
    mTexCoordIndex = 0.0f;
    mColorIndex = 0.0f;
}

nw::font::StringDrawer::~StringDrawer()
{
    if (mIsInitialized) {
        mBuffer = NULL;
        mIsInitialized = false;
    }
}
