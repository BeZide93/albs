#include "Sound/BgmMgrTalkRestore.hpp"

#include "Sound/BgmMgrTalk.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Sound/VolumeNode.hpp"
#include "Types.hpp"

void BgmMgr::restoreAfterTalk()
{
    bool wasPlaying = isPlaying();
    VolumeNode* ptrNum = (VolumeNode*)mVolumeNodes.mPtrNum;
    VolumeNode* volumeNode = ptrNum;
    if ((u32)(s32)volumeNode > (u32)1) ptrNum = mVolumeNodes.unsafeAt(1);
    if ((u32)(s32)volumeNode <= (u32)1) ptrNum = NULL;
    ((Fader*)ptrNum)->set(wasPlaying ? 0x1E : 0, 1.0f);
}

void SoundMgr::setFilter(s32 frames, f32 value)
{
    mSourceMgr->setFilter(frames, value);
}

void SoundSourceMgr::setFilter(s32 frames, f32 value)
{
    mFilterFader.set(frames, value);
    mFilter = value;
}

void SoundMgr::setSourceFader(s32 frames, f32 value)
{
    mSourceMgr->setFader(frames, value);
}

void SoundSourceMgr::setFader(s32 frames, f32 value)
{
    mFxSendFader.set(frames, value);
    (f32&)unk90 = value;
}
