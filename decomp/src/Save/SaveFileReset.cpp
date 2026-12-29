#include "Actor/Object/KokkoParts.hpp"
#include "Library/Crc32.hpp"
#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Raw.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjState.hpp"
#include "Types.hpp"

// The file id also marks the file's StreetPass message.
void SaveFile::reset(u16 fileId)
{
    field<s32>(this, 0xDE0) = 0;
    field<s32>(this, 0xDE4) = 0;
    field<s32>(this, 0xDE8) = 0;
    field<s32>(this, 0xDEC) = 0;
    field<s32>(this, 0xDF0) = 0;
    field<s32>(this, 0xDF4) = 0;
    field<s32>(this, 0xDF8) = 0;
    __aeabi_memclr(&mPlayer, 0x1A0);
    mPlayer.mLife = 0xC;
    mPlayer.mLifeMax = 0xC;
    mPlayer.mItemLevels[31] = 2;
    mPlayer.mButtonItems[0] = -1;
    mPlayer.mButtonItems[1] = -1;
    mPlayer.mButtonItems[2] = -1;
    __aeabi_memclr(this, 64);
    mCourse = 8;
    mStage = 0;
    mEntrance = 0;
    __aeabi_memclr(&mShadowLinkProgress, 0x100);
    if (fileId - 0xDE00 != 0xAD) {
        mShadowLinkProgress.mFileId = fileId;
    } else {
        mShadowLinkProgress.mFileId = sGlobalRandom->getU32();
    }
    __aeabi_memclr(&mMenu, 0x200);
    s32 v10 = 0;
    s32 v11 = v10;
    do {
        mMenu.mItemOrder[v10] = v10;
        v11 += 2;
        mMenu.mItemOrder[v10 + 1] = v10 + 1;
        v10 += 2;
    } while (v11 < 0x14);
    __aeabi_memclr((void*)mEventFlags, 128);
    for (s32 i = 0; i < 32; i++) {
        __aeabi_memclr(&mMapFlags[i * 16], 64);
    }
    __aeabi_memclr(&mPlayerInfo, 32);
    __aeabi_memclr((u8*)this + 0xD80, 0x60);
    mChecksum = calcCrc32(this, 0xDFC);
}

void SndObj::setLowPassFilterFrequency(s32 frames, f32 frequency)
{
    s32 v = frames;
    mLowPassFilterFrequency = frequency;
    bool v2 = mHandle->isAttachedSound();
    if (!v2) return;
    s32 ptrNum = mParamFaders.mPtrNum;
    if (v < 0) v = 0;
    ((u32)ptrNum > 2 ? mParamFaders.unsafeAt(2) : NULL)->set(v, frequency);
}
