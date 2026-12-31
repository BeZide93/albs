#include "Sound/BgmMgrTalk.hpp"

#include "Raw.hpp"
#include "Sound/BgmEvent.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/VolumeNode.hpp"
#include "Types.hpp"

void BgmMgr::lowerForTalk()
{
    if (isPlaying()) {
        if (mPlaying.mCount != 0) {
            s32 offset = mPlaying.mOffset;
            s32 end = (s32)((u8*)this + -offset + 0x14);
            s32 bgm = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset);
            while (bgm != end) {
                if (field<u8>(bgm, 0x6C) != 0) return;
                bgm = field<s32>(bgm, offset + 0x4) - offset;
            }
        }
        VolumeNode* ptrNum = (VolumeNode*)mVolumeNodes.mPtrNum;
        VolumeNode* volumeNode = ptrNum;
        if ((u32)(s32)volumeNode > (u32)1) ptrNum = mVolumeNodes.unsafeAt(1);
        if ((u32)(s32)volumeNode <= (u32)1) ptrNum = NULL;
        ((Fader*)ptrNum)->set(0xF, 0.4f);
    }
}

void SoundMgr::runBgmEvent(BgmEvent event)
{
    mBgmMgr->runEvent(event);
}

void BgmMgr::runEvent(BgmEvent event)
{
    if ((u32)event >= 4) return;
    mEventDelegates[event].invoke();
}
