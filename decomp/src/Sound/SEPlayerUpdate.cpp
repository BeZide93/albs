#include "Raw.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void SEPlayer::update()
{
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 node = field<s32>(sndObj, soundsOffset + 0x4);
        s32 endObj = (s32)((u8*)this + -soundsOffset + 0x58);
        while ((u32)(s32)sndObj != (u32)endObj) {
            if (!sndObj->isActive()) {
                ((sead::ListNode*)((u8*)sndObj + mSoundsOffset))->erase();
                mSounds.mCount--;
            }
            sndObj = (SndObj*)(node - soundsOffset);
            node = field<s32>(node, 0x4);
        }
    }
    s32 heartTimer = mHeartTimer;
    if (heartTimer > 0) {
        mHeartTimer = heartTimer - 1;
        if (heartTimer == 1) mHeartCount = 0;
    }
    s32 secondTimer = unk6C;
    if (secondTimer > 0) {
        unk6C = secondTimer - 1;
        if (secondTimer == 1) unk74 = 0;
    }
    s32 heldSoundId = mHeldSoundId;
    if (heldSoundId != -1) hold(heldSoundId);
    mHeldSoundId = -1;
    mTimerFrames = 0xFFFFFF;
}
